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

    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override {
        if (!edges || !event->buttons().testFlag(Qt::LeftButton)) {
            QGraphicsRectItem::mouseMoveEvent(event);
            return;
        }

        const QPointF delta = event->pos() - press;
        QRectF r = initial;
        if (edges & Qt::LeftEdge)
            r.setLeft(std::min(initial.left() + delta.x(), initial.right() - minimum));
        if (edges & Qt::RightEdge)
            r.setRight(std::max(initial.right() + delta.x(), initial.left() + minimum));
        if (edges & Qt::TopEdge)
            r.setTop(std::min(initial.top() + delta.y(), initial.bottom() - minimum));
        if (edges & Qt::BottomEdge)
            r.setBottom(std::max(initial.bottom() + delta.y(), initial.top() + minimum));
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