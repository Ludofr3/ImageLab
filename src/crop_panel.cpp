#include "crop_panel.hpp"

#include "ui_crop_panel.h"

#include <QDialogButtonBox>
#include <QPushButton>

CropPanel::CropPanel(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::CropPanel)
{
    ui->setupUi(this);
    setObjectName("cropControls");

    auto *applyButton = ui->cropButtonBox->button(QDialogButtonBox::Apply);
    auto *cancelButton = ui->cropButtonBox->button(QDialogButtonBox::Cancel);
 
    if (applyButton) {
        connect(applyButton, &QPushButton::clicked,
                this, &CropPanel::applyRequested);
    }
    if (cancelButton) {
        connect(cancelButton, &QPushButton::clicked,
                this, &CropPanel::cancelRequested);
    }
}

CropPanel::~CropPanel()
{
    delete ui;
}
