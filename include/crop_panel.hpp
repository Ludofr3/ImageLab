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

    QPushButton *applyButton() const;
    QPushButton *cancelButton() const;

private:
    Ui::CropPanel *ui;
};
