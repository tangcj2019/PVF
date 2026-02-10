#ifndef CALC_EVALUATE_DLG_H
#define CALC_EVALUATE_DLG_H

#include <QDialog>
#include <QVector>
#include <QPair>
#include <QTimer>
#include "indicatorcalculator.h"
#include "db_mysql_mng.h"
#include "database_config_interface.h"


namespace Ui {
class calc_evaluate_dlg;
}

class calc_evaluate_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT
    //Q_INTERFACES(DatabaseConfigInterface)

public:
    explicit calc_evaluate_dlg(QWidget *parent = nullptr);
    ~calc_evaluate_dlg();

    // DatabaseConfigInterface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) override;
    void updateDatabaseConfig(const db_config &newConfig) ;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) ;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) ;

    bool testConnection();
    bool initializeDatabase();
    void cleanupConnections();

private slots:
    // Auto run controls
    void on_auto_run_start_clicked();
    void on_auto_run_stop_clicked();

    // Weather evaluation
    void on_weather_evaluate_execute_clicked();

    // Power evaluation
    void on_power_evaluate_execute_clicked();

    // Parameter settings
    void on_parameter_set_clicked();

    // Configuration
    void on_save_config_clicked();
    void on_load_config_clicked();

    // Control change handlers
    void on_auto_start_datetime_changed(const QDateTime &datetime);
    void on_auto_end_datetime_changed(const QDateTime &datetime);
    void on_weather_start_datetime_changed(const QDateTime &datetime);
    void on_weather_end_datetime_changed(const QDateTime &datetime);
    void on_power_start_datetime_changed(const QDateTime &datetime);
    void on_power_end_datetime_changed(const QDateTime &datetime);
    void on_weather_data_type_changed(int index);

    // Parameter input change handlers
    void on_max_error_rmse_capacity_changed();
    void on_max_error_rmse_power_changed();
    void on_max_error_mae_changed();
    void on_max_error_accuracy_capacity_changed();
    void on_max_error_accuracy_power_changed();
    void on_learning_rate_changed();

    // 新增：表名配置控件变化处理
    void on_measure_power_table_changed();
    void on_forecast_power_table_changed();
    void on_short_forecast_power_table_changed();
    void on_measure_weather_table_changed();
    void on_forecast_weather_table_changed();
    void on_station_config_table_changed();
    void on_fit1_parameters_table_changed();  // 新增：fit1参数表变化处理
    void on_fit2_parameters_table_changed();  // 新增：fit2参数表变化处理
    void on_fit3_parameters_table_changed();

    // 新增：功率评估结果表变化处理
    void on_power_day_tables_changed();
    void on_power_month_tables_changed();
    void on_power_year_tables_changed();

private:
    Ui::calc_evaluate_dlg *m_ui;
    IndicatorCalculator *m_calculator;
    std::shared_ptr<db_mysql_mng> m_dbManager;
    std::shared_ptr<Logger> m_logger;
    db_config m_currentDbConfig;
    bool m_databaseConnected;

    // 自动运行相关
    QTimer *m_autoRunTimer;
    bool m_autoRunning;
    QString m_moduleName;

    // Configuration parameters
    double m_maxError_rmse_capacity;
    double m_maxError_rmse_power;
    double m_maxError_mae;
    double m_maxError_accuracy_capacity;
    double m_maxError_accuracy_power;
    double m_learningRate;

    // 表名配置 - 评估结果表
    QString m_power_day_tables;
    QString m_power_month_tables;
    QString m_power_year_tables;
    QString m_weather_tables;

    // 新增：表名配置 - 数据源表
    QString m_measure_power_table;          // 实测功率表（原current_power_table）
    QString m_forecast_power_table;         // 预测功率表
    QString m_short_forecast_power_table;   // 短期预测功率表
    QString m_measure_weather_table;        // 实测气象表（原current_weather_table）
    QString m_forecast_weather_table;       // 预测气象表
    QString m_station_config_table;         // 电站配置表
    QString m_fit1_parameters_table;        // 新增：fit1参数配置表
    QString m_fit2_parameters_table;        // 新增：fit2参数配置表
    QString m_fit3_parameters_table;        // 参数配置表

    // 站点配置
    QString m_station_id;

    // 添加日志测试步骤方法
     void log_test_step(const QString& test_name, int total_steps, int current_step,
                          const QString& step_name, const QString& class_name,
                          const QString& function_name, const QString& variable_name,
                          const QString& variable_value);

    void setup_ui();
    void setup_connections();
    void setup_weather_data_types();
    void append_log(const QString &message);
    void auto_save_config();

    // 新增：自动运行相关方法
    void start_auto_run();
    void stop_auto_run();
    void execute_auto_run_tasks();
    void on_auto_run_timeout();

    // 新增：评估执行方法
    void perform_power_day_evaluation(const QDateTime &eval_time);
    void perform_power_month_evaluation(const QDateTime &eval_time);
    void perform_power_year_evaluation(const QDateTime &eval_time);
    void perform_weather_evaluation(const QDateTime &eval_time);

    // 功率指标计算方法
     QVector<double> calculate_power_indicators(const QVector<double> &measure_power,        // 原current_power
                                                  const QVector<double> &forecast_power,
                                                  const QVector<double> &forecast_short_power,
                                                  const QVector<double> &measure_weather,    // 原actual_weather
                                                  const QVector<double> &forecast_weather,
                                                  const QVector<double> &capacity_vector);

    // 月度功率指标计算方法
     QVector<double> calculate_monthly_power_indicators(const QVector<double> &measure_power,    // 原current_power
                                                          const QVector<double> &forecast_power,
                                                          double capacity);

    // 年度功率指标计算方法
     QVector<double> calculate_yearly_power_indicators(const QVector<double> &measure_power,     // 原current_power
                                                         const QVector<double> &forecast_power,
                                                         double capacity);

    // 反馈修正流程
     void perform_feedback_correction(const QVector<double> &results, const QDateTime &eval_time);

    // 气象数据显示更新方法
     void update_weather_display(const QVector<double> &measure_data,      // 原actual_data
                                    const QVector<double> &forecast_data,
                                    double mean_value,
                                    const QVector<double> &measure_80,     // 原actual_80
                                    const QVector<double> &measure_120);   // 原actual_120

    // 数据库操作方法
    bool check_evaluated(const QString &table_name, const QDateTime &eval_time, const QString &station_id);
    bool store_evaluation_results(const QString &table_name, const QDateTime &cur_time,
                                 const QDateTime &data_time, const QVector<double> &results,
                                 const QString &station_id);
    bool store_fit3_parameters(const QDateTime &cur_time, const QVector<double> &errors,
                              double coe_p, double coe_weather, const QString &station_id);

    // 数据获取方法
    QVector<double> get_power_data_for_evaluation(const QString &table_type, const QDateTime &start, const QDateTime &end);
    QVector<double> get_weather_data_for_evaluation(const QString &data_type, const QDateTime &start, const QDateTime &end, bool is_measure);  // 原is_actual改为is_measure
    double get_station_capacity(const QString &station_id);
    QVector<double> get_fit3_parameters(const QString &station_id);

    // 新增：表名获取方法
    QString get_power_table_name(const QString &table_type) const;
    QString get_weather_table_name(bool is_measure) const;  // 原is_actual改为is_measure
    QString get_station_config_table_name() const;
    QString get_fit1_parameters_table_name() const;  // 新增：fit1参数表名获取
    QString get_fit2_parameters_table_name() const;  // 新增：fit2参数表名获取
    QString get_fit3_parameters_table_name() const;

    // Evaluation functions
    void perform_weather_evaluation();
    void perform_power_evaluation();
    void update_parameter_display();

    // Configuration management
    void save_config();
    void load_config();

    // Database operations
    bool checkDatabaseConnection();

    // Data retrieval functions
    QVector<double> get_weather_data(const QString &data_type, const QDateTime &start, const QDateTime &end, bool is_measure);  // 原is_actual改为is_measure
    QVector<double> get_power_data(const QString &data_type, const QDateTime &start, const QDateTime &end);
    double get_station_capacity();

    // 时间处理函数
    QDateTime round_to_15_minutes(const QDateTime &datetime);
    QDateTime get_day_evaluation_time(const QDateTime &current_time);
    QDateTime get_month_evaluation_time(const QDateTime &current_time);
    QDateTime get_year_evaluation_time(const QDateTime &current_time);
    // 辅助计算方法
       double calculate_weather_indicators_single_point(const QDateTime &current_time, const QString &data_type);

    // 气象评估存储函数 - 添加data_type参数
     bool store_weather_evaluation_results(const QString &table_name, const QDateTime &cur_time,
                                            const QDateTime &data_time, const QVector<double> &weather_results,
                                            const QString &station_id, const QString &data_type);

     QVector<double> calculate_weather_indicators(const QVector<double> &measure_data,
                                                    const QVector<double> &forecast_data,
                                                    const QString &data_type);

     QVector<QDateTime> generate_15min_time_series(const QDateTime &start_time, const QDateTime &end_time);
private:
    // 新增时间处理函数声明
    int calculate_data_point_count(const QDateTime &start_time, const QDateTime &end_time);
    bool validate_time_range(const QDateTime &start_time, const QDateTime &end_time);
    QPair<QDateTime, QDateTime> get_previous_day_range(const QDateTime &current_time);
    QPair<QDateTime, QDateTime> get_previous_month_range(const QDateTime &current_time);
    QPair<QDateTime, QDateTime> get_previous_year_range(const QDateTime &current_time);
};

#endif // CALC_EVALUATE_DLG_H
