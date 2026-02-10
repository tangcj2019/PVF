#ifndef DISPATCH_UPLOAD_DLG_H
#define DISPATCH_UPLOAD_DLG_H

#include <QDialog>
#include <QDateTime>
#include <QTimer>
#include <memory>
#include "database_config_interface.h"
#include "db_manager.h"
#include "db_mysql_mng.h"
#include "logger.h"

class db_mysql_mng;

namespace Ui {
class dispatch_upload_dlg;
}

class dispatch_upload_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT
    //Q_INTERFACES(DatabaseConfigInterface)

public:
    explicit dispatch_upload_dlg(QWidget *parent = nullptr);
    ~dispatch_upload_dlg();

    // DatabaseConfigInterface implementation
    void updateDatabaseConfig(const db_config &newConfig) override;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) override;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) override;
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) override;

private slots:
    // File generation execution buttons
    void on_yesterday_capacity_execute_clicked();
    void on_weather_24h_execute_clicked();
    void on_weather_72h_execute_clicked();
    void on_ultrashort_power_execute_clicked();
    void on_short_power_execute_clicked();
    void on_medium_power_execute_clicked();

    // Configuration buttons
    void on_test_connection_btn_clicked();
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_save_config_bottom_clicked();
    void on_load_config_bottom_clicked();

    // Auto run control buttons
    void on_auto_run_clicked();
    void on_stop_auto_run_clicked();

    // Date/time change handlers
    void on_execution_date_changed(const QDateTime &datetime);
    void on_auto_run_start_datetime_changed(const QDateTime &datetime);
    void on_auto_run_end_datetime_changed(const QDateTime &datetime);

    // File generation time change handlers
    void on_yesterday_capacity_time_changed(const QDateTime &datetime);
    void on_weather_24h_time_changed(const QDateTime &datetime);
    void on_weather_72h_time_changed(const QDateTime &datetime);
    void on_ultrashort_power_time_changed(const QDateTime &datetime);
    void on_short_power_time1_changed(const QDateTime &datetime);
    void on_short_power_time2_changed(const QDateTime &datetime);
    void on_medium_power_time1_changed(const QDateTime &datetime);
    void on_medium_power_time2_changed(const QDateTime &datetime);

    // Directory change handlers
    void on_yesterday_capacity_dir_changed();
    void on_weather_24h_dir_changed();
    void on_weather_72h_dir_changed();
    void on_ultrashort_power_dir_changed();
    void on_short_power_dir_changed();
    void on_medium_power_dir_changed();

    // Table name change handlers - NEW
    void on_yesterday_capacity_table_changed();
    void on_weather_24h_table_changed();
    void on_weather_72h_table_changed();
    void on_ultrashort_power_table_changed();
    void on_short_power_table_changed();
    void on_medium_power_table_changed();

    // Dispatch center parameter change handlers
    void on_center_name_changed();
    void on_center_code_changed();
    void on_upload_protocol_changed();
    void on_server_address_changed();
    void on_server_port_changed();
    void on_username_changed();
    void on_password_changed();
    void on_remote_path_changed();
    void on_retry_count_changed();
    void on_timeout_changed();

    // Auto run timer handler
    void on_auto_run_timeout();
    void loadInitialDatabaseConfig();

private:
    Ui::dispatch_upload_dlg *m_ui;
    std::shared_ptr<db_mysql_mng> m_dbManager;
    db_config m_currentDbConfig;
    bool m_databaseConnected;

    // Auto run related members
    QTimer *m_autoRunTimer;
    bool m_autoRunning;
    QString m_moduleName;
    std::shared_ptr<Logger> m_logger;

    // Member variables for configuration
    QString m_auto_run_start_datetime;
    QString m_auto_run_end_datetime;
    QString m_execution_date;

    // File generation configuration - UPDATED with table names
    QString m_yesterday_capacity_time;
    QString m_yesterday_capacity_dir;
    QString m_yesterday_capacity_table;  // NEW

    QString m_weather_24h_time;
    QString m_weather_24h_dir;
    QString m_weather_24h_table;  // NEW

    QString m_weather_72h_time;
    QString m_weather_72h_dir;
    QString m_weather_72h_table;  // NEW

    QString m_ultrashort_power_time;
    QString m_ultrashort_power_dir;
    QString m_ultrashort_power_table;  // NEW

    QString m_short_power_time1;
    QString m_short_power_time2;
    QString m_short_power_dir;
    QString m_short_power_table;  // NEW

    QString m_medium_power_time1;
    QString m_medium_power_time2;
    QString m_medium_power_dir;
    QString m_medium_power_table;  // NEW

    // Dispatch center configuration
    QString m_center_name;
    QString m_center_code;
    QString m_upload_protocol;
    QString m_server_address;
    QString m_server_port;
    QString m_username;
    QString m_password;
    QString m_remote_path;
    QString m_retry_count;
    QString m_timeout;

    // Constants from DataUpload.cpp
    const QString POWER_STATION_NAME = "固镇钓鱼台光伏";
    const QString PROVINCE_NAME = "蚌埠.";
    const int MAX_DATA240 = 960;
    const int MAX_DATA72 = 288;
    const int MAX_DAY = 10;

    // UI setup methods
    void setup_ui();
    void setup_connections();
    void setup_splitter_ratios();

    // Configuration management methods
    void load_config();
    void save_config();
    void auto_save_config();
    void update_member_variables();

    // Database table names - KEPT for backward compatibility
    QString m_tableMeasurePower;      // 实测功率表
    QString m_tableForecastWeather;   // 预测数据表
    QString m_tableForecastPower;     // 预测功率表
    QString m_tableForecastUltraShort; // 预测功率表
    QString m_stationId;              // 电站ID

    // Database methods
    bool initializeDatabaseConnection();
    void cleanupDatabaseConnection();
    bool testDatabaseConnection();
    bool check_database_connection(db_mysql_mng::ConnectionType type);
    void set_operations_enabled(bool enabled);

    // Auto run methods
    void start_auto_run();
    void stop_auto_run();
    void execute_auto_run_tasks();

    // Logging methods
    void append_log(const QString &message);
    void log_test_step(const QString& test_name, int total_steps, int current_step,
                      const QString& step_name, const QString& class_name,
                      const QString& function_name, const QString& variable_name,
                      const QString& variable_value);

    // File generation methods - updated signatures
    bool generate_yesterday_capacity_file(const QString &output_dir, const QDateTime &generate_time);
    bool generate_weather_24h_file(const QString &output_dir, const QDateTime &generate_time);
    bool generate_weather_72h_file(const QString &output_dir, const QDateTime &generate_time);
    bool generate_ultrashort_power_file(const QString &output_dir, const QDateTime &generate_time);
    bool generate_short_power_file(const QString &output_dir, const QDateTime &generate_time1, const QDateTime &generate_time2);
    bool generate_medium_power_file(const QString &output_dir, const QDateTime &generate_time1, const QDateTime &generate_time2);

    // Database query methods - UPDATED to support multiple tables
    bool executeDatabaseQuery(const QString& query, std::function<void(const QMap<QString, QVariant>&)> processRow);
    bool executeMultiTableQuery(const QStringList& tableNames, const QString& baseQuery,
                               std::function<void(const QMap<QString, QVariant>&)> processRow);  // NEW
    QString buildMultiTableQuery(const QStringList& tableNames, const QString& baseQuery);  // NEW
    QString formatDoubleValue(const QString& value, int precision = 2);

    // Database operation methods
    bool saveUploadConfigToDatabase();
    bool loadUploadConfigFromDatabase();
    bool logUploadOperation(const QString &operation, const QString &status, const QString &details = "");
    bool saveUploadHistory(const QString &file_type, const QString &file_path, const QDateTime &generate_time, bool success);

    // Helper methods for table name processing - NEW
    QStringList parseTableNames(const QString& tableInput);
    QString getCurrentTableForType(const QString& fileType);

    // UI update methods
    void updateDatabaseStatusUI();
};

#endif // DISPATCH_UPLOAD_DLG_H
