#ifndef CALC_PRELIMINARY_POWER_DLG_H
#define CALC_PRELIMINARY_POWER_DLG_H

#include <QDialog>
#include <QTimer>
#include <memory>
#include "physical_model_generator.h"
#include "runfill_fmeteorandpower.h"
#include "database_config_interface.h"
#include "logger.h"

// Forward declaration
class db_mysql_mng;

namespace Ui {
class calc_preliminary_power_dlg;
}

class calc_preliminary_power_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT
    //Q_INTERFACES(DatabaseConfigInterface)

public:
    explicit calc_preliminary_power_dlg(QWidget *parent = nullptr);
    ~calc_preliminary_power_dlg();

    // DatabaseConfigInterface interface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)  override;
    void updateDatabaseConfig(const db_config &newConfig) ;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) ;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) ;

private slots:
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_short_power_execute_clicked();
    void on_ultrashort_power_execute_clicked();
    void on_theoretical_power_execute_clicked();
    void on_weather_forecast_execute_clicked();
    void on_theoretical_weather_execute_clicked();

    // New button slot functions
    void on_auto_run_clicked();
    void on_stop_auto_run_clicked();
    void on_short_power_dedup_clicked();
    void on_ultrashort_power_dedup_clicked();
    void on_theoretical_power_dedup_clicked();
    void on_weather_forecast_dedup_clicked();
    void on_theoretical_weather_dedup_clicked();

    // Control change handler functions
    void on_power_start_datetime_changed(const QDateTime &datetime);
    void on_power_end_datetime_changed(const QDateTime &datetime);
    void on_weather_start_datetime_changed(const QDateTime &datetime);
    void on_weather_end_datetime_changed(const QDateTime &datetime);

    void on_short_power_tables_changed();
    void on_ultrashort_power_tables_changed();
    void on_theoretical_power_tables_changed();
    void on_weather_forecast_tables_changed();
    void on_theoretical_weather_tables_changed();

    void on_short_power_algorithm_changed(int index);
    void on_ultrashort_power_algorithm_changed(int index);
    void on_theoretical_power_algorithm_changed(int index);
    void on_weather_forecast_algorithm_changed(int index);
    void on_theoretical_weather_algorithm_changed(int index);

    void on_short_power_base_changed();
    void on_ultrashort_power_base_changed();
    void on_theoretical_power_base_changed();
    void on_weather_forecast_base_changed();
    void on_theoretical_weather_base_changed();

    // Power station parameter change handler functions
    void on_station_name_changed();
    void on_station_capacity_changed();
    void on_max_efficiency_changed();
    void on_longitude_changed();
    void on_latitude_changed();

    // Default value buttons
    void on_weather_default_clicked();
    void on_power_default_clicked();

    // Auto run timeout
    void on_auto_run_timeout();
    void on_auto_run_start_datetime_changed(const QDateTime &datetime);
    void on_auto_run_end_datetime_changed(const QDateTime &datetime);

private:
    Ui::calc_preliminary_power_dlg *m_ui;
    
    // 成员变量 - 使用合理的指针类型
    runfill_fmeteorandpower m_runfill;                    // 栈对象 - 轻量级工具类
    physical_model_generator m_physical_model;            // 栈对象 - 物理模型生成器
    std::shared_ptr<db_mysql_mng> m_dbManager;            // 智能指针 - 数据库管理器，多对象共享
    QTimer* m_autoRunTimer;                               // 原始指针 - Qt对象父子关系管理
    std::shared_ptr<Logger> m_logger;                     // 智能指针 - 全局共享的日志实例
    
    bool m_autoRunning;                 // Auto run status
    QString m_moduleName;               // Module name

    // 数据库配置管理
    db_config m_currentDbConfig;        // 当前数据库配置

    // Member variables - control values
    QString m_power_start_datetime;
    QString m_power_end_datetime;
    QString m_weather_start_datetime;
    QString m_weather_end_datetime;
    QString m_short_power_tables;
    QString m_ultrashort_power_tables;
    QString m_theoretical_power_tables;
    QString m_weather_forecast_tables;
    QString m_theoretical_weather_tables;
    QString m_short_power_algorithm;
    QString m_ultrashort_power_algorithm;
    QString m_theoretical_power_algorithm;
    QString m_weather_forecast_algorithm;
    QString m_theoretical_weather_algorithm;
    QString m_short_power_base;
    QString m_ultrashort_power_base;
    QString m_theoretical_power_base;
    QString m_weather_forecast_base;
    QString m_theoretical_weather_base;
    QString m_station_name;
    QString m_station_capacity;
    QString m_max_efficiency;
    QString m_longitude;
    QString m_latitude;
    QString m_run_mode;

    QString m_auto_run_start_datetime;
 QString m_auto_run_end_datetime;

    // Initialization methods
    void setup_ui();
    void setup_connections();
    void load_config();
    void save_config();
    void append_log(const QString &message);

    // Test logging methods
    void log_test_step(const QString& test_name, int total_steps, int current_step, 
                      const QString& step_name, const QString& class_name,
                      const QString& function_name, const QString& variable_name,
                      const QString& variable_value);

    // Auto save configuration
    void auto_save_config();

    // Data deduplication functions
    bool deduplicate_power_data(const QString &table_type, const QString &table_names);
    bool deduplicate_weather_data(const QString &table_names);

    // Update member variables
    void update_member_variables();

    // Database connection check
    bool check_database_connection(db_mysql_mng::ConnectionType type);

    // Set operation buttons status
    void set_operations_enabled(bool enabled);

    // Auto run control
    void start_auto_run();
    void stop_auto_run();
    void execute_auto_run_tasks();



    // Database configuration management
    db_config getCurrentDatabaseConfig() const;
    void validateDatabaseConfig(const db_config& config);
    void applyDatabaseConfig(const db_config& config);
    void loadInitialDatabaseConfig();
    void connectToGlobalConfigSignals();





public:







};

#endif // CALC_PRELIMINARY_POWER_DLG_H
