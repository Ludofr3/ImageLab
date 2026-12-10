#pragma once

#include <QCursor>
#include <QGraphicsRectItem>
#include <QGraphicsSceneHoverEvent>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include <cmath>

class ResizableRect : public QGraphicsRectItem {
    static constexpr qreal margin = 6;
    static constexpr qreal minimum = 10;
    Qt::Edges edges;
    QRectF initial;
    QPointF press;

    Qt::Edges edgesAt(QPointF p) const {
        const auto r = rect();
        const auto left = std::abs(p.x() - r.left());
        const auto right = std::abs(p.x() - r.right());
        const auto top = std::abs(p.y() - r.top());
        const auto bottom = std::abs(p.y() - r.bottom());

        // NOTE: Un coin combine un bord horizontal et un bord vertical.
        Qt::Edges result;
        if (std::min(left, right) <= margin)
            result |= left < right ? Qt::LeftEdge : Qt::RightEdge;
        if (std::min(top, bottom) <= margin)
            result |= top < bottom ? Qt::TopEdge : Qt::BottomEdge;
        return result;
    }

    void updateCursor(Qt::Edges e) {
        if (e == (Qt::LeftEdge | Qt::TopEdge) ||
            e == (Qt::RightEdge | Qt::BottomEdge))
            setCursor(Qt::SizeFDiagCursor);
        else if (e == (Qt::RightEdge | Qt::TopEdge) ||
                 e == (Qt::LeftEdge | Qt::BottomEdge))
            setCursor(Qt::SizeBDiagCursor);
        else if (e & (Qt::LeftEdge | Qt::RightEdge))
            setCursor(Qt::SizeHorCursor);
        else if (e)
            setCursor(Qt::SizeVerCursor);
        else
            unsetCursor();
    }

public:
    ResizableRect(const QRectF &r = QRectF(0, 0, 100, 50),
                  QGraphicsItem *parent = nullptr)
        : QGraphicsRectItem(r.normalized(), parent) {
        setFlag(ItemIsSelectable);
        setFlag(ItemIsMovable);
        setFlag(ItemSendsGeometryChanges);
        setAcceptHoverEvents(true);
        setBrush(Qt::NoBrush);
        setPen(QPen(Qt::black, 10));
    }

    // NOTE: La zone cliquable déborde du rectangle pour attraper les coins.
    QRectF boundingRect() const override {
        return rect().adjusted(-margin, -margin, margin, margin)
            .united(QGraphicsRectItem::boundingRect());
    }

    QPainterPath shape() const override {
        QPainterPath path;
        path.addRect(boundingRect());
        return path;
    }

    void paint(QPainter *p, const QStyleOptionGraphicsItem *, QWidget *) override {
        p->save();
        
        QPen outline = pen();
        if (isSelected())
            outline.setStyle(Qt::DashLine);
        p->setPen(outline);
        p->setBrush(brush());
        
        const auto r = rect();
        p->drawRect(r);
        
        if (isSelected()) {
            p->setPen(QPen(Qt::black, 10));
            p->setBrush(Qt::white);
            for (auto c : {r.topLeft(), r.topRight(), r.bottomLeft(), r.bottomRight()})
                p->drawRect(QRectF(c.x() - 4, c.y() - 4, 8, 8));
        }
        p->restore();
    }

protected:
    void hoverMoveEvent(QGraphicsSceneHoverEvent *event) override {
        updateCursor(edgesAt(event->pos()));
    }

    void hoverLeaveEvent(QGraphicsSceneHoverEvent *) override {
        unsetCursor();
    }

    void mousePressEvent(QGraphicsSceneMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            edges = edgesAt(event->pos());
            if (edges) {
                initial = rect();
                press = event->pos();
                setSelected(true);
                updateCursor(edges);
                event->accept();
                return;
            }
        }
        QGraphicsRectItem::mousePressEvent(event);
    }

    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override {
        if (change == ItemPositionChange && parentItem()) {
            const QPointF requestedPosition = value.toPointF();
            const QRectF bounds = parentItem()->boundingRect();
            const QRectF selection = rect();
            return QPointF(
                std::clamp(requestedPosition.x(), bounds.left() - selection.left(),
                           bounds.right() - selection.right()),
                std::clamp(requestedPosition.y(), bounds.top() - selection.top(),
                           bounds.bottom() - selection.bottom()));
        }
        return QGraphicsRectItem::itemChange(change, value);
    }

    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override {
        if (!edges || !event->buttons().testFlag(Qt::LeftButton)) {
            QGraphicsRectItem::mouseMoveEvent(event);
            return;
        }

        const QPointF delta = event->pos() - press;
        QRectF r = initial;
        const QRectF bounds = parentItem()
            ? parentItem()->boundingRect().translated(-pos())
            : initial;
        const qreal minWidth = std::min(minimum, bounds.width());
        const qreal minHeight = std::min(minimum, bounds.height());
        if (edges & Qt::LeftEdge)
            r.setLeft(std::clamp(initial.left() + delta.x(), bounds.left(),
                                 initial.right() - minWidth));
        if (edges & Qt::RightEdge)
            r.setRight(std::clamp(initial.right() + delta.x(),
                                  initial.left() + minWidth, bounds.right()));
        if (edges & Qt::TopEdge)
            r.setTop(std::clamp(initial.top() + delta.y(), bounds.top(),
                                initial.bottom() - minHeight));
        if (edges & Qt::BottomEdge)
            r.setBottom(std::clamp(initial.bottom() + delta.y(),
                                   initial.top() + minHeight, bounds.bottom()));
        setRect(r);
        event->accept();
    }

    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override {
        if (edges && event->button() == Qt::LeftButton) {
            edges = Qt::Edges{};
            updateCursor(edgesAt(event->pos()));
            event->accept();
            return;
        }
        QGraphicsRectItem::mouseReleaseEvent(event);
    }
};