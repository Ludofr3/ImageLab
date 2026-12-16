#include "crop_panel.hpp"

#include "ui_crop_panel.h"

#include <QDialogButtonBox>
#include <QPushButton>

CropPanel::CropPanel(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::CropPanel)
{
    ui->setupUi(this);
}

CropPanel::~CropPanel()
{
    delete ui;
}

QPushButton *CropPanel::applyButton() const
{
    return ui->cropButtonBox->button(QDialogButtonBox::Apply);
}

QPushButton *CropPanel::cancelButton() const
{
    return ui->cropButtonBox->button(QDialogButtonBox::Cancel);
}
