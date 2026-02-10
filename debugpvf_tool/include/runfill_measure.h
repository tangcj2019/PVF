#ifndef RUNFILL_MEASURE_H
#define RUNFILL_MEASURE_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <QDateTime>
#include <QStringList>
#include <QVector>
#include <memory>
#include "db_mysql_mng.h"
#include "database_config_interface.h"
#include "physical_model_generator.h"

class runfill_measure : public QObject, public DatabaseConfigInterface
{
    Q_OBJECT
    //Q_INTERFACES(DatabaseConfigInterface)

public:
    explicit runfill_measure(QObject *parent = nullptr);
    ~runfill_measure();

    // DatabaseConfigInterface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) override;
    void updateDatabaseConfig(const db_config &newConfig) override;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) override;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) override;

    // 主要数据填充功能
    bool fill_measured_data(const QString &table_type, const QDateTime &start_time, 
                           const QDateTime &end_time, double base_value, 
                           const QStringList &table_names);
    bool fill_measured_data_previous(const QString &table_type, const QDateTime &start_time,
                                    const QDateTime &end_time, double base_value,
                                    const QStringList &table_names);
    
    bool fill_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                          double base_value, const QStringList &table_names);
    bool fill_weather_data_previous(const QDateTime &start_time, const QDateTime &end_time,
                                   double base_value, const QStringList &table_names);

    // 单独气象数据类型生成
    bool fill_single_weather_data(const QString &data_type, const QDateTime &start_time,
                                const QDateTime &end_time, double base_value,
                                const QStringList &table_names);

    // 数据去重功能
    bool deduplicate_measured_data(const QDateTime &start_time, const QDateTime &end_time,
                                  const QString &table_name);
    bool deduplicate_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                                 const QString &table_name);

    // 自动运行控制
    void start_auto_run();
    void stop_auto_run();
    bool is_auto_running() const;

    // 参数设置
    void set_station_parameters(const QString &station_id, double station_capacity,
                               double max_efficiency, double longitude, double latitude);
    void set_data_parameters(const QString &table_type, const QString &algorithm,
                            double base_value, const QStringList &table_names);

    // 状态检查
    bool check_database_connection(db_mysql_mng::ConnectionType type = db_mysql_mng::TemporaryConnection);
    QString get_last_error() const;

private slots:
    void on_auto_run_timeout();

private:
    // 数据库管理
    std::shared_ptr<db_mysql_mng> m_dbManager;
    db_config m_currentDbConfig;
    bool m_databaseConnected;
    
    // 物理模型
    physical_model_generator m_physical_model;
    
    // 自动运行控制
    QTimer* m_autoRunTimer;
    bool m_autoRunning;
    QString m_moduleName;
    
    // 站点参数
    QString m_stationId;
    double m_stationCapacity;
    double m_maxEfficiency;
    double m_longitude;
    double m_latitude;
    
    // 数据生成参数
    QHash<QString, QString> m_algorithms;          // table_type -> algorithm
    QHash<QString, double> m_baseValues;           // table_type -> base_value
    QHash<QString, QStringList> m_tableNames;      // table_type -> table_names
    
    // 错误处理
    QString m_lastError;
    QElapsedTimer m_operationTimer;

    // 私有方法
    void initialize();
    void cleanup();
    
    // 数据生成核心方法
    bool generate_measured_data_points(const QString &table_type, const QDateTime &start_time,
                                      const QDateTime &end_time, double base_value,
                                      QVector<QString> &data_points);
    bool generate_weather_data_points(const QDateTime &start_time, const QDateTime &end_time,
                                     double base_value, QVector<QString> &data_points);
    
    // 数据库操作方法
    bool store_measured_data_to_table(const QString &table_type, const QDateTime &start_time,
                                     const QDateTime &end_time, const QVector<QString> &data_points,
                                     const QString &table_name);
    bool store_weather_data_to_table(const QDateTime &start_time, const QDateTime &end_time,
                                    const QVector<QString> &data_points, const QString &table_name);
    bool store_single_weather_data_to_table(const QString &data_type, const QDateTime &start_time,
                                          const QDateTime &end_time, const QVector<QString> &data_points,
                                          const QString &table_name);
    
    // 数据验证和转换
    bool validate_parameters(const QString &table_type, const QDateTime &start_time,
                            const QDateTime &end_time) const;
    QString generate_data_point(const QString &table_type, const QDateTime &timestamp,
                               double base_value, bool use_physical_model = false);
    
    // 自动运行任务
    void execute_auto_run_tasks();
    
    // 日志记录
    void log_operation(const QString &operation, const QString &message);


    // 新增：时间取整工具方法
    QDateTime roundTo15Minutes(const QDateTime &datetime) const;
    QDateTime calculateStartTime(const QDateTime &start_time) const;
    QDateTime calculateEndTime(const QDateTime &end_time) const;


    // 新增：表字段映射方法
        QString get_value_field_for_table_type(const QString &table_type) const;
        QString get_time_field_for_table_type(const QString &table_type) const;
};

#endif // RUNFILL_MEASURE_H
