#pragma once

#include <QWidget>

namespace Ui
{
    class RemovePanel;
}

class RemovePanel : public QWidget {
    Q_OBJECT

public:
    explicit RemovePanel(QWidget *parent = nullptr);
    ~RemovePanel() override;

private:
    Ui::RemovePanel *ui;

};