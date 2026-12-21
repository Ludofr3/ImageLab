#include "edit_panel.hpp"
#include "ui_edit_panel.h"

EditPanel::EditPanel(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::EditPanel)
{
    ui->setupUi(this);
}


EditPanel::~EditPanel()
{
    delete ui;
}