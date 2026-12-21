#pragma once

#include <QWidget>

namespace Ui
{
    class EditPanel;
}


class EditPanel : public QWidget {
    Q_OBJECT

public:
    explicit EditPanel(QWidget *parent = nullptr);
    ~EditPanel() override;


private:
    Ui::EditPanel *ui;
};
