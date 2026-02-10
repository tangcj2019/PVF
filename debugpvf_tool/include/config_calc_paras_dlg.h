#ifndef CONFIG_CALC_PARAS_DLG_H
#define CONFIG_CALC_PARAS_DLG_H

#include <QDialog>
#include <QMap>
#include "database_config_interface.h"
#include "db_manager.h"
#include "logger.h"

// Forward declaration
class db_mysql_mng;

namespace Ui {
class config_calc_paras_dlg;
}

class config_calc_paras_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT

public:
    explicit config_calc_paras_dlg(QWidget *parent = nullptr);
    ~config_calc_paras_dlg();

    // DatabaseConfigInterface implementation
    void updateDatabaseConfig(const db_config &newConfig) override;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) override;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) override;

    // Set database manager (dependency injection)
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager);

private slots:
    void on_ill_apply_btn_clicked();
    void on_ill_default_btn_clicked();
    void on_power_apply_btn_clicked();
    void on_power_default_btn_clicked();
    void on_factor_apply_btn_clicked();
    void on_factor_default_btn_clicked();
    void on_save_all_btn_clicked();
    void on_reset_all_btn_clicked();
    void on_close_btn_clicked();

    // Database test button
    void on_test_database_btn_clicked();

private:
    Ui::config_calc_paras_dlg *ui;
    std::shared_ptr<db_mysql_mng> m_dbManager;
    std::shared_ptr<Logger> m_logger;
    db_config m_currentDbConfig;
    bool m_databaseConnected;
    QString  m_station_id;

    // Illumination parameters - 与数据库表cal_paras字段对应，加m_前缀，特殊字符转换为英文字符
    QString m_cal_ill_m_phi;                   // 对应数据库字段: cal_ill_m_φ -> phi
    QString m_cal_ill_m_pvmodule_beta;         // 对应数据库字段: cal_ill_m_pvmoduleβ -> beta
    QString m_cal_ill_m_pvmodule_gamma;        // 对应数据库字段: cal_ill_m_pvmoduleγ -> gamma
    QString m_cal_ill_m_h;                     // 对应数据库字段: cal_ill_m_h
    QString m_cal_ill_m_gamma;                 // 对应数据库字段: cal_ill_m_γ -> gamma
    QString m_cal_ill_m_theta_z;               // 对应数据库字段: cal_ill_m_θz -> theta_z
    QString m_cal_ill_m_theta;                 // 对应数据库字段: cal_ill_m_Θ -> theta
    QString m_cal_ill_m_delta;                 // 对应数据库字段: cal_ill_m_δ -> delta
    QString m_cal_ill_m_omega;                 // 对应数据库字段: cal_ill_m_ω -> omega
    QString m_cal_ill_m_dayyear;               // 对应数据库字段: cal_ill_m_dayyear
    QString m_cal_ill_m_ai;                    // 对应数据库字段: cal_ill_m_ai
    QString m_cal_ill_m_bif;                   // 对应数据库字段: cal_ill_m_bif
    QString m_cal_ill_m_Hi;                    // 对应数据库字段: cal_ill_m_Hi
    QString m_cal_ill_m_a;                     // 对应数据库字段: cal_ill_m_a
    QString m_cal_ill_m_b;                     // 对应数据库字段: cal_ill_m_b
    QString m_cal_ill_m_c;                     // 对应数据库字段: cal_ill_m_c
    QString m_cal_ill_m_fn_1;                  // 对应数据库字段: cal_ill_m_fn_1
    QString m_cal_ill_m_fn_2;                  // 对应数据库字段: cal_ill_m_fn_2
    QString m_cal_ill_m_fn_3;                  // 对应数据库字段: cal_ill_m_fn_3
    QString m_cal_ill_type;                    // 对应数据库字段: cal_ill_type

    // Power parameters - 与数据库表cal_paras字段对应，加m_前缀
    QString m_cal_power_DEFAULT_INI_m_count;   // 对应数据库字段: cal_power_DEFAULT_INI_m_count
    QString m_cal_power_DEFAULT_AGING_LOSS;    // 对应数据库字段: cal_power_DEFAULT_AGING_LOSS
    QString m_cal_power_DEFAULT_MISMATCH_LOSS; // 对应数据库字段: cal_power_DEFAULT_MISMATCH_LOSS
    QString m_cal_power_DEFAULT_DUST_LOSS;     // 对应数据库字段: cal_power_DEFAULT_DUST_LOSS
    QString m_cal_power_DEFAULT_LINE_LOSS;     // 对应数据库字段: cal_power_DEFAULT_LINE_LOSS
    QString m_cal_power_DEFAULT_STATION_LOSS;  // 对应数据库字段: cal_power_DEFAULT_STATION_LOSS
    QString m_cal_power_DEFAULT_INI_f_n1;      // 对应数据库字段: cal_power_DEFAULT_INI_f_n1
    QString m_cal_power_DEFAULT_INI_f_n2;      // 对应数据库字段: cal_power_DEFAULT_INI_f_n2
    QString m_cal_power_DEFAULT_INI_f_n3;      // 对应数据库字段: cal_power_DEFAULT_INI_f_n3
    QString m_cal_power_DEFAULT_INI_f_A;       // 对应数据库字段: cal_power_DEFAULT_INI_f_A
    QString m_cal_power_DEFAULT_INI_f_Ta;      // 对应数据库字段: cal_power_DEFAULT_INI_f_Ta
    QString m_cal_power_DEFAULT_INI_f_Tw;      // 对应数据库字段: cal_power_DEFAULT_INI_f_Tw

    // Factor parameters - 与数据库表fit2_power字段对应，加m_前缀
    QString m_airpressure_coef;                // 对应数据库字段: airpressure_coef
    QString m_humidity_coef;                   // 对应数据库字段: humidity_coef
    QString m_radiation_coef;                  // 对应数据库字段: radiation_coef
    QString m_radiation_fz_coef;               // 对应数据库字段: radiation_fz_coef
    QString m_scatter_coef;                    // 对应数据库字段: scatter_coef
    QString m_temperature_coef;                // 对应数据库字段: temperature_coef
    QString m_winddirection_coef;              // 对应数据库字段: winddirection_coef
    QString m_windspeed_coef;                  // 对应数据库字段: windspeed_coef


    // 新增：地理经度相关参数
        QString m_geographic_longitude;           // 对应数据库字段: geographic_longitude
        QString m_coefficient_a;                  // 对应数据库字段: coefficient_a
        QString m_irradiance_utilization;         // 对应数据库字段: irradiance_utilization

        // 新增：功率相关参数
        QString m_rated_power;                    // 对应数据库字段: rated_power
        QString m_component_count;                // 对应数据库字段: component_count
        QString m_inverter_efficiency;            // 对应数据库字段: inverter_efficiency

        // 新增：影响因子参数
        QString m_rainfall_coef;                  // 对应数据库字段: rainfall_coef
        QString m_cloud_coef;                     // 对应数据库字段: cloud_coef
        QString m_power_coef;                     // 对应数据库字段: power_coef
        QString m_meteorological_coef;            // 对应数据库字段: meteorological_coef

    QMap<QString, QString> m_defaultValues;

    void initUI();
    void initConnections();
    void initDefaultValues();
    void loadCurrentValues();
    void saveCurrentValues();

    // JSON configuration file operations
    bool saveConfigToJson();
    bool loadConfigFromJson();
    QString getConfigFilePath() const;

    // Database operation methods - 第二批次新增
    bool initializeDatabaseConnection();
    void cleanupDatabaseConnection();
    bool saveParametersToDatabase();
    bool loadParametersFromDatabase();
    bool testDatabaseConnection();
    bool checkDatabaseConnection(db_mysql_mng::ConnectionType type = db_mysql_mng::TemporaryConnection);
    bool createTablesIfNotExist();

    // 第三批次新增：具体的数据库保存方法
       bool saveIlluminationParamsToDatabase(const QDateTime &curtime);
       bool savePowerParamsToDatabase(const QDateTime &curtime);
       bool saveFactorParamsToDatabase(const QDateTime &curtime);
       bool loadIlluminationParamsFromDatabase();
       bool loadPowerParamsFromDatabase();
       bool loadFactorParamsFromDatabase();

   // 第四批次新增：数据库加载方法
      bool loadLatestParametersFromDatabase();
      bool loadLatestIlluminationParams();
      bool loadLatestPowerParams();
      bool loadLatestFactorParams();


    void applyIlluminationParams();
    void applyPowerParams();
    void applyFactorParams();
    void setIlluminationDefaults();
    void setPowerDefaults();
    void setFactorDefaults();
    void updateDatabaseStatusUI();

    // Utility methods
    QDateTime getRoundedDateTime() const;
    void append_log(const QString &message);

    // Logger methods
    void log_test_step(const QString& test_name, int total_steps, int current_step,
                      const QString& step_name, const QString& class_name,
                      const QString& function_name, const QString& variable_name,
                      const QString& variable_value);
};

#endif // CONFIG_CALC_PARAS_DLG_H
