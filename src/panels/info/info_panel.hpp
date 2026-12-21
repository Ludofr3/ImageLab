#pragma once

#include <QWidget>

namespace Ui {
    class InfoPanel;
}

class InfoPanel : public QWidget {
    Q_OBJECT

public:
    explicit InfoPanel(QWidget *parent = nullptr);
    ~InfoPanel() override;

private:
    Ui::InfoPanel *ui;
};