#ifndef CONFIG_FTP_HTTP_DLG_H
#define CONFIG_FTP_HTTP_DLG_H

#include <QDialog>
#include <QJsonObject>
#include <QDomDocument>
#include <QTimer>
#include <memory>
#include "ftpDownloader.h"

// Forward declarations
class Logger;
namespace Ui {
class config_ftp_http_dlg;
}

// FTP configuration structure
struct FTPConfig {
    QString server;
    QString port;
    QString user;
    QString password;
    QString filePrefix;
    QString fileSuffix;
    QString downloadDir;
    QString scanHour;
    QString scanMinute;
    
    // Constructor with default values
    FTPConfig() : server("192.168.9.58"), port("21"), user("int"), password("int"),
                 filePrefix("INTDYTH-sun-"), fileSuffix(".txt"),
                 downloadDir("/work/int/QScadaL1.10.2.1/download/"),
                 scanHour("8"), scanMinute("0") {}
};

// HTTP configuration structure
struct HTTPConfig {
    // Database connection
    QString dbHost;
    QString dbPort;
    QString dbUser;
    QString dbPassword;
    QString dbName;
    QString dbConnName;
    QString freq;
    QString storeq;
    
    // URLs
    QString urlNbqzts;
    QString urlWeathers;
    QString urlPowers;
    QString urlKjrls;
    
    // Station and table mappings
    QString stationIds;
    QString measureNbqzts;
    QString measureWeathers;
    QString measurePowers;
    QString measureKjrls;
    
    // Constructor with default values
    HTTPConfig() : dbHost("192.168.9.73"), dbPort("3306"), dbUser("root"), 
                  dbPassword("INT@4001093999"), dbName("pvfforecast"),
                  dbConnName("http2sqltable"), freq("60"), storeq("30"),
                  urlNbqzts("http://api1.com/nbqzt,http://api2.com/nbqzt"),
                  urlWeathers("http://api1.com/weather,http://api2.com/weather"),
                  urlPowers("http://api1.com/power,http://api2.com/power"),
                  urlKjrls("http://api1.com/kjrl,http://api2.com/kjrl"),
                  stationIds("INT"),
                  measureNbqzts("measure_nbqzt,front_measure_nbqzt"),
                  measureWeathers("measure_weather,front_measure_weather"),
                  measurePowers("measure_power_15,front_measure_power_15"),
                  measureKjrls("measure_kjrl,front_measure_kjrl") {}
};

class config_ftp_http_dlg : public QDialog
{
    Q_OBJECT

public:
    explicit config_ftp_http_dlg(QWidget *parent = nullptr);
    ~config_ftp_http_dlg();

    // Public methods for configuration access
    FTPConfig getFTPConfig() const { return m_ftpConfig; }
    HTTPConfig getHTTPConfig() const { return m_httpConfig; }
    void setFTPConfig(const FTPConfig& config);
    void setHTTPConfig(const HTTPConfig& config);

private slots:
    // Configuration management
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_reset_defaults_clicked();
    
    // FTP configuration slots
    void on_ftp_server_changed();
    void on_ftp_port_changed();
    void on_ftp_user_changed();
    void on_ftp_password_changed();
    void on_ftp_filePrefix_changed();
    void on_ftp_fileSuffix_changed();
    void on_ftp_downloadDir_changed();
    void on_ftp_scanHour_changed();
    void on_ftp_scanMinute_changed();
    
    // HTTP configuration slots
    void on_http_dbHost_changed();
    void on_http_dbPort_changed();
    void on_http_dbUser_changed();
    void on_http_dbPassword_changed();
    void on_http_dbName_changed();
    void on_http_dbConnName_changed();
    void on_http_freq_changed();
    void on_http_storeq_changed();
    void on_http_urlNbqzts_changed();
    void on_http_urlWeathers_changed();
    void on_http_urlPowers_changed();
    void on_http_urlKjrls_changed();
    void on_http_stationIds_changed();
    void on_http_measureNbqzts_changed();
    void on_http_measureWeathers_changed();
    void on_http_measurePowers_changed();
    void on_http_measureKjrls_changed();

    // 测试功能槽函数
    void on_ftp_test_clicked();
    void on_http_nbqzts_test_clicked();
    void on_http_weathers_test_clicked();
    void on_http_powers_test_clicked();
    void on_http_kjrls_test_clicked();

private:
    // UI setup
    void setup_ui();
    void setup_connections();
    void setup_ftp_connections();
    void setup_http_connections();
    
    // Configuration management
    void load_config();
    void save_config();
    void auto_save_config();
    void update_member_variables();
    void update_ui_from_config();
    void reset_to_defaults();
    
    // XML configuration parsing
    bool load_ftp_config_from_xml(const QString& configPath);
    bool load_http_config_from_xml(const QString& configPath);
    bool save_ftp_config_to_xml(const QString& configPath);
    bool save_http_config_to_xml(const QString& configPath);
    
    // Configuration validation
    bool validate_ftp_config();
    bool validate_http_config();

    
    // Utility methods
    void append_log(const QString &message);
    void log_test_step(const QString& test_name, int total_steps, int current_step, 
                      const QString& step_name, const QString& class_name,
                      const QString& function_name, const QString& variable_name = "",
                      const QString& variable_value = "");
    QString get_config_file_path(const QString& configType);

private:
    Ui::config_ftp_http_dlg *m_ui;
    std::shared_ptr<Logger> m_logger;
    
    // Configuration members
    FTPConfig m_ftpConfig;
    HTTPConfig m_httpConfig;

    ftpDownloader m_ftpDownloader;
    
    // Configuration file paths
    QString m_ftpConfigPath;
    QString m_httpConfigPath;
    QString m_jsonConfigPath;
    
    // Auto-save timer
    QTimer* m_autoSaveTimer;
};

#endif // CONFIG_FTP_HTTP_DLG_H
