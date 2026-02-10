#ifndef CALC_EVALUATION_WEATHER_DLG_H
#define CALC_EVALUATION_WEATHER_DLG_H

#include <QDialog>
#include "db_mysql_mng.h"
#include "database_config_interface.h"

namespace Ui {
class calc_evaluation_weather_dlg;
}

class calc_evaluation_weather_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT
    //Q_INTERFACES(DatabaseConfigInterface)

public:
    explicit calc_evaluation_weather_dlg(QWidget *parent = nullptr);
    ~calc_evaluation_weather_dlg();

    // DatabaseConfigInterface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) override;
    bool testConnection() ;
    bool initializeDatabase() ;
    void cleanupConnections();
    void updateDatabaseConfig(const db_config &newConfig) override;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) override;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) override;

private slots:
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_evaluate_weather_clicked();
    void on_generate_report_clicked();

private:
    Ui::calc_evaluation_weather_dlg *m_ui;
   std::shared_ptr<db_mysql_mng> m_dbManager;
    
    void setup_ui();
    void setup_connections();
    void load_config();
    void save_config();
    void append_log(const QString &message);
    
    bool checkDatabaseConnection();
    
    bool evaluate_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                             const QString &forecast_table, const QString &actual_table);
    QVector<QVariantMap> calculate_evaluation_metrics(const QVector<QVariantMap> &forecast_data,
                                                    const QVector<QVariantMap> &actual_data);
};

#endif // CALC_EVALUATION_WEATHER_DLG_H
