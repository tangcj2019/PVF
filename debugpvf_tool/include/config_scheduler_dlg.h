#ifndef CONFIG_SCHEDULER_DLG_H
#define CONFIG_SCHEDULER_DLG_H

#include <QDialog>
#include <QMap>
#include <QString>
#include <QDomDocument>
#include <QJsonObject>
#include <memory>

namespace Ui {
class config_scheduler_dlg;
}

// Configuration data structures
struct ProcessScheduleConfig {
    bool meteor_download_enabled;
    QString meteor_download_time;
    int meteor_download_timeout;

    bool power_forecast_enabled;
    QString power_forecast_time;
    int power_forecast_timeout;

    bool ultrashort_enabled;
    int ultrashort_interval;
    int ultrashort_timeout;
    int ultrashort_time_offset;

    bool daily_eval_enabled;
    QString daily_eval_time;
    int daily_eval_timeout;

    bool monthly_eval_enabled;
    int monthly_eval_day;
    QString monthly_eval_time;
    int monthly_eval_timeout;

    bool yearly_eval_enabled;
    QString yearly_eval_date;
    QString yearly_eval_time;
    int yearly_eval_timeout;

    bool meteor_eval_enabled;
    int meteor_eval_interval;
    int meteor_eval_timeout;
    int meteor_eval_time_offset;
};

struct FileGenerationConfig {
    bool yesterday_capacity_enabled;
    int yesterday_capacity_hour;
    QString yesterday_capacity_minutes;

    bool weather_24h_enabled;
    int weather_24h_hour;
    QString weather_24h_minutes;

    bool weather_72h_enabled;
    int weather_72h_hour;
    QString weather_72h_minutes;

    bool realtime_enabled;
    QString realtime_minute_offsets;

    bool short_mid_830_enabled;
    int short_mid_830_hour;
    QString short_mid_830_minutes;

    bool short_mid_1230_enabled;
    int short_mid_1230_hour;
    QString short_mid_1230_minutes;

    bool ultrashort_enabled;
    QString ultrashort_minute_offsets;
    int ultrashort_time_offset;
};

struct PathConfig {
    QString data_upload_folder;
    QString power_station_name;
    QString province_name;
    QString folder_cdq;
    QString folder_mdq;
    QString folder_dq;
    QString folder_zr;
    QString folder_24nwp;
    QString folder_qx;
    QString folder_dj;
    QString folder_72nwp;
    int max_send_length;
};

struct DatabaseConfig {
    QString db_host;
    QString db_port;
    QString db_user;
    QString db_password;
    QString db_connname;
    QString db_name;
    int main_freq;
    QString station_id;
};

class config_scheduler_dlg : public QDialog
{
    Q_OBJECT

public:
    explicit config_scheduler_dlg(QWidget *parent = nullptr);
    ~config_scheduler_dlg();

    // Public interface for parent window
    bool isConfigModified() const { return m_config_modified; }
    QString getConfigFilePath() const { return m_config_file_path; }
    QString getUIConfigPath() const { return m_ui_config_path; }

public slots:
    void onLoadConfig();
    void onSaveConfig();
    void onResetToDefaults();
    void onValidateConfig();


private slots:
    void onSaveUIConfig();
    void onLoadUIConfig();
    void onEnableAllProcesses();
    void onDisableAllProcesses();
    void onConfigChanged();
    void onBrowseUploadFolder();

private:
    void setupUI();
    void setupConnections();
    void connectAllValueChangedSignals();
    void cleanup();

    // UI initialization helpers
    void initProcessScheduleTab();
    void initFileGenerationTab();
    void initPathConfigTab();
    void initDatabaseTab();

    // Configuration management
    bool loadConfigFromXML();
    bool saveConfigToXML();
    bool loadUIConfigFromJSON();
    bool saveUIConfigToJSON();

    // Data mapping
    void mapXMLToUI(const QString& key, const QString& value);
    void mapUIToData();
    void loadControlValuesFromJSON(const QJsonObject& controls);
    void saveControlValuesToJSON(QJsonObject& controls);

    // XML saving helpers
    void saveProcessScheduleConfig(QDomDocument& doc, QDomElement& parent);
    void saveFileGenerationConfig(QDomDocument& doc, QDomElement& parent);
    void savePathConfig(QDomDocument& doc, QDomElement& parent);
    void saveDatabaseConfig(QDomDocument& doc, QDomElement& parent);
    void saveOtherConfigs(QDomDocument& doc, QDomElement& parent);
    void addConfigItem(QDomDocument& doc, QDomElement& parent, const QString& key, const QString& value);

    // Default values and reset
    void resetAllToDefaults();

    // Validation
    QStringList validateBasicConfig();
    bool validateAdvancedConfig();
    bool validateMinutesList(const QString& minutesStr);

    // Utilities
    void updateStatusIndicator();
    void logOperation(const QString& operation, const QString& details = "");
    void generateConfigReport();

    // Template and export helpers
    QJsonObject getProcessScheduleStructure();
    QJsonObject getFileGenerationStructure();
    QJsonObject getPathConfigStructure();
    QJsonObject getDatabaseConfigStructure();
    QString getCurrentConfigSummary();
    QString getFileConfigSummary(const QString& filePath);

protected:
    void closeEvent(QCloseEvent* event) override;

private:
    Ui::config_scheduler_dlg *ui;

    // Configuration data
    ProcessScheduleConfig m_process_config;
    FileGenerationConfig m_file_config;
    PathConfig m_path_config;
    DatabaseConfig m_db_config;
    QMap<QString, QString> m_other_configs;

    // State management
    bool m_config_modified;
    QString m_config_file_path;
    QString m_ui_config_path;

    // External dependencies
    std::shared_ptr<class Logger> m_logger;
};

#endif // CONFIG_SCHEDULER_DLG_H
