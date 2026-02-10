#ifndef CONFIG_DATABASE_DLG_H
#define CONFIG_DATABASE_DLG_H

#include <QDialog>

namespace Ui {
class config_database_dlg;
}

class config_database_dlg : public QDialog
{
    Q_OBJECT

public:
    explicit config_database_dlg(QWidget *parent = nullptr);
    ~config_database_dlg();

private slots:
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_test_realtime_db_clicked();
    void on_test_history_db_clicked();
    void on_open_config_clicked();

private:
    Ui::config_database_dlg *m_ui;
    void setup_ui();
    void setup_connections();
    void load_config();
    void save_config();
    void append_log(const QString &message);
    
    bool test_database_connection(const QString &db_type, const QString &host, 
                                const QString &db_name, const QString &user, 
                                const QString &password, const QString &driver);
};

#endif // CONFIG_DATABASE_DLG_H