#include "debug_steps_dlg.h"
#include "ui_debug_steps_dlg.h"

debug_steps_dlg::debug_steps_dlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::debug_steps_dlg)
{
    ui->setupUi(this);
}

debug_steps_dlg::~debug_steps_dlg()
{
    delete ui;
}
