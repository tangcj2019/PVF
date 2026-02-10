#ifndef CALC_EVALUATION_POWER_DLG_H
#define CALC_EVALUATION_POWER_DLG_H

#include <QDialog>
#include "db_mysql_mng.h"
#include "database_config_interface.h"

namespace Ui {
class calc_evaluation_power_dlg;
}

class calc_evaluation_power_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT
    //Q_INTERFACES(DatabaseConfigInterface)

public:
    explicit calc_evaluation_power_dlg(QWidget *parent = nullptr);
    ~calc_evaluation_power_dlg();

    // DatabaseConfigInterface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)  override;
    void updateDatabaseConfig(const db_config &newConfig) ;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) ;
    void onAutoRunStatusChanged(bool running, const QString& moduleName);
    
    bool testConnection();
    bool initializeDatabase();
    void cleanupConnections();

private slots:
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_evaluate_power_clicked();
    void on_compare_algorithms_clicked();
    void on_auto_run_clicked();
    void on_stop_auto_run_clicked();
    void on_eval_power_fill_clicked();
    void on_eval_power_dedup_clicked();
    void on_eval_weather_fill_clicked();
    void on_eval_weather_dedup_clicked();

private:
    Ui::calc_evaluation_power_dlg *m_ui;
   std::shared_ptr<db_mysql_mng> m_dbManager;
    db_config m_currentDbConfig;
    bool m_databaseConnected;
    
    void setup_ui();
    void setup_connections();
    void load_config();
    void save_config();
    void append_log(const QString &message);
    
    bool checkDatabaseConnection();
    
    bool evaluate_power_prediction(const QDateTime &start_time, const QDateTime &end_time,
                                 const QString &forecast_table, const QString &actual_table);
    void update_evaluation_chart();
};

#endif // CALC_EVALUATION_POWER_DLG_H
