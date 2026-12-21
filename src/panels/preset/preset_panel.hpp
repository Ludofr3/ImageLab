#pragma once

#include <QWidget>

namespace Ui {
    class PresetPanel;
}

class PresetPanel : public QWidget {
    Q_OBJECT

public:
    explicit PresetPanel(QWidget *parent = nullptr);
    ~PresetPanel() override;

private:
    Ui::PresetPanel *ui;
};