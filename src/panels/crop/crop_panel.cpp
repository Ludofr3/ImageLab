#include "crop_panel.hpp"
#include "ui_crop_panel.h"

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