#include "history_panel.hpp"
#include "ui_history_panel.h"

HistoryPanel::HistoryPanel(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::HistoryPanel)
{
    ui->setupUi(this);
}


HistoryPanel::~HistoryPanel() {
    delete ui;
}