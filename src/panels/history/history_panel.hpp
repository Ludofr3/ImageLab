#pragma once

#include <QWidget>

namespace Ui {
    class HistoryPanel;
}

class HistoryPanel : public QWidget {
    Q_OBJECT

public:
    explicit HistoryPanel(QWidget *parent = nullptr);
    ~HistoryPanel() override;

private:
    Ui::HistoryPanel *ui;
};