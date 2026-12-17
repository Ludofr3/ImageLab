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

    connect(ui->cropButtonBox->button(QDialogButtonBox::Apply),
        &QPushButton::clicked,
        this, &CropPanel::applyRequested);
    connect(ui->cropButtonBox->button(QDialogButtonBox::Cancel),
        &QPushButton::clicked,
        this, &CropPanel::cancelRequested);
}

CropPanel::~CropPanel()
{
    delete ui;
}
