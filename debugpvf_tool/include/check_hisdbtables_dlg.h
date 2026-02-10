#ifndef CHECK_HISDBTABLES_DLG_H
#define CHECK_HISDBTABLES_DLG_H

#include <QDialog>
#include <QDateTime>
#include <memory>
#include "database_config_interface.h"
#include "db_manager.h"
#include "mysqlchecker.h"
#include "data_deduplication_engine.h"
#include "sql_schema_parser.h"
#include "table_schema.h"
#include "logger.h"
#include <QLineEdit>

// Forward declaration
class db_mysql_mng;

namespace Ui {
class check_hisdbtables_dlg;
}

class check_hisdbtables_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT

public:
    explicit check_hisdbtables_dlg(QWidget *parent = nullptr);
    ~check_hisdbtables_dlg();

    // DatabaseConfigInterface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) override;
    void updateDatabaseConfig(const db_config &newConfig) override;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) override;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) override;

private slots:
    void on_save_config_clicked();
    void on_load_config_clicked();
    
    // Auto run control buttons
    void on_start_full_auto_run_clicked();
    void on_stop_full_auto_run_clicked();
    void on_start_measure_module_clicked();
    void on_stop_measure_module_clicked();
    void on_start_power_module_clicked();
    void on_stop_power_module_clicked();
    void on_start_evaluate_module_clicked();
    void on_stop_evaluate_module_clicked();
    void on_start_simulation_module_clicked();
    void on_stop_simulation_module_clicked();
    void on_start_attr_module_clicked();
    void on_stop_attr_module_clicked();

    // Database test button
    void on_test_database_btn_clicked();

    // DateTime controls
    void on_start_datetime_changed(const QDateTime &datetime);
    void on_end_datetime_changed(const QDateTime &datetime);

    // Table name change handlers - Calculation parameters
    void on_cal_paras_tables_changed();
    void on_fit1_weather_tables_changed();
    void on_fit2_power_tables_changed();
    void on_fit3_k3_tables_changed();

    // Table name change handlers - Measurement tables
    void on_measure_power_tables_changed();
    void on_measure_dj_tables_changed();
    void on_measure_kjrl_tables_changed();
    void on_measure_nbqzt_tables_changed();
    void on_measure_weather_tables_changed();
    void on_measure_power_15_tables_changed();

    // Table name change handlers - Forecast tables
    void on_forecast_power_tables_changed();
    void on_forecast_weather_tables_changed();
    void on_forecast_ultrashortpower_tables_changed();

    // Table name change handlers - Theory tables
    void on_theory_power_tables_changed();
    void on_theory_weather_tables_changed();
    void on_theory_ultrashortpower_tables_changed();

    // Table name change handlers - Evaluation tables
    void on_evaluate_power_tables_changed();
    void on_evaluate_weather_tables_changed();

    // Table name change handlers - Simulation tables
    void on_simulation_tables_changed();
    void on_attr_tables_changed();

    // SQL Directory Configuration Slots
    void on_browse_sql_directory_btn_clicked();
    void on_apply_sql_directory_btn_clicked();
    void on_sql_parsing_progress(int current, int total, const QString& fileName);
    void on_sql_parsing_finished(bool success, int tableCount);
    void on_sql_parsing_error(const QString& errorMessage);


    // Deduplication Slots
    void on_deduplication_progress(const QString& tableName, int current, int total, int removedCount);
    void on_deduplication_finished(bool success, const QString& tableName, int removedCount);
    void on_deduplication_analysis_complete(const QMap<QString, int>& duplicateStats);
    void on_deduplication_error(const QString& errorMessage);

    // New Action Buttons
    void on_check_all_tables_btn_clicked();
    void on_deduplicate_all_tables_btn_clicked();
    void on_analyze_duplicates_btn_clicked();
    void on_generate_report_btn_clicked();

private:
    Ui::check_hisdbtables_dlg *m_ui;
    std::shared_ptr<db_mysql_mng> m_dbManager;
    std::shared_ptr<Logger> m_logger;
    db_config m_currentDbConfig;
    bool m_databaseConnected;
    
    // New members for enhanced functionality - using smart pointers
    std::unique_ptr<mysqlchecker> m_tableChecker;
    std::unique_ptr<DataDeduplicationEngine> m_deduplicationEngine;
    std::unique_ptr<SqlSchemaParser> m_sqlParser;
    QString m_sqlDirectoryPath;
    TableSchemaManager& m_schemaManager;
    
    void setup_ui();
    void setup_connections();
    void setupSqlDirectoryConfiguration();
    void setupTableChecker();
    void setupDeduplicationEngine();
    void load_config();
    void save_config();
    void append_log(const QString &message);
    void auto_save_config();
    void updateSqlStatusDisplay();
    
    // Database operation methods
    bool initializeDatabaseConnection();
    void cleanupDatabaseConnection();
    bool testDatabaseConnection();
    bool logCheckOperation(const QString &table_type, const QString &status, const QString &details = "");
    void updateDatabaseStatusUI();
    
    // Database table check functions
    bool check_database_tables(const QString &table_type, const QString &table_names);
    bool check_table_existence(const QString &table_name);
    bool validate_table_structure(const QString &table_name);
    
    // Module check functions
    void check_full_database();
    void check_measure_module();
    void check_power_module();
    void check_evaluate_module();
    void check_simulation_tables();
    void check_attr_tables();

    QStringList collectAllTableNamesFromUI();
    void addTablesFromLineEdit(QLineEdit* lineEdit, QStringList& tableList, const QStringList& defaultTables);
    void check_tables_using_sql_schema(const QStringList& tableNames, const QString& moduleName);

    // Utility functions
    void log_test_step(const QString& test_name, int total_steps, int current_step, 
                      const QString& step_name, const QString& class_name,
                      const QString& function_name, const QString& variable_name,
                      const QString& variable_value);
};

#endif // CHECK_HISDBTABLES_DLG_H
