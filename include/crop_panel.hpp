#pragma once

#include <QWidget>

namespace Ui {
class CropPanel;
}

class QPushButton;

class CropPanel : public QWidget {
    Q_OBJECT

public:
    explicit CropPanel(QWidget *parent = nullptr);
    ~CropPanel() override;

signals:
    void applyRequested();
    void cancelRequested();

private:
    Ui::CropPanel *ui;
};
