#pragma once

#include <QWidget>

namespace Ui {
    class CropPanel;
}

class CropPanel : public QWidget {
    Q_OBJECT

public:
    explicit CropPanel(QWidget *parent = nullptr);
    ~CropPanel() override;

private:
    Ui::CropPanel *ui;
};
