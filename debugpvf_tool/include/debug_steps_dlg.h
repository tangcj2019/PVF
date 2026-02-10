#ifndef DEBUG_STEPS_DLG_H
#define DEBUG_STEPS_DLG_H

#include <QDialog>

namespace Ui {
class debug_steps_dlg;
}

class debug_steps_dlg : public QDialog
{
    Q_OBJECT

public:
    explicit debug_steps_dlg(QWidget *parent = nullptr);
    ~debug_steps_dlg();

private:
    Ui::debug_steps_dlg *ui;
};

#endif // DEBUG_STEPS_DLG_H