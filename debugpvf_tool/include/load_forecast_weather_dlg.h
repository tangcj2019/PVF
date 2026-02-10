#ifndef LOAD_FORECAST_WEATHER_DLG_H
#define LOAD_FORECAST_WEATHER_DLG_H

#include <QDialog>
#include <QDateTime>
#include <QStringList>
#include <memory>
#include "database_config_interface.h"
#include "logger.h"
#include "db_mysql_mng.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>



namespace Ui {
class load_forecast_weather_dlg;
}

class load_forecast_weather_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT

public:
    explicit load_forecast_weather_dlg(QWidget *parent = nullptr);
    ~load_forecast_weather_dlg();

    // DatabaseConfigInterface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) override;
    void updateDatabaseConfig(const db_config &newConfig) override;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) override;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) override;



   QNetworkReply* m_reply;
    QFile* m_file;
   bool m_ftpInitialized;

   // FTP download methods
   bool performFtpBatchDownloadWithDB();
   bool initializeFtpClient();
   void cleanupFtpClient();
   bool downloadFtpFile(const QString& remoteFileName, const QString& localFilePath);
   QStringList generateRemoteFilePathsForDateRange(const QDate &startDate, const QDate &endDate);

   // Modify existing method to support real FTP download
   bool performRealFtpDownload();

public slots:
    void replyFinished(QNetworkReply*);
    void loadProgress(qint64 bytesSent, qint64 bytesTotal);
    void readContent();
    void replyError(QNetworkReply::NetworkError error);

private slots:
    // Configuration buttons
    void on_save_config_clicked();
    void on_load_config_clicked();

    // Operation buttons
    void on_ftp_batch_download_clicked();
    void on_write_to_db_clicked();
    void on_auto_run_clicked();
    void on_stop_auto_run_clicked();

    // FTP path selection
    void on_select_ftp_path_clicked();

    // Auto run timeout
    void on_auto_run_timeout();









private:
    Ui::load_forecast_weather_dlg *m_ui;
    std::shared_ptr<db_mysql_mng> m_dbManager;
    QTimer* m_autoRunTimer;
    std::shared_ptr<Logger> m_logger;

    // Module configuration
    QString m_moduleName;
    bool m_autoRunning;

    // Database configuration
    db_config m_currentDbConfig;

    // FTP configuration member variables
    QString m_ftpServer;
    QString m_ftpPort;
    QString m_ftpUser;
    QString m_ftpPassword;
    QString m_ftpPath;
    QString m_filePrefix;
    QString m_fileMiddle;
    QString m_fileSuffix;
    QDateTime m_ftpStartTime;
    QDateTime m_ftpEndTime;

    // Database configuration member variables
    QDateTime m_dbStartTime;
    QDateTime m_dbEndTime;
    QString m_dbTable;

    // Auto run configuration
    QString m_runMode;
    QDateTime m_autoTime1;
    QDateTime m_autoTime2;

    // Data storage for parsed weather data
    QStringList m_radiations;
    QStringList m_scatters;
    QStringList m_radiationFZs;
    QStringList m_windSpeeds;
    QStringList m_windDirections;
    QStringList m_temperatures;
    QStringList m_humiditys;
    QStringList m_airPresss;

    // Initialization methods - 统一配置方式
    void setup_ui();
    void setup_connections();
    void setup_database_connections();
    void load_config();
    void save_config();
    void append_log(const QString &message);
    void update_member_variables();

    // Database connection methods
    bool check_database_connection(db_mysql_mng::ConnectionType type);
    bool initializeDatabaseConnection();
    void cleanupDatabaseConnection();
    QString getConnectionName() const;

    // FTP download methods
    bool downloadFtpFiles();
    QStringList generateFilePathsForDateRange(const QDate &startDate, const QDate &endDate);
    bool readFile(const QString &filePath);
    void parseDataLines(const QList<QString> &dataLines);

    // Database operation methods
    QString generateFilePathForDate(const QDate &date);
    QString m_stationId;
    bool performDatabaseWriteOperation();
    bool preFile2DB(const QString &tableName, const QString &forecastTime, const QString &stationId);
    void storeFiles2DB(const QDateTime &currentDate, const QString &tableName, const QString &stationId);
    bool processVars(const QDateTime &currentDate);

    // Auto run methods
    void start_auto_run();
    void stop_auto_run();
    void execute_auto_run_tasks();

    // Utility methods
    void auto_save_config();
    void set_operations_enabled(bool enabled);

    // Test logging methods - 统一测试框架
    void log_test_step(const QString& test_name, int total_steps, int current_step,
                      const QString& step_name, const QString& class_name,
                      const QString& function_name, const QString& variable_name,
                      const QString& variable_value);

    // Test functions - 统一测试功能
   /* void test_database_config_load();
    void test_ui_config_load();
    void test_button_functionality(const QString& button_name);*/

    // Database configuration management - 统一配置管理
    db_config getCurrentDatabaseConfig() const;
    void validateDatabaseConfig(const db_config& config);
    void applyDatabaseConfig(const db_config& config);
    void loadInitialDatabaseConfig();
    void connectToGlobalConfigSignals();
};

#endif // LOAD_FORECAST_WEATHER_DLG_H
