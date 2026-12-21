#include "info_panel.hpp"
#include "ui_info_panel.h"

InfoPanel::InfoPanel(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::InfoPanel)
{
    ui->setupUi(this);
}


InfoPanel::~InfoPanel() {
    delete ui;
}