#include "remove_panel.hpp"
#include "ui_remove_panel.h"

RemovePanel::RemovePanel(QWidget *parent)
    : QWidget(parent),
    ui(new Ui::RemovePanel)
{
    ui->setupUi(this);
}


RemovePanel::~RemovePanel()
{
    delete ui;
}