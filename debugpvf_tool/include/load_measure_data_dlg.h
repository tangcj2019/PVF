#ifndef LOAD_MEASURE_DATA_DLG_H
#define LOAD_MEASURE_DATA_DLG_H

#include <QDialog>
#include <QTimer>
#include <memory>
#include "database_config_interface.h"
#include "physical_model_generator.h"
#include "runfill_measure.h"

// Forward declaration
class db_mysql_mng;

namespace Ui {
class load_measure_data_dlg;
}

class load_measure_data_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT
 //   Q_INTERFACES(DatabaseConfigInterface)

public:
    explicit load_measure_data_dlg(QWidget *parent = nullptr);
    ~load_measure_data_dlg();

    // DatabaseConfigInterface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) override;
    void updateDatabaseConfig(const db_config &newConfig) override;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) override;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) override;

private slots:
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_auto_run_clicked();
    void on_stop_auto_run_clicked();
    
    void on_inverter_state_execute_clicked();
    void on_inverter_state_dedup_clicked();
    void on_measure_power_execute_clicked();
    void on_measure_power_dedup_clicked();
    void on_start_capacity_execute_clicked();
    void on_start_capacity_dedup_clicked();
    void on_calculate_sum_execute_clicked();
    void on_calculate_sum_dedup_clicked();
    void on_weather_execute_clicked();
    void on_weather_dedup_clicked();

    // Control change handler functions
    void on_inverter_start_datetime_changed(const QDateTime &datetime);
    void on_inverter_end_datetime_changed(const QDateTime &datetime);
    void on_weather_start_datetime_changed(const QDateTime &datetime);
    void on_weather_end_datetime_changed(const QDateTime &datetime);

    void on_inverter_state_tables_changed();
    void on_measure_power_tables_changed();
    void on_start_capacity_tables_changed();
    void on_calculate_sum_tables_changed();
    void on_weather_tables_changed();

    void on_inverter_state_algorithm_changed(int index);
    void on_measure_power_algorithm_changed(int index);
    void on_start_capacity_algorithm_changed(int index);
    void on_calculate_sum_algorithm_changed(int index);
    void on_weather_algorithm_changed(int index);

    void on_inverter_state_base_changed();
    void on_measure_power_base_changed();
    void on_start_capacity_base_changed();
    void on_calculate_sum_base_changed();
    void on_weather_base_changed();

    // Station parameter change handler functions
    void on_station_name_changed();
    void on_station_capacity_changed();
    void on_max_efficiency_changed();
    void on_longitude_changed();
    void on_latitude_changed();

    // Default value buttons
    void on_inverter_default_clicked();
    void on_weather_default_clicked();

    // Auto run timeout
    void on_auto_run_timeout();


      void on_total_e_execute_clicked();
       void on_total_e_dedup_clicked();
       void on_total_p_execute_clicked();
       void on_total_p_dedup_clicked();
       void on_total_kjrl_execute_clicked();
       void on_total_kjrl_dedup_clicked();

       // 新增控件值改变的槽函数
       void on_total_e_tables_changed();
       void on_total_e_algorithm_changed(int index);
       void on_total_e_base_changed();
       void on_total_p_tables_changed();
       void on_total_p_algorithm_changed(int index);
       void on_total_p_base_changed();
       void on_total_kjrl_tables_changed();
       void on_total_kjrl_algorithm_changed(int index);
       void on_total_kjrl_base_changed();


       // New auto run datetime handlers
    void on_auto_run_start_datetime_changed(const QDateTime &datetime);
    void on_auto_run_end_datetime_changed(const QDateTime &datetime);

    // HTTP API handler
    void on_http_api_changed();


private:
    Ui::load_measure_data_dlg *m_ui;
    
    // 成员变量 - 使用合理的指针类型
    runfill_measure m_runfill;                    // 栈对象 - 轻量级工具类
    physical_model_generator m_physical_model;            // 栈对象 - 物理模型生成器
    std::shared_ptr<db_mysql_mng> m_dbManager;            // 智能指针 - 数据库管理器，多对象共享
    QTimer* m_autoRunTimer;                               // 原始指针 - Qt对象父子关系管理
    std::shared_ptr<Logger> m_logger;                     // 智能指针 - 全局共享的日志实例
    
    bool m_autoRunning;                 // Auto run status
    QString m_moduleName;               // Module name

    // 数据库配置管理
    db_config m_currentDbConfig;        // 当前数据库配置

    // Member variables - control values
    QString m_inverter_start_datetime;
    QString m_inverter_end_datetime;
    QString m_weather_start_datetime;
    QString m_weather_end_datetime;
    QString m_inverter_state_tables;
    QString m_measure_power_tables;
    QString m_start_capacity_tables;
    QString m_calculate_sum_tables;
    QString m_weather_tables;
    QString m_inverter_state_algorithm;
    QString m_measure_power_algorithm;
    QString m_start_capacity_algorithm;
    QString m_calculate_sum_algorithm;
    QString m_weather_algorithm;
    QString m_inverter_state_base;
    QString m_measure_power_base;
    QString m_start_capacity_base;
    QString m_calculate_sum_base;
    QString m_weather_base;
    QString m_station_name;
    QString m_station_capacity;
    QString m_max_efficiency;
    QString m_longitude;
    QString m_latitude;
    QString m_run_mode;

    QString m_total_e_tables;
        QString m_total_e_algorithm;
        QString m_total_e_base;
        QString m_total_p_tables;
        QString m_total_p_algorithm;
        QString m_total_p_base;
        QString m_total_kjrl_tables;
        QString m_total_kjrl_algorithm;
        QString m_total_kjrl_base;



        // New auto run datetime member variables
    QString m_auto_run_start_datetime;
    QString m_auto_run_end_datetime;
    QString m_http_api;



    // Initialization methods
    void setup_ui();
    void setup_connections();
    void setup_database_connections();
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
   
    bool deduplicate_measure_data(const QString &table_names);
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
     bool shouldGenerateData(const QDateTime& lastTime, const QDateTime& currentTime);
    // Auto run data generation methods
       void generate_auto_run_weather_data();
       void generate_auto_run_power_data();
       bool generate_single_weather_point(const QString& table_names, const QDateTime& data_time,
                                         double base_value, const QString& algorithm);
       bool generate_single_power_point(const QDateTime& data_time);
       bool check_weather_data_exists(const QString& table_names, const QDateTime& data_time);
       bool check_power_data_exists(const QDateTime& data_time);
       QDateTime m_lastWeatherDataTime;    // 上次气象数据生成时间
       QDateTime m_lastPowerDataTime;      // 上次功率数据生成时间

   
    // Database configuration management
    db_config getCurrentDatabaseConfig() const;
    void validateDatabaseConfig(const db_config& config);
    void applyDatabaseConfig(const db_config& config);
    void loadInitialDatabaseConfig();
    void connectToGlobalConfigSignals();

public:
    // Physical model calculation methods
    double calculate_sine_factor(const QDateTime &data_time, const QDateTime &sunrise, const QDateTime &sunset);
    QDateTime calculate_sunrise_time(const QDate &date, double longitude, double latitude);
    QDateTime calculate_sunset_time(const QDate &date, double longitude, double latitude);

    // Data generation methods
    bool generate_measure_data(const QString &table_type, const QString &table_names,
                              const QDateTime &start_time, const QDateTime &end_time,
                              double base_value, const QString &algorithm);
    bool generate_weather_data(const QString &table_names,
                             const QDateTime &start_time, const QDateTime &end_time,
                             double base_value, const QString &algorithm);

    // Database operation related methods
    bool performInverterOperationWithDB(const QString &table_type, const QString &table_names, const QString &base_data, const QString &algorithm);
    bool performWeatherOperationWithDB(const QString &table_names, const QString &base_data, const QString &algorithm);
    bool performDedupOperationWithDB(const QString &table_type, const QString &table_names);
    
    // Database connection management
    bool checkDatabaseConnection();
    bool initializeDatabaseConnection();
    void cleanupDatabaseConnection();
    QString getConnectionName() const;
};

#endif // LOAD_MEASURE_DATA_DLG_H
