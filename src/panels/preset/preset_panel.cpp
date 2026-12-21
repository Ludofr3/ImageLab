#include "preset_panel.hpp"
#include "ui_preset_panel.h"

PresetPanel::PresetPanel(QWidget *parent)
    : QWidget(parent),
      ui(new Ui::PresetPanel)
{
    ui->setupUi(this);
}

PresetPanel::~PresetPanel() = default;