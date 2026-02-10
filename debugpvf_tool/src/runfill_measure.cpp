#include "runfill_measure.h"
#include <QDebug>
#include <QDateTime>
#include <QRandomGenerator>
#include <QThread>

///Batch 1: Core Structure and Database Implementation
//Batch 2: Core Data Fill Methods
// Constants
const int MEASURE_DATA_POINTS_PER_DAY = 96; // 15-minute intervals
const int AUTO_RUN_INTERVAL = 15 * 60 * 1000; // 15 minutes

runfill_measure::runfill_measure(QObject *parent)
    : QObject(parent)
    , m_dbManager(nullptr)
    , m_databaseConnected(false)
    , m_autoRunTimer(nullptr)
    , m_autoRunning(false)
    , m_moduleName("runfill_measure")
    , m_stationCapacity(0.0)
    , m_maxEfficiency(0.0)
    , m_longitude(0.0)
    , m_latitude(0.0)
{
    initialize();
}

runfill_measure::~runfill_measure()
{
    cleanup();
}

void runfill_measure::initialize()
{
    // Initialize auto-run timer
    m_autoRunTimer = new QTimer(this);
    connect(m_autoRunTimer, &QTimer::timeout, this, &runfill_measure::on_auto_run_timeout);
    
    // Initialize operation timer
    m_operationTimer.start();
    
    qDebug() << "runfill_measure initialized successfully";
}

void runfill_measure::cleanup()
{
    stop_auto_run();
    
    if (m_autoRunTimer) {
        m_autoRunTimer->stop();
        delete m_autoRunTimer;
        m_autoRunTimer = nullptr;
    }
    
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
    }
    
    qDebug() << "runfill_measure cleanup completed";
}

// DatabaseConfigInterface implementation
void runfill_measure::setDatabaseManager(std::shared_ptr<db_mysql_mng> manager)
{
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::TemporaryConnection);
    }
    
    m_dbManager = manager;
    if (m_dbManager) {
        if (m_dbManager->connectDB(db_mysql_mng::TemporaryConnection)) {
            m_databaseConnected = true;
            qDebug() << "Database manager injected and connected successfully";
        }
    }
}

void runfill_measure::updateDatabaseConfig(const db_config &newConfig)
{
    m_currentDbConfig = newConfig;

    if (m_dbManager) {
        m_dbManager->setConfig(m_currentDbConfig);
        m_dbManager->connectDB(db_mysql_mng::TemporaryConnection);
    }

    qDebug() << "Database configuration updated";
}

void runfill_measure::onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type)
{
    m_databaseConnected = connected;

    QString connectionType = (type == db_mysql_mng::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";

    log_operation("DatabaseConnectionChanged", 
                 QString("%1 connection %2").arg(connectionType).arg(status));
}

void runfill_measure::onAutoRunStatusChanged(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";
    log_operation("AutoRunStatusChanged", 
                 QString("Auto-run %1 for module: %2").arg(status).arg(moduleName));
}

bool runfill_measure::check_database_connection(db_mysql_mng::ConnectionType type)
{
    if (!m_dbManager) {
        m_lastError = "Database manager is not available";
        return false;
    }

    if (!m_dbManager->isConnected(type)) {
        if (!m_dbManager->connectDB(type)) {
            m_lastError = "Failed to connect to database";
            return false;
        }
    }

    m_databaseConnected = true;
    return true;
}

QString runfill_measure::get_last_error() const
{
    return m_lastError;
}

void runfill_measure::log_operation(const QString &operation, const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString logMessage = QString("[%1] %2: %3").arg(timestamp).arg(operation).arg(message);
    qDebug() << logMessage;
}

//Batch 2: Core Data Fill Methods
// Core data fill methods
bool runfill_measure::fill_measured_data(const QString &table_type, const QDateTime &start_time, 
                                       const QDateTime &end_time, double base_value, 
                                       const QStringList &table_names)
{
    m_operationTimer.restart();
    
    if (!validate_parameters(table_type, start_time, end_time)) {
        return false;
    }

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return false;
    }

    try {
        log_operation("fill_measured_data", 
                     QString("Starting %1 data generation with physical model").arg(table_type));

        // Generate data points using physical model
        QVector<QString> data_points;
        if (!generate_measured_data_points(table_type, start_time, end_time, base_value, data_points)) {
            m_lastError = "Failed to generate data points";
            return false;
        }

        // Store data to all specified tables
        bool all_success = true;
        for (const QString &table_name : table_names) {
            if (!store_measured_data_to_table(table_type, start_time, end_time, data_points, table_name)) {
                all_success = false;
                log_operation("fill_measured_data", 
                             QString("Failed to store data to table: %1").arg(table_name));
            } else {
                log_operation("fill_measured_data", 
                             QString("Successfully stored data to table: %1").arg(table_name));
            }
        }

        qint64 elapsed = m_operationTimer.elapsed();
        log_operation("fill_measured_data", 
                     QString("Completed in %1 ms. Success: %2").arg(elapsed).arg(all_success));

        return all_success;

    } catch (const std::exception &e) {
        m_lastError = QString("Exception: %1").arg(e.what());
        log_operation("fill_measured_data", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

bool runfill_measure::fill_measured_data_previous(const QString &table_type, const QDateTime &start_time,
                                                const QDateTime &end_time, double base_value,
                                                const QStringList &table_names)
{
    m_operationTimer.restart();

    if (!validate_parameters(table_type, start_time, end_time)) {
        return false;
    }

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return false;
    }

    try {
        // 使用取整后的时间范围
        QDateTime rounded_start = calculateStartTime(start_time);
        QDateTime rounded_end = calculateEndTime(end_time);

        log_operation("fill_measured_data_previous",
                     QString("Starting %1 data generation with previous value method from %2 to %3")
                     .arg(table_type)
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));

        // For previous value method, we use a simplified approach
        QVector<QString> data_points;

        // Calculate total intervals (15 minutes each) using rounded times
        int total_intervals = rounded_start.daysTo(rounded_end) * MEASURE_DATA_POINTS_PER_DAY + 1;
        QDateTime current_time = rounded_start;

        for (int i = 0; i < total_intervals; i++) {
            // Use base value with small random variation for previous value method
            double variation = (QRandomGenerator::global()->generateDouble() - 0.5) * base_value * 0.1;
            double value = qMax(0.0, base_value + variation);
            data_points.append(QString::number(value, 'f', 2));
            current_time = current_time.addSecs(15 * 60);
        }

        // Store data to all specified tables
        bool all_success = true;
        for (const QString &table_name : table_names) {
            if (!store_measured_data_to_table(table_type, rounded_start, rounded_end, data_points, table_name)) {
                all_success = false;
                log_operation("fill_measured_data_previous",
                             QString("Failed to store data to table: %1").arg(table_name));
            }
        }

        qint64 elapsed = m_operationTimer.elapsed();
        log_operation("fill_measured_data_previous",
                     QString("Completed in %1 ms. Success: %2 (time range: %3 to %4)")
                     .arg(elapsed).arg(all_success)
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));

        return all_success;

    } catch (const std::exception &e) {
        m_lastError = QString("Exception: %1").arg(e.what());
        log_operation("fill_measured_data_previous", QString("Exception: %1").arg(e.what()));
        return false;
    }
}



bool runfill_measure::fill_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                                      double base_value, const QStringList &table_names)
{
    m_operationTimer.restart();
    
    if (!validate_parameters("weather", start_time, end_time)) {
        return false;
    }

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return false;
    }

    try {
        log_operation("fill_weather_data", "Starting weather data generation with physical model");

        // Generate weather data points using physical model
        QVector<QString> data_points;
        if (!generate_weather_data_points(start_time, end_time, base_value, data_points)) {
            m_lastError = "Failed to generate weather data points";
            return false;
        }

        // Store data to all specified tables
        bool all_success = true;
        for (const QString &table_name : table_names) {
            if (!store_weather_data_to_table(start_time, end_time, data_points, table_name)) {
                all_success = false;
                log_operation("fill_weather_data", 
                             QString("Failed to store data to table: %1").arg(table_name));
            } else {
                log_operation("fill_weather_data", 
                             QString("Successfully stored data to table: %1").arg(table_name));
            }
        }

        qint64 elapsed = m_operationTimer.elapsed();
        log_operation("fill_weather_data", 
                     QString("Completed in %1 ms. Success: %2").arg(elapsed).arg(all_success));

        return all_success;

    } catch (const std::exception &e) {
        m_lastError = QString("Exception: %1").arg(e.what());
        log_operation("fill_weather_data", QString("Exception: %1").arg(e.what()));
        return false;
    }
}
bool runfill_measure::fill_weather_data_previous(const QDateTime &start_time, const QDateTime &end_time,
                                               double base_value, const QStringList &table_names)
{
    m_operationTimer.restart();

    if (!validate_parameters("weather", start_time, end_time)) {
        return false;
    }

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return false;
    }

    try {
        // 使用取整后的时间范围
        QDateTime rounded_start = calculateStartTime(start_time);
        QDateTime rounded_end = calculateEndTime(end_time);

        log_operation("fill_weather_data_previous",
                     QString("Starting weather data generation with previous value method from %1 to %2")
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));

        // For previous value method, use base value with variations
        QVector<QString> data_points;

        // Calculate total intervals (15 minutes each) using rounded times
        int total_intervals = rounded_start.daysTo(rounded_end) * MEASURE_DATA_POINTS_PER_DAY + 1;
        QDateTime current_time = rounded_start;

        for (int i = 0; i < total_intervals; i++) {
            // Use base value with small random variation
            double variation = (QRandomGenerator::global()->generateDouble() - 0.5) * base_value * 0.05;
            double value = qMax(0.0, base_value + variation);
            data_points.append(QString::number(value, 'f', 2));
            current_time = current_time.addSecs(15 * 60);
        }

        // Store data to all specified tables
        bool all_success = true;
        for (const QString &table_name : table_names) {
            if (!store_weather_data_to_table(rounded_start, rounded_end, data_points, table_name)) {
                all_success = false;
                log_operation("fill_weather_data_previous",
                             QString("Failed to store data to table: %1").arg(table_name));
            }
        }

        qint64 elapsed = m_operationTimer.elapsed();
        log_operation("fill_weather_data_previous",
                     QString("Completed in %1 ms. Success: %2 (time range: %3 to %4)")
                     .arg(elapsed).arg(all_success)
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));

        return all_success;

    } catch (const std::exception &e) {
        m_lastError = QString("Exception: %1").arg(e.what());
        log_operation("fill_weather_data_previous", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

bool runfill_measure::fill_single_weather_data(const QString &data_type, const QDateTime &start_time,
                                             const QDateTime &end_time, double base_value,
                                             const QStringList &table_names)
{
    m_operationTimer.restart();
    
    if (!validate_parameters(data_type, start_time, end_time)) {
        return false;
    }

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return false;
    }

    try {
        log_operation("fill_single_weather_data", 
                     QString("Starting %1 data generation").arg(data_type));

        // 生成指定类型的气象数据
        QVector<QString> data_points = 
            m_physical_model.generate_weather_batch_data(data_type, start_time, end_time, 
                                                       base_value, m_longitude, m_latitude);

        // 存储数据到指定表
        bool all_success = true;
        for (const QString &table_name : table_names) {
            if (!store_single_weather_data_to_table(data_type, start_time, end_time, 
                                                  data_points, table_name)) {
                all_success = false;
                log_operation("fill_single_weather_data", 
                             QString("Failed to store %1 data to table: %2").arg(data_type).arg(table_name));
            }
        }

        qint64 elapsed = m_operationTimer.elapsed();
        log_operation("fill_single_weather_data", 
                     QString("Completed %1 in %2 ms. Success: %3").arg(data_type).arg(elapsed).arg(all_success));

        return all_success;

    } catch (const std::exception &e) {
        m_lastError = QString("Exception in fill_single_weather_data: %1").arg(e.what());
        return false;
    }
}

//Batch 3: Data Generation and Storage Methods

// Data generation and storage methods
bool runfill_measure::generate_measured_data_points(const QString &table_type, const QDateTime &start_time,
                                                  const QDateTime &end_time, double base_value,
                                                  QVector<QString> &data_points)
{
    data_points.clear();

        try {
            // 使用取整后的时间范围
            QDateTime rounded_start = calculateStartTime(start_time);
            QDateTime rounded_end = calculateEndTime(end_time);

            // Calculate total intervals (15 minutes each)
            int total_intervals = rounded_start.daysTo(rounded_end) * MEASURE_DATA_POINTS_PER_DAY + 1;
            if (total_intervals <= 0) {
                m_lastError = "Invalid time range after rounding";
                return false;
            }

            QDateTime current_time = rounded_start;

            for (int i = 0; i < total_intervals; i++) {
                QString data_point = generate_data_point(table_type, current_time, base_value, true);
                data_points.append(data_point);
                current_time = current_time.addSecs(15 * 60); // 精确的15分钟间隔
            }

            log_operation("generate_measured_data_points",
                         QString("Generated %1 data points for %2 from %3 to %4")
                         .arg(data_points.size()).arg(table_type)
                         .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                         .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));
            return true;

        } catch (const std::exception &e) {
            m_lastError = QString("Data generation failed: %1").arg(e.what());
            return false;
        }
}

bool runfill_measure::generate_weather_data_points(const QDateTime &start_time, const QDateTime &end_time,
                                                 double base_value, QVector<QString> &data_points)
{
    data_points.clear();

        try {
            // 使用取整后的时间范围
            QDateTime rounded_start = calculateStartTime(start_time);
            QDateTime rounded_end = calculateEndTime(end_time);

            // 使用物理模型生成完整的气象数据集
            QMap<QString, QVector<QString>> weather_dataset =
                m_physical_model.generate_complete_weather_dataset(rounded_start, rounded_end, base_value,
                                                                 m_longitude, m_latitude);

            // 返回温度数据作为主要数据点（兼容原有接口）
            data_points = weather_dataset["temperature"];

            log_operation("generate_weather_data_points",
                         QString("Generated complete weather dataset with %1 time points from %2 to %3")
                         .arg(data_points.size())
                         .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                         .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));
            return true;

        } catch (const std::exception &e) {
            m_lastError = QString("Weather data generation failed: %1").arg(e.what());
            return false;
        }
}



bool runfill_measure::store_weather_data_to_table(const QDateTime &start_time, const QDateTime &end_time,
                                                const QVector<QString> &data_points, const QString &table_name)
{
    if (!m_dbManager || !m_databaseConnected) {
        m_lastError = "Database not connected";
        return false;
    }

    try {
        // 使用取整后的时间范围
        QDateTime rounded_start = calculateStartTime(start_time);
        QDateTime rounded_end = calculateEndTime(end_time);

        // 生成完整的气象数据集
        QMap<QString, QVector<QString>> weather_dataset =
            m_physical_model.generate_complete_weather_dataset(rounded_start, rounded_end,
                                                             data_points.isEmpty() ? 25.0 : data_points[0].toDouble(),
                                                             m_longitude, m_latitude);

        // 清除时间范围内的现有数据
        QString delete_sql = QString("DELETE FROM `%1` WHERE curtime >= '%2' AND curtime <= '%3'")
                            .arg(table_name)
                            .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss"));

        if (!m_dbManager->executeQuery(delete_sql)) {
            m_lastError = QString("Failed to clear existing data: %1").arg(m_dbManager->m_query.lastError().text());
            return false;
        }

        // 插入完整的气象数据，使用取整的时间戳
        QDateTime current_time = rounded_start;
        int inserted_count = 0;
        int total_points = weather_dataset["temperature"].size();

        for (int i = 0; i < total_points; i++) {
            QString insert_sql = QString("INSERT INTO `%1` (curtime, station_id, temperature, humidity, "
                                        "radiation, windspeed, airpressure, cloudcover) "
                                        "VALUES ('%2', '%3', '%4', '%5', '%6', '%7', '%8', '%9')")
                                .arg(table_name)
                                .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
                                .arg(m_stationId)
                                .arg(weather_dataset["temperature"][i])
                                .arg(weather_dataset["humidity"][i])
                                .arg(weather_dataset["radiation"][i])
                                .arg(weather_dataset["windspeed"][i])
                                .arg(weather_dataset["airpressure"][i])
                                .arg(weather_dataset["cloudcover"][i]);

            if (!m_dbManager->executeQuery(insert_sql)) {
                m_lastError = QString("Failed to insert weather data: %1").arg(m_dbManager->m_query.lastError().text());
                return false;
            }

            inserted_count++;
            current_time = current_time.addSecs(15 * 60); // 精确的15分钟间隔
        }

        log_operation("store_weather_data_to_table",
                     QString("Inserted %1 complete weather records to table %2 with 15-minute intervals from %3 to %4")
                     .arg(inserted_count).arg(table_name)
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));
        return true;

    } catch (const std::exception &e) {
        m_lastError = QString("Weather storage failed: %1").arg(e.what());
        return false;
    }
}

bool runfill_measure::store_single_weather_data_to_table(const QString &data_type, const QDateTime &start_time,
                                                       const QDateTime &end_time, const QVector<QString> &data_points,
                                                       const QString &table_name)
{
    if (!m_dbManager || !m_databaseConnected) {
        m_lastError = "Database not connected";
        return false;
    }

    try {
        // 使用取整后的时间范围
        QDateTime rounded_start = calculateStartTime(start_time);
        QDateTime rounded_end = calculateEndTime(end_time);

        // 清除时间范围内的现有数据
        QString delete_sql = QString("DELETE FROM `%1` WHERE curtime >= '%2' AND curtime <= '%3'")
                            .arg(table_name)
                            .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss"));

        if (!m_dbManager->executeQuery(delete_sql)) {
            m_lastError = QString("Failed to clear existing data: %1").arg(m_dbManager->m_query.lastError().text());
            return false;
        }

        // 插入单种气象数据，使用取整的时间戳
        QDateTime current_time = rounded_start;
        int inserted_count = 0;

        for (int i = 0; i < data_points.size(); i++) {
            QString insert_sql;

            // 根据数据类型构建不同的SQL语句
            if (data_type == "temperature") {
                insert_sql = QString("INSERT INTO `%1` (curtime, station_id, temperature) "
                                    "VALUES ('%2', '%3', '%4')")
                            .arg(table_name)
                            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(m_stationId)
                            .arg(data_points[i]);
            } else if (data_type == "humidity") {
                insert_sql = QString("INSERT INTO `%1` (curtime, station_id, humidity) "
                                    "VALUES ('%2', '%3', '%4')")
                            .arg(table_name)
                            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(m_stationId)
                            .arg(data_points[i]);
            } else if (data_type == "radiation") {
                insert_sql = QString("INSERT INTO `%1` (curtime, station_id, radiation) "
                                    "VALUES ('%2', '%3', '%4')")
                            .arg(table_name)
                            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(m_stationId)
                            .arg(data_points[i]);
            } else {
                // 通用结构
                insert_sql = QString("INSERT INTO `%1` (curtime, station_id, value) "
                                    "VALUES ('%2', '%3', '%4')")
                            .arg(table_name)
                            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(m_stationId)
                            .arg(data_points[i]);
            }

            if (!m_dbManager->executeQuery(insert_sql)) {
                m_lastError = QString("Failed to insert %1 data: %2").arg(data_type).arg(m_dbManager->m_query.lastError().text());
                return false;
            }

            inserted_count++;
            current_time = current_time.addSecs(15 * 60); // 精确的15分钟间隔
        }

        log_operation("store_single_weather_data_to_table",
                     QString("Inserted %1 %2 records to table %3 with 15-minute intervals from %4 to %5")
                     .arg(inserted_count).arg(data_type).arg(table_name)
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));
        return true;

    } catch (const std::exception &e) {
        m_lastError = QString("Single weather storage failed: %1").arg(e.what());
        return false;
    }
}
//Batch 4: Deduplication and Auto-run Methods
bool runfill_measure::deduplicate_measured_data(const QDateTime &start_time, const QDateTime &end_time,
                                              const QString &table_name)
{
    m_operationTimer.restart();

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return false;
    }

    try {
        // 使用取整后的时间范围
        QDateTime rounded_start = calculateStartTime(start_time);
        QDateTime rounded_end = calculateEndTime(end_time);

        log_operation("deduplicate_measured_data",
                     QString("Starting deduplication for table: %1 from %2 to %3")
                     .arg(table_name)
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));

        // Remove duplicate records based on curtime and station_id
        QString dedup_sql = QString(
            "DELETE t1 FROM `%1` t1 "
            "INNER JOIN `%1` t2 "
            "WHERE t1.id < t2.id " // Assuming auto-increment ID field
            "AND t1.curtime = t2.curtime "
            "AND t1.station_id = t2.station_id "
            "AND t1.curtime >= '%2' "
            "AND t1.curtime <= '%3'")
            .arg(table_name)
            .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss"));

        if (m_dbManager->executeQuery(dedup_sql)) {
            int affected_rows = m_dbManager->m_query.numRowsAffected();
            qint64 elapsed = m_operationTimer.elapsed();

            log_operation("deduplicate_measured_data",
                         QString("Removed %1 duplicate records in %2 ms (time range: %3 to %4)")
                         .arg(affected_rows).arg(elapsed)
                         .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                         .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));
            return true;
        } else {
            m_lastError = QString("Deduplication failed: %1").arg(m_dbManager->m_query.lastError().text());
            return false;
        }

    } catch (const std::exception &e) {
        m_lastError = QString("Deduplication exception: %1").arg(e.what());
        return false;
    }
}
bool runfill_measure::deduplicate_weather_data(const QDateTime &start_time, const QDateTime &end_time,
                                             const QString &table_name)
{
    m_operationTimer.restart();

    if (!check_database_connection(db_mysql_mng::TemporaryConnection)) {
        return false;
    }

    try {
        // 使用取整后的时间范围
        QDateTime rounded_start = calculateStartTime(start_time);
        QDateTime rounded_end = calculateEndTime(end_time);

        log_operation("deduplicate_weather_data",
                     QString("Starting weather deduplication for table: %1 from %2 to %3")
                     .arg(table_name)
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));

        // Remove duplicate weather records
        QString dedup_sql = QString(
            "DELETE t1 FROM `%1` t1 "
            "INNER JOIN `%1` t2 "
            "WHERE t1.id < t2.id "
            "AND t1.curtime = t2.curtime "
            "AND t1.station_id = t2.station_id "
            "AND t1.curtime >= '%2' "
            "AND t1.curtime <= '%3'")
            .arg(table_name)
            .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
            .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss"));

        if (m_dbManager->executeQuery(dedup_sql)) {
            int affected_rows = m_dbManager->m_query.numRowsAffected();
            qint64 elapsed = m_operationTimer.elapsed();

            log_operation("deduplicate_weather_data",
                         QString("Removed %1 duplicate weather records in %2 ms (time range: %3 to %4)")
                         .arg(affected_rows).arg(elapsed)
                         .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                         .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));
            return true;
        } else {
            m_lastError = QString("Weather deduplication failed: %1").arg(m_dbManager->m_query.lastError().text());
            return false;
        }

    } catch (const std::exception &e) {
        m_lastError = QString("Weather deduplication exception: %1").arg(e.what());
        return false;
    }
}

// Auto-run control methods
void runfill_measure::start_auto_run()
{
    if (m_autoRunning) {
        log_operation("start_auto_run", "Auto-run is already active");
        return;
    }

    if (!check_database_connection(db_mysql_mng::PersistentConnection)) {
        m_lastError = "Cannot start auto-run: database connection failed";
        return;
    }

    m_autoRunning = true;
    m_autoRunTimer->start(AUTO_RUN_INTERVAL);
    
    // Set auto-run status in database manager
    if (m_dbManager) {
        m_dbManager->setAutoRunning(true, m_moduleName);
    }
    
    log_operation("start_auto_run", "Auto-run started successfully");
    
    // Execute immediately
    QTimer::singleShot(1000, this, &runfill_measure::execute_auto_run_tasks);
}

void runfill_measure::stop_auto_run()
{
    if (!m_autoRunning) {
        return;
    }

    m_autoRunning = false;
    m_autoRunTimer->stop();
    
    // Clear auto-run status
    if (m_dbManager) {
        m_dbManager->setAutoRunning(false, m_moduleName);
    }
    
    // Close persistent connection
    if (m_dbManager) {
        m_dbManager->closeConnection(db_mysql_mng::PersistentConnection);
    }

    log_operation("stop_auto_run", "Auto-run stopped");
}

bool runfill_measure::is_auto_running() const
{
    return m_autoRunning;
}

void runfill_measure::on_auto_run_timeout()
{
    if (m_autoRunning) {
        execute_auto_run_tasks();
    }
}

void runfill_measure::execute_auto_run_tasks()
{
    if (!m_autoRunning) {
        return;
    }

    log_operation("execute_auto_run_tasks", "Starting auto-run tasks execution");

    // Check if persistent connection is still valid
    if (!check_database_connection(db_mysql_mng::PersistentConnection)) {
        log_operation("execute_auto_run_tasks", "Persistent connection lost, stopping auto-run");
        stop_auto_run();
        return;
    }

    try {
        QDateTime now = QDateTime::currentDateTime();
        // 使用取整后的时间范围，确保与15分钟间隔对齐
        QDateTime start_time = calculateStartTime(now.addSecs(-900)); // Past 15 minutes
        QDateTime end_time = calculateEndTime(now.addSecs(900));     // Next 15 minutes

        log_operation("execute_auto_run_tasks",
                     QString("Processing time range: %1 to %2")
                     .arg(start_time.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(end_time.toString("yyyy-MM-dd hh:mm:ss")));

        // Execute data generation for all configured table types
        for (const QString &table_type : m_algorithms.keys()) {
            QString algorithm = m_algorithms.value(table_type);
            double base_value = m_baseValues.value(table_type, 0.0);
            QStringList table_names = m_tableNames.value(table_type);

            if (algorithm == "Physical Simulator") {
                if (table_type == "weather") {
                    fill_weather_data(start_time, end_time, base_value, table_names);
                } else {
                    fill_measured_data(table_type, start_time, end_time, base_value, table_names);
                }
            } else {
                if (table_type == "weather") {
                    fill_weather_data_previous(start_time, end_time, base_value, table_names);
                } else {
                    fill_measured_data_previous(table_type, start_time, end_time, base_value, table_names);
                }
            }
        }

        log_operation("execute_auto_run_tasks", "Auto-run tasks completed with 15-minute interval alignment");

    } catch (const std::exception &e) {
        log_operation("execute_auto_run_tasks", QString("Exception: %1").arg(e.what()));
    }
}
//Batch 5: Parameter Management and Utility Methods

// Parameter management methods
void runfill_measure::set_station_parameters(const QString &station_id, double station_capacity,
                                           double max_efficiency, double longitude, double latitude)
{
    m_stationId = station_id;
    m_stationCapacity = station_capacity;
    m_maxEfficiency = max_efficiency;
    m_longitude = longitude;
    m_latitude = latitude;
    
    log_operation("set_station_parameters", 
                 QString("Station: %1, Capacity: %2, Location: (%3, %4)")
                 .arg(station_id).arg(station_capacity).arg(longitude).arg(latitude));
}

void runfill_measure::set_data_parameters(const QString &table_type, const QString &algorithm,
                                        double base_value, const QStringList &table_names)
{
    m_algorithms[table_type] = algorithm;
    m_baseValues[table_type] = base_value;
    m_tableNames[table_type] = table_names;
    
    log_operation("set_data_parameters", 
                 QString("Table type: %1, Algorithm: %2, Base value: %3, Tables: %4")
                 .arg(table_type).arg(algorithm).arg(base_value).arg(table_names.join(", ")));
}

// Utility methods
bool runfill_measure::validate_parameters(const QString &table_type, const QDateTime &start_time,
                                        const QDateTime &end_time) const
{
    /*if (table_type.isEmpty()) {
        m_lastError = "Table type cannot be empty";
        return false;
    }

    if (!start_time.isValid() || !end_time.isValid()) {
        m_lastError = "Invalid time range";
        return false;
    }

    if (start_time > end_time) {
        m_lastError = "Start time cannot be after end time";
        return false;
    }

    if (m_stationId.isEmpty()) {
        m_lastError = "Station ID not set";
        return false;
    }
*/
    return true;
}



QString runfill_measure::generate_data_point(const QString &table_type, const QDateTime &timestamp,
                                           double base_value, bool use_physical_model)
{
    if (use_physical_model) {
        // 支持8种气象数据类型 - 使用原有的批量生成函数
        if (table_type == "temperature") {
            QVector<QString> temp_data = m_physical_model.generate_temperature_data(timestamp, timestamp, base_value, m_longitude, m_latitude);
            return temp_data.isEmpty() ? QString::number(base_value, 'f', 2) : temp_data.first();
        }
        else if (table_type == "humidity") {
            QVector<QString> humidity_data = m_physical_model.generate_humidity_data(timestamp, timestamp, base_value, m_longitude, m_latitude);
            return humidity_data.isEmpty() ? QString::number(base_value, 'f', 2) : humidity_data.first();
        }
        else if (table_type == "radiation") {
            QVector<QString> radiation_data = m_physical_model.generate_radiation_data(timestamp, timestamp, base_value, m_longitude, m_latitude);
            return radiation_data.isEmpty() ? QString::number(base_value, 'f', 2) : radiation_data.first();
        }
        else if (table_type == "windspeed") {
            QVector<QString> windspeed_data = m_physical_model.generate_windspeed_data(timestamp, timestamp, base_value, m_longitude, m_latitude);
            return windspeed_data.isEmpty() ? QString::number(base_value, 'f', 2) : windspeed_data.first();
        }
        else if (table_type == "airpressure") {
            QVector<QString> airpressure_data = m_physical_model.generate_airpressure_data(timestamp, timestamp, base_value, m_longitude, m_latitude);
            return airpressure_data.isEmpty() ? QString::number(base_value, 'f', 2) : airpressure_data.first();
        }
        else if (table_type == "cloudcover") {
            QVector<QString> cloudcover_data = m_physical_model.generate_cloudcover_data(timestamp, timestamp, base_value, m_longitude, m_latitude);
            return cloudcover_data.isEmpty() ? QString::number(base_value, 'f', 2) : cloudcover_data.first();
        }
        else if (table_type == "weather_station") {
            QVector<QString> station_data = m_physical_model.generate_weather_station_data(timestamp, timestamp, m_longitude, m_latitude);
            return station_data.isEmpty() ? "default_station" : station_data.first();
        }
        else if (table_type == "weather_forecast") {
            QVector<QString> forecast_data = m_physical_model.generate_weather_forecast_data(timestamp, timestamp, m_longitude, m_latitude);
            return forecast_data.isEmpty() ? timestamp.toString("yyyy-MM-dd hh:mm:ss") : forecast_data.first();
        }
        // 支持3种新数据类型
        else if (table_type == "total_e") {
            QVector<QString> total_e_data = m_physical_model.generate_total_e_data(timestamp, timestamp, base_value, m_stationCapacity, m_longitude, m_latitude);
            return total_e_data.isEmpty() ? QString::number(base_value, 'f', 2) : total_e_data.first();
        }
        else if (table_type == "total_p") {
            QVector<QString> total_p_data = m_physical_model.generate_total_p_data(timestamp, timestamp, base_value, m_stationCapacity, m_longitude, m_latitude);
            return total_p_data.isEmpty() ? QString::number(base_value, 'f', 2) : total_p_data.first();
        }
        else if (table_type == "total_kjrl") {
            QVector<QString> total_kjrl_data = m_physical_model.generate_total_kjrl_data(timestamp, timestamp, base_value, m_stationCapacity, m_longitude, m_latitude);
            return total_kjrl_data.isEmpty() ? QString::number(base_value, 'f', 2) : total_kjrl_data.first();
        }
        else {
            // 对于其他逆变器数据类型，使用简单波动算法
            double variation = (QRandomGenerator::global()->generateDouble() - 0.5) * base_value * 0.1;
            double value = qMax(0.0, base_value + variation);
            return QString::number(value, 'f', 2);
        }
    } else {
        // Simple variation around base value (前值算法)
        double variation = (QRandomGenerator::global()->generateDouble() - 0.5) * base_value * 0.1;
        double value = qMax(0.0, base_value + variation);
        return QString::number(value, 'f', 2);
    }
}


// 新增：根据表类型获取值字段名
QString runfill_measure::get_value_field_for_table_type(const QString &table_type) const
{
    if (table_type == "total_e") {
        return "total_e";
    } else if (table_type == "total_p") {
        return "total_p";
    } else if (table_type == "total_kjrl") {
        return "total_kjrl";
    } else if (table_type == "measure_nbqzt") {
        return "NBQ3State"; // 逆变器状态表的值字段
    } else if (table_type == "measure_kjrl") {
        return "NBQ1capacity"; // 启动容量表的值字段
    }
    return "value"; // 默认字段
}

// 新增：根据表类型获取时间字段名
QString runfill_measure::get_time_field_for_table_type(const QString &table_type) const
{
    // 所有测量数据表都使用 curtime 字段
    if (table_type == "measure_nbqzt" || table_type == "measure_power" ||
        table_type == "measure_kjrl" || table_type == "total_e" ||
        table_type == "total_p" || table_type == "total_kjrl") {
        return "curtime";
    }
    return "curtime"; // 默认字段
}


bool runfill_measure::store_measured_data_to_table(const QString &table_type, const QDateTime &start_time,
                                                 const QDateTime &end_time, const QVector<QString> &data_points,
                                                 const QString &table_name)
{
    if (!m_dbManager || !m_databaseConnected) {
        m_lastError = "Database not connected";
        return false;
    }

    try {
        // 使用取整后的时间范围
        QDateTime rounded_start = calculateStartTime(start_time);
        QDateTime rounded_end = calculateEndTime(end_time);

        // 使用动态字段名
        QString time_field = get_time_field_for_table_type(table_type);
        QString delete_sql = QString("DELETE FROM `%1` WHERE %2 >= '%3' AND %2 <= '%4'")
                            .arg(table_name)
                            .arg(time_field)
                            .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss"));

        if (!m_dbManager->executeQuery(delete_sql)) {
            m_lastError = QString("Failed to clear existing data: %1").arg(m_dbManager->m_query.lastError().text());
            return false;
        }

        // Insert new data with rounded timestamps
        QDateTime current_time = rounded_start;
        int inserted_count = 0;

        for (int i = 0; i < data_points.size(); i++) {
            QString insert_sql;

            if (table_type == "measure_nbqzt")
            {
                insert_sql = QString("INSERT INTO `%1` (curtime, station_id, NBQ1State, NBQ3State) "
                                    "VALUES ('%2', '%3', '%4', '%5')")
                            .arg(table_name)
                            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(m_stationId)
                            .arg("1") // Default inverter status
                            .arg(data_points[i]);
            }
            else if (table_type == "measure_power" || table_type == "total_e" ||
                      table_type == "total_p" || table_type == "total_kjrl")
            {
                // 根据表类型写入不同的字段
                QString value_field = get_value_field_for_table_type(table_type);
                insert_sql = QString("INSERT INTO `%1` (curtime, station_id, %2) "
                                    "VALUES ('%3', '%4', '%5')")
                            .arg(table_name)
                            .arg(value_field)
                            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(m_stationId)
                            .arg(data_points[i]);
            }
            else if (table_type == "measure_kjrl")
            {
                insert_sql = QString("INSERT INTO `%1` (curtime, station_id, NBQ1capacity) "
                                    "VALUES ('%2', '%3', '%4')")
                            .arg(table_name)
                            .arg(current_time.toString("yyyy-MM-dd hh:mm:ss"))
                            .arg(m_stationId)
                            .arg(data_points[i]);
            } else
            {
                // 对于未知表类型，返回失败
                m_lastError = QString("Unknown table type: %1").arg(table_type);
                return false;
            }

            if (!m_dbManager->executeQuery(insert_sql)) {
                m_lastError = QString("Failed to insert data: %1").arg(m_dbManager->m_query.lastError().text());
                return false;
            }

            inserted_count++;
            current_time = current_time.addSecs(15 * 60); // 精确的15分钟间隔
        }

        log_operation("store_measured_data_to_table",
                     QString("Inserted %1 records to table %2 with 15-minute intervals from %3 to %4")
                     .arg(inserted_count).arg(table_name)
                     .arg(rounded_start.toString("yyyy-MM-dd hh:mm:ss"))
                     .arg(rounded_end.toString("yyyy-MM-dd hh:mm:ss")));
        return true;

    } catch (const std::exception &e) {
        m_lastError = QString("Storage failed: %1").arg(e.what());
        return false;
    }
}
// 新增：时间取整工具方法
QDateTime runfill_measure::roundTo15Minutes(const QDateTime &datetime) const
{
    int minute = datetime.time().minute();
    int roundedMinute = (minute / 15) * 15; // 取整到15分钟的倍数

    QTime roundedTime(datetime.time().hour(), roundedMinute, 0);
    return QDateTime(datetime.date(), roundedTime);
}

QDateTime runfill_measure::calculateStartTime(const QDateTime &start_time) const
{
    return roundTo15Minutes(start_time);
}

QDateTime runfill_measure::calculateEndTime(const QDateTime &end_time) const
{
    return roundTo15Minutes(end_time);
}

