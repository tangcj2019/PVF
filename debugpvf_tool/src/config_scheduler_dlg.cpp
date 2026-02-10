#include "config_scheduler_dlg.h"
#include "ui_config_scheduler_dlg.h"
#include "logger.h"

#include <QDebug>
#include <QMessageBox>
#include <QFile>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDomDocument>
#include <QTime>
#include <QDir>

config_scheduler_dlg::config_scheduler_dlg(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::config_scheduler_dlg),
    m_config_modified(false),
    m_config_file_path("D:/QtPrj/debugpvf_tool/config_CSU/CSU_fmeteorandpower.config"),
    m_ui_config_path("D:/QtPrj/debugpvf_tool/config/config_scheduler_dlg.json")
{
    try {
        // Initialize logger
        m_logger = Logger::getInstance();

        // Setup UI
        ui->setupUi(this);
        setupUI();
        setupConnections();

        // Load configurations
        if (!loadConfigFromXML()) {
            QMessageBox::warning(this, "Configuration Error",
                               "Failed to load XML configuration file. Using default values.");
        }

        if (!loadUIConfigFromJSON()) {
            logOperation("UI Config Load", "No previous UI configuration found, using defaults");
        }

        updateStatusIndicator();
        logOperation("Dialog Initialized", "Configuration dialog created successfully");

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Initialization Error",
                            QString("Failed to initialize configuration dialog: %1").arg(e.what()));
        qCritical() << "Configuration dialog initialization failed:" << e.what();
    }
}

config_scheduler_dlg::~config_scheduler_dlg()
{
    try {
        delete ui;
        logOperation("Dialog Destroyed", "Configuration dialog destroyed");
    } catch (const std::exception& e) {
        qCritical() << "Error destroying configuration dialog:" << e.what();
    }
}

void config_scheduler_dlg::setupUI()
{
    try {
        // Set window properties
        setWindowTitle("流程调度配置");
        setMinimumSize(1200, 900);

        // Initialize time edits with default values
        ui->meteor_download_time->setTime(QTime(7, 30));
        ui->power_forecast_time->setTime(QTime(8, 30));
        ui->daily_eval_time->setTime(QTime(0, 10));
        ui->monthly_eval_time->setTime(QTime(0, 10));
        ui->yearly_eval_time->setTime(QTime(0, 10));

        logOperation("UI Setup", "User interface setup completed");

    } catch (const std::exception& e) {
        qCritical() << "UI setup failed:" << e.what();
        throw;
    }
}

void config_scheduler_dlg::setupConnections()
{
    try {
        // Configuration management
        connect(ui->save_config_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onSaveConfig);
        connect(ui->load_config_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onLoadConfig);
        connect(ui->reset_defaults_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onResetToDefaults);

        // UI configuration
        connect(ui->save_ui_config_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onSaveUIConfig);
        connect(ui->load_ui_config_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onLoadUIConfig);

        // Bulk operations
        connect(ui->enable_all_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onEnableAllProcesses);
        connect(ui->disable_all_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onDisableAllProcesses);
        connect(ui->validate_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onValidateConfig);

        // Path browsing
        connect(ui->browse_upload_btn, &QPushButton::clicked, this, &config_scheduler_dlg::onBrowseUploadFolder);

        // Configuration change tracking
        connectAllValueChangedSignals();

        logOperation("Connections Setup", "Signal-slot connections established");

    } catch (const std::exception& e) {
        qCritical() << "Connections setup failed:" << e.what();
        throw;
    }
}

void config_scheduler_dlg::connectAllValueChangedSignals()
{
    // Connect all value changed signals to track modifications
    QList<QCheckBox*> checkBoxes = findChildren<QCheckBox*>();
    for (QCheckBox* checkBox : checkBoxes) {
        connect(checkBox, &QCheckBox::stateChanged, this, &config_scheduler_dlg::onConfigChanged);
    }

    QList<QLineEdit*> lineEdits = findChildren<QLineEdit*>();
    for (QLineEdit* lineEdit : lineEdits) {
        connect(lineEdit, &QLineEdit::textChanged, this, &config_scheduler_dlg::onConfigChanged);
    }

    QList<QSpinBox*> spinBoxes = findChildren<QSpinBox*>();
    for (QSpinBox* spinBox : spinBoxes) {
        connect(spinBox, QOverload<int>::of(&QSpinBox::valueChanged),
                this, &config_scheduler_dlg::onConfigChanged);
    }

    QList<QTimeEdit*> timeEdits = findChildren<QTimeEdit*>();
    for (QTimeEdit* timeEdit : timeEdits) {
        connect(timeEdit, &QTimeEdit::timeChanged, this, &config_scheduler_dlg::onConfigChanged);
    }
}

bool config_scheduler_dlg::loadConfigFromXML()
{
    try {
        QFile config_file(m_config_file_path);
        if (!config_file.open(QIODevice::ReadOnly)) {
            logOperation("XML Load Error", QString("Cannot open config file: %1").arg(m_config_file_path));
            return false;
        }

        QDomDocument doc;
        QString errorMsg;
        int errorLine, errorColumn;
        if (!doc.setContent(&config_file, &errorMsg, &errorLine, &errorColumn)) {
            logOperation("XML Parse Error",
                        QString("Invalid XML format at line %1, column %2: %3")
                        .arg(errorLine).arg(errorColumn).arg(errorMsg));
            config_file.close();
            return false;
        }
        config_file.close();

        QDomElement root = doc.documentElement();
        QDomElement explain = root.firstChildElement("Explain");
        if (explain.isNull()) {
            logOperation("XML Parse Error", "No Explain element found in config file");
            return false;
        }

        // Parse all configuration items
        QDomNodeList items = explain.elementsByTagName("item");
        for (int i = 0; i < items.count(); ++i) {
            QDomElement item = items.at(i).toElement();
            if (!item.isNull()) {
                QString key = item.attribute("key");
                QString value = item.attribute("value");
                m_other_configs[key] = value;

                // Map to UI controls
                mapXMLToUI(key, value);
            }
        }

        logOperation("XML Load", QString("XML configuration file loaded successfully, %1 items parsed").arg(items.count()));
        m_config_modified = false;
        updateStatusIndicator();
        return true;

    } catch (const std::exception& e) {
        logOperation("XML Load Exception", QString("Exception: %1").arg(e.what()));
        QMessageBox::critical(this, "XML Load Error",
                            QString("Failed to load XML configuration: %1").arg(e.what()));
        return false;
    }
}

void config_scheduler_dlg::mapXMLToUI(const QString& key, const QString& value)
{
    try {
        // Process schedule configuration
        if (key == "m_meteor_download_enabled") {
            ui->meteor_download_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_meteor_download_time") {
            QTime time = QTime::fromString(value, "HH:mm");
            if (time.isValid()) ui->meteor_download_time->setTime(time);
        } else if (key == "m_meteor_download_timeout") {
            ui->meteor_download_timeout->setValue(value.toInt());
        } else if (key == "m_power_forecast_enabled") {
            ui->power_forecast_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_power_forecast_time") {
            QTime time = QTime::fromString(value, "HH:mm");
            if (time.isValid()) ui->power_forecast_time->setTime(time);
        } else if (key == "m_power_forecast_timeout") {
            ui->power_forecast_timeout->setValue(value.toInt());
        } else if (key == "m_ultrashort_enabled") {
            ui->ultrashort_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_ultrashort_interval") {
            ui->ultrashort_interval->setValue(value.toInt());
        } else if (key == "m_ultrashort_timeout") {
            ui->ultrashort_timeout->setValue(value.toInt());
        } else if (key == "m_ultrashort_time_offset") {
            ui->ultrashort_time_offset->setValue(value.toInt());
        }


        else if (key == "m_daily_eval_enabled") {
                    ui->daily_eval_enabled->setChecked(value.toLower() == "true");
                } else if (key == "m_daily_eval_time") {
                    QTime time = QTime::fromString(value, "HH:mm");
                    if (time.isValid()) ui->daily_eval_time->setTime(time);
                } else if (key == "m_daily_eval_timeout") {
                    ui->daily_eval_timeout_spinbox->setValue(value.toInt());
                } else if (key == "m_monthly_eval_enabled") {
                    ui->monthly_eval_enabled->setChecked(value.toLower() == "true");
                } else if (key == "m_monthly_eval_day") {
                    ui->monthly_eval_day->setValue(value.toInt());
                } else if (key == "m_monthly_eval_time") {
                    QTime time = QTime::fromString(value, "HH:mm");
                    if (time.isValid()) ui->monthly_eval_time->setTime(time);
                } else if (key == "m_monthly_eval_timeout") {
                    ui->monthly_eval_timeout->setValue(value.toInt());
                } else if (key == "m_yearly_eval_enabled") {
                    ui->yearly_eval_enabled->setChecked(value.toLower() == "true");
                } else if (key == "m_yearly_eval_date") {
                    ui->yearly_eval_date->setText(value);
                } else if (key == "m_yearly_eval_time") {
                    QTime time = QTime::fromString(value, "HH:mm");
                    if (time.isValid()) ui->yearly_eval_time->setTime(time);
                } else if (key == "m_yearly_eval_timeout") {
                    ui->yearly_eval_timeout->setValue(value.toInt());
                } else if (key == "m_meteor_eval_enabled") {
                    ui->meteor_eval_enabled->setChecked(value.toLower() == "true");
                } else if (key == "m_meteor_eval_interval") {
                    ui->meteor_eval_interval->setValue(value.toInt());
                } else if (key == "m_meteor_eval_timeout") {
                    ui->meteor_eval_timeout->setValue(value.toInt());
                }



        // File generation configuration
        else if (key == "m_file_yesterday_capacity_enabled") {
            ui->yesterday_capacity_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_file_yesterday_capacity_hour") {
            ui->yesterday_capacity_hour->setValue(value.toInt());
        } else if (key == "m_file_yesterday_capacity_minutes") {
            ui->yesterday_capacity_minutes->setText(value);
        } else if (key == "m_file_weather_24h_enabled") {
            ui->weather_24h_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_file_weather_24h_hour") {
            ui->weather_24h_hour->setValue(value.toInt());
        } else if (key == "m_file_weather_24h_minutes") {
            ui->weather_24h_minutes->setText(value);
        } else if (key == "m_file_weather_72h_enabled") {
            ui->weather_72h_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_file_weather_72h_hour") {
            ui->weather_72h_hour->setValue(value.toInt());
        } else if (key == "m_file_weather_72h_minutes") {
            ui->weather_72h_minutes->setText(value);
        } else if (key == "m_file_realtime_enabled") {
            ui->realtime_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_file_realtime_minute_offsets") {
            ui->realtime_minute_offsets->setText(value);
        } else if (key == "m_file_short_mid_830_enabled") {
            ui->short_mid_830_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_file_short_mid_830_hour") {
            ui->short_mid_830_hour->setValue(value.toInt());
        } else if (key == "m_file_short_mid_830_minutes") {
            ui->short_mid_830_minutes->setText(value);
        } else if (key == "m_file_short_mid_1230_enabled") {
            ui->short_mid_1230_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_file_short_mid_1230_hour") {
            ui->short_mid_1230_hour->setValue(value.toInt());
        } else if (key == "m_file_short_mid_1230_minutes") {
            ui->short_mid_1230_minutes->setText(value);
        } else if (key == "m_file_ultrashort_enabled") {
            ui->ultrashort_file_enabled->setChecked(value.toLower() == "true");
        } else if (key == "m_file_ultrashort_minute_offsets") {
            ui->ultrashort_minute_offsets->setText(value);
        } else if (key == "m_file_ultrashort_time_offset") {
            ui->ultrashort_file_time_offset->setValue(value.toInt());
        }
        // Path configuration
        else if (key == "m_data_upload_folder") {
            ui->data_upload_folder->setText(value);
        } else if (key == "m_power_station_name") {
            ui->power_station_name->setText(value);
        } else if (key == "m_province_name") {
            ui->province_name->setText(value);
        } else if (key == "m_max_send_length") {
            ui->max_send_length->setValue(value.toInt());
        } else if (key == "m_folder_cdq") {
            ui->folder_cdq->setText(value);
        } else if (key == "m_folder_mdq") {
            ui->folder_mdq->setText(value);
        } else if (key == "m_folder_dq") {
            ui->folder_dq->setText(value);
        } else if (key == "m_folder_zr") {
            ui->folder_zr->setText(value);
        } else if (key == "m_folder_24nwp") {
            ui->folder_24nwp->setText(value);
        } else if (key == "m_folder_qx") {
            ui->folder_qx->setText(value);
        } else if (key == "m_folder_dj") {
            ui->folder_dj->setText(value);
        } else if (key == "m_folder_72nwp") {
            ui->folder_72nwp->setText(value);
        }
        // Database configuration
        else if (key == "m_dbhost") {
            ui->db_host->setText(value);
        } else if (key == "m_dbport") {
            ui->db_port->setText(value);
        } else if (key == "m_dbuser") {
            ui->db_user->setText(value);
        } else if (key == "m_dbpassword") {
            ui->db_password->setText(value);
        } else if (key == "m_dbconnname") {
            ui->db_connname->setText(value);
        } else if (key == "m_dbname") {
            ui->db_name->setText(value);
        } else if (key == "m_freq") {
            ui->main_freq->setValue(value.toInt());
        } else if (key == "m_stationid") {
            ui->station_id->setText(value);
        } else if (key == "m_cal_paras") {
            ui->cal_paras->setText(value);
        } else if (key == "m_forecast_weathers") {
            ui->forecast_weathers->setText(value);
        } else if (key == "m_forecast_powers") {
            ui->forecast_powers->setText(value);
        } else if (key == "m_theory_powers") {
            ui->theory_powers->setText(value);
        }

    } catch (const std::exception& e) {
        logOperation("XML Mapping Error", QString("Failed to map key %1: %2").arg(key).arg(e.what()));
    }
}

bool config_scheduler_dlg::saveConfigToXML()
{
    try {
        // Update configuration data from UI
        mapUIToData();

        QDomDocument doc;
        QDomProcessingInstruction instr = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"");
        doc.appendChild(instr);

        QDomElement root = doc.createElement("configuration");
        doc.appendChild(root);

        QDomElement explain = doc.createElement("Explain");
        root.appendChild(explain);

        // Save all configuration items
        saveProcessScheduleConfig(doc, explain);
        saveFileGenerationConfig(doc, explain);
        savePathConfig(doc, explain);
        saveDatabaseConfig(doc, explain);
        saveOtherConfigs(doc, explain);

        // Create backup of original file
        if (QFile::exists(m_config_file_path)) {
            QString backup_path = m_config_file_path + ".backup";
            QFile::remove(backup_path);
            QFile::copy(m_config_file_path, backup_path);
        }

        // Save to file
        QFile config_file(m_config_file_path);
        if (!config_file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            logOperation("XML Save Error", QString("Cannot write config file: %1").arg(m_config_file_path));
            return false;
        }

        QTextStream out(&config_file);
        out.setCodec("UTF-8");
        doc.save(out, 2);
        config_file.close();

        m_config_modified = false;
        updateStatusIndicator();
        logOperation("XML Save", "XML configuration file saved successfully");
        return true;

    } catch (const std::exception& e) {
        logOperation("XML Save Exception", QString("Exception: %1").arg(e.what()));
        QMessageBox::critical(this, "XML Save Error",
                            QString("Failed to save XML configuration: %1").arg(e.what()));
        return false;
    }
}

void config_scheduler_dlg::saveProcessScheduleConfig(QDomDocument& doc, QDomElement& parent)
{
    addConfigItem(doc, parent, "m_meteor_download_enabled",
                 ui->meteor_download_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_meteor_download_time",
                 ui->meteor_download_time->time().toString("HH:mm"));
    addConfigItem(doc, parent, "m_meteor_download_timeout",
                 QString::number(ui->meteor_download_timeout->value()));

    addConfigItem(doc, parent, "m_power_forecast_enabled",
                 ui->power_forecast_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_power_forecast_time",
                 ui->power_forecast_time->time().toString("HH:mm"));
    addConfigItem(doc, parent, "m_power_forecast_timeout",
                 QString::number(ui->power_forecast_timeout->value()));

    addConfigItem(doc, parent, "m_ultrashort_enabled",
                 ui->ultrashort_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_ultrashort_interval",
                 QString::number(ui->ultrashort_interval->value()));
    addConfigItem(doc, parent, "m_ultrashort_timeout",
                 QString::number(ui->ultrashort_timeout->value()));
    addConfigItem(doc, parent, "m_ultrashort_time_offset",
                 QString::number(ui->ultrashort_time_offset->value()));


addConfigItem(doc, parent, "m_daily_eval_enabled",
                 ui->daily_eval_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_daily_eval_time",
                 ui->daily_eval_time->time().toString("HH:mm"));
    addConfigItem(doc, parent, "m_daily_eval_timeout",
                 QString::number(ui->daily_eval_timeout_spinbox->value()));

    addConfigItem(doc, parent, "m_monthly_eval_enabled",
                 ui->monthly_eval_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_monthly_eval_day",
                 QString::number(ui->monthly_eval_day->value()));
    addConfigItem(doc, parent, "m_monthly_eval_time",
                 ui->monthly_eval_time->time().toString("HH:mm"));
    addConfigItem(doc, parent, "m_monthly_eval_timeout",
                 QString::number(ui->monthly_eval_timeout->value()));

    addConfigItem(doc, parent, "m_yearly_eval_enabled",
                 ui->yearly_eval_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_yearly_eval_date", ui->yearly_eval_date->text());
    addConfigItem(doc, parent, "m_yearly_eval_time",
                 ui->yearly_eval_time->time().toString("HH:mm"));
    addConfigItem(doc, parent, "m_yearly_eval_timeout",
                 QString::number(ui->yearly_eval_timeout->value()));

    addConfigItem(doc, parent, "m_meteor_eval_enabled",
                 ui->meteor_eval_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_meteor_eval_interval",
                 QString::number(ui->meteor_eval_interval->value()));
    addConfigItem(doc, parent, "m_meteor_eval_timeout",
                 QString::number(ui->meteor_eval_timeout->value()));





}

void config_scheduler_dlg::saveFileGenerationConfig(QDomDocument& doc, QDomElement& parent)
{
    addConfigItem(doc, parent, "m_file_yesterday_capacity_enabled",
                 ui->yesterday_capacity_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_file_yesterday_capacity_hour",
                 QString::number(ui->yesterday_capacity_hour->value()));
    addConfigItem(doc, parent, "m_file_yesterday_capacity_minutes",
                 ui->yesterday_capacity_minutes->text());

    addConfigItem(doc, parent, "m_file_weather_24h_enabled",
                 ui->weather_24h_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_file_weather_24h_hour",
                 QString::number(ui->weather_24h_hour->value()));
    addConfigItem(doc, parent, "m_file_weather_24h_minutes",
                 ui->weather_24h_minutes->text());

    addConfigItem(doc, parent, "m_file_weather_72h_enabled",
                 ui->weather_72h_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_file_weather_72h_hour",
                 QString::number(ui->weather_72h_hour->value()));
    addConfigItem(doc, parent, "m_file_weather_72h_minutes",
                 ui->weather_72h_minutes->text());

    addConfigItem(doc, parent, "m_file_realtime_enabled",
                 ui->realtime_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_file_realtime_minute_offsets",
                 ui->realtime_minute_offsets->text());

    addConfigItem(doc, parent, "m_file_short_mid_830_enabled",
                 ui->short_mid_830_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_file_short_mid_830_hour",
                 QString::number(ui->short_mid_830_hour->value()));
    addConfigItem(doc, parent, "m_file_short_mid_830_minutes",
                 ui->short_mid_830_minutes->text());

    addConfigItem(doc, parent, "m_file_short_mid_1230_enabled",
                 ui->short_mid_1230_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_file_short_mid_1230_hour",
                 QString::number(ui->short_mid_1230_hour->value()));
    addConfigItem(doc, parent, "m_file_short_mid_1230_minutes",
                 ui->short_mid_1230_minutes->text());

    addConfigItem(doc, parent, "m_file_ultrashort_enabled",
                 ui->ultrashort_file_enabled->isChecked() ? "true" : "false");
    addConfigItem(doc, parent, "m_file_ultrashort_minute_offsets",
                 ui->ultrashort_minute_offsets->text());
    addConfigItem(doc, parent, "m_file_ultrashort_time_offset",
                 QString::number(ui->ultrashort_file_time_offset->value()));
}

void config_scheduler_dlg::savePathConfig(QDomDocument& doc, QDomElement& parent)
{
    addConfigItem(doc, parent, "m_data_upload_folder", ui->data_upload_folder->text());
    addConfigItem(doc, parent, "m_power_station_name", ui->power_station_name->text());
    addConfigItem(doc, parent, "m_province_name", ui->province_name->text());
    addConfigItem(doc, parent, "m_max_send_length", QString::number(ui->max_send_length->value()));

    addConfigItem(doc, parent, "m_folder_cdq", ui->folder_cdq->text());
    addConfigItem(doc, parent, "m_folder_mdq", ui->folder_mdq->text());
    addConfigItem(doc, parent, "m_folder_dq", ui->folder_dq->text());
    addConfigItem(doc, parent, "m_folder_zr", ui->folder_zr->text());
    addConfigItem(doc, parent, "m_folder_24nwp", ui->folder_24nwp->text());
    addConfigItem(doc, parent, "m_folder_qx", ui->folder_qx->text());
    addConfigItem(doc, parent, "m_folder_dj", ui->folder_dj->text());
    addConfigItem(doc, parent, "m_folder_72nwp", ui->folder_72nwp->text());
}

void config_scheduler_dlg::saveDatabaseConfig(QDomDocument& doc, QDomElement& parent)
{
    addConfigItem(doc, parent, "m_dbhost", ui->db_host->text());
    addConfigItem(doc, parent, "m_dbport", ui->db_port->text());
    addConfigItem(doc, parent, "m_dbuser", ui->db_user->text());
    addConfigItem(doc, parent, "m_dbpassword", ui->db_password->text());
    addConfigItem(doc, parent, "m_dbconnname", ui->db_connname->text());
    addConfigItem(doc, parent, "m_dbname", ui->db_name->text());
    addConfigItem(doc, parent, "m_freq", QString::number(ui->main_freq->value()));
    addConfigItem(doc, parent, "m_stationid", ui->station_id->text());

    addConfigItem(doc, parent, "m_cal_paras", ui->cal_paras->text());
    addConfigItem(doc, parent, "m_forecast_weathers", ui->forecast_weathers->text());
    addConfigItem(doc, parent, "m_forecast_powers", ui->forecast_powers->text());
    addConfigItem(doc, parent, "m_theory_powers", ui->theory_powers->text());
}

void config_scheduler_dlg::saveOtherConfigs(QDomDocument& doc, QDomElement& parent)
{
    for (auto it = m_other_configs.constBegin(); it != m_other_configs.constEnd(); ++it) {
        // Skip already saved configurations
        if (!it.key().startsWith("m_")) {
            addConfigItem(doc, parent, it.key(), it.value());
        }
    }
}

void config_scheduler_dlg::addConfigItem(QDomDocument& doc, QDomElement& parent,
                                        const QString& key, const QString& value)
{
    QDomElement item = doc.createElement("item");
    item.setAttribute("key", key);
    item.setAttribute("value", value);
    parent.appendChild(item);
}

void config_scheduler_dlg::mapUIToData()
{
    // Process schedule configuration
    m_process_config.meteor_download_enabled = ui->meteor_download_enabled->isChecked();
    m_process_config.meteor_download_time = ui->meteor_download_time->time().toString("HH:mm");
    m_process_config.meteor_download_timeout = ui->meteor_download_timeout->value();

    m_process_config.power_forecast_enabled = ui->power_forecast_enabled->isChecked();
    m_process_config.power_forecast_time = ui->power_forecast_time->time().toString("HH:mm");
    m_process_config.power_forecast_timeout = ui->power_forecast_timeout->value();

    m_process_config.ultrashort_enabled = ui->ultrashort_enabled->isChecked();
    m_process_config.ultrashort_interval = ui->ultrashort_interval->value();
    m_process_config.ultrashort_timeout = ui->ultrashort_timeout->value();
    m_process_config.ultrashort_time_offset = ui->ultrashort_time_offset->value();

    m_process_config.daily_eval_enabled = ui->daily_eval_enabled->isChecked();
        m_process_config.daily_eval_time = ui->daily_eval_time->time().toString("HH:mm");
        m_process_config.daily_eval_timeout = ui->daily_eval_timeout_spinbox->value();

        m_process_config.monthly_eval_enabled = ui->monthly_eval_enabled->isChecked();
        m_process_config.monthly_eval_day = ui->monthly_eval_day->value();
        m_process_config.monthly_eval_time = ui->monthly_eval_time->time().toString("HH:mm");
        m_process_config.monthly_eval_timeout = ui->monthly_eval_timeout->value();

        m_process_config.yearly_eval_enabled = ui->yearly_eval_enabled->isChecked();
        m_process_config.yearly_eval_date = ui->yearly_eval_date->text();
        m_process_config.yearly_eval_time = ui->yearly_eval_time->time().toString("HH:mm");
        m_process_config.yearly_eval_timeout = ui->yearly_eval_timeout->value();

        m_process_config.meteor_eval_enabled = ui->meteor_eval_enabled->isChecked();
        m_process_config.meteor_eval_interval = ui->meteor_eval_interval->value();
        m_process_config.meteor_eval_timeout = ui->meteor_eval_timeout->value();

    // File generation configuration
    m_file_config.yesterday_capacity_enabled = ui->yesterday_capacity_enabled->isChecked();
    m_file_config.yesterday_capacity_hour = ui->yesterday_capacity_hour->value();
    m_file_config.yesterday_capacity_minutes = ui->yesterday_capacity_minutes->text();

    m_file_config.weather_24h_enabled = ui->weather_24h_enabled->isChecked();
    m_file_config.weather_24h_hour = ui->weather_24h_hour->value();
    m_file_config.weather_24h_minutes = ui->weather_24h_minutes->text();

    m_file_config.weather_72h_enabled = ui->weather_72h_enabled->isChecked();
    m_file_config.weather_72h_hour = ui->weather_72h_hour->value();
    m_file_config.weather_72h_minutes = ui->weather_72h_minutes->text();

    m_file_config.realtime_enabled = ui->realtime_enabled->isChecked();
    m_file_config.realtime_minute_offsets = ui->realtime_minute_offsets->text();

    m_file_config.short_mid_830_enabled = ui->short_mid_830_enabled->isChecked();
    m_file_config.short_mid_830_hour = ui->short_mid_830_hour->value();
    m_file_config.short_mid_830_minutes = ui->short_mid_830_minutes->text();

    m_file_config.short_mid_1230_enabled = ui->short_mid_1230_enabled->isChecked();
    m_file_config.short_mid_1230_hour = ui->short_mid_1230_hour->value();
    m_file_config.short_mid_1230_minutes = ui->short_mid_1230_minutes->text();

    m_file_config.ultrashort_enabled = ui->ultrashort_file_enabled->isChecked();
    m_file_config.ultrashort_minute_offsets = ui->ultrashort_minute_offsets->text();
    m_file_config.ultrashort_time_offset = ui->ultrashort_file_time_offset->value();

    // Path configuration
    m_path_config.data_upload_folder = ui->data_upload_folder->text();
    m_path_config.power_station_name = ui->power_station_name->text();
    m_path_config.province_name = ui->province_name->text();
    m_path_config.max_send_length = ui->max_send_length->value();

    m_path_config.folder_cdq = ui->folder_cdq->text();
    m_path_config.folder_mdq = ui->folder_mdq->text();
    m_path_config.folder_dq = ui->folder_dq->text();
    m_path_config.folder_zr = ui->folder_zr->text();
    m_path_config.folder_24nwp = ui->folder_24nwp->text();
    m_path_config.folder_qx = ui->folder_qx->text();
    m_path_config.folder_dj = ui->folder_dj->text();
    m_path_config.folder_72nwp = ui->folder_72nwp->text();

    // Database configuration
    m_db_config.db_host = ui->db_host->text();
    m_db_config.db_port = ui->db_port->text();
    m_db_config.db_user = ui->db_user->text();
    m_db_config.db_password = ui->db_password->text();
    m_db_config.db_connname = ui->db_connname->text();
    m_db_config.db_name = ui->db_name->text();
    m_db_config.main_freq = ui->main_freq->value();
    m_db_config.station_id = ui->station_id->text();
}

void config_scheduler_dlg::logOperation(const QString& operation, const QString& details)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, operation, "config_scheduler_dlg", details);
    }
    qDebug() << "ConfigScheduler:" << operation << "-" << details;
}

void config_scheduler_dlg::updateStatusIndicator()
{
    QString statusText;
    QString statusStyle;

    if (m_config_modified) {
        statusText = "配置状态：已修改";
        statusStyle = "background: #e74c3c; border: 2px solid #c0392b; border-radius: 10px;";
    } else {
        statusText = "配置状态：已保存";
        statusStyle = "background: #27ae60; border: 2px solid #229954; border-radius: 10px;";
    }

    ui->label_config_status->setText(statusText);
    ui->label_status_indicator->setStyleSheet(statusStyle);
}

// Basic slot implementations
void config_scheduler_dlg::onConfigChanged()
{
    m_config_modified = true;
    updateStatusIndicator();
    logOperation("Config Changed", "Configuration has been modified");
}

void config_scheduler_dlg::onSaveConfig()
{
    // 弹出文件保存对话框
        QString file_path = QFileDialog::getSaveFileName(this, "保存XML配置",
                                                       "D:/QtPrj/debugpvf_tool/config_CSU/CSU_fmeteorandpower.config",
                                                       "配置文件 (*.config)");
        if (!file_path.isEmpty()) {
            m_config_file_path = file_path;
            if (saveConfigToXML()) {
                QMessageBox::information(this, "保存成功", "XML配置文件保存成功！");
            } else {
                QMessageBox::warning(this, "保存失败", "XML配置文件保存失败！");
            }
        }
}

void config_scheduler_dlg::onLoadConfig()
{
    // 弹出文件打开对话框
       QString file_path = QFileDialog::getOpenFileName(this, "加载XML配置",
                                                      "D:/QtPrj/debugpvf_tool/config_CSU/CSU_fmeteorandpower.config",
                                                      "配置文件 (*.config)");
       if (!file_path.isEmpty()) {
           m_config_file_path = file_path;
           if (loadConfigFromXML()) {
               QMessageBox::information(this, "加载成功", "XML配置文件加载成功！");
           } else {
               QMessageBox::warning(this, "加载失败", "XML配置文件加载失败！");
           }
       }
}
// 继续在 config_scheduler_dlg.cpp 文件中添加以下内容

bool config_scheduler_dlg::loadUIConfigFromJSON()
{
    try {
        QFile config_file(m_ui_config_path);
        if (!config_file.open(QIODevice::ReadOnly)) {
            logOperation("JSON Load", "No previous UI configuration found");
            return false;
        }

        QByteArray config_data = config_file.readAll();
        config_file.close();

        QJsonDocument doc = QJsonDocument::fromJson(config_data);
        if (doc.isNull()) {
            logOperation("JSON Parse Error", "Invalid JSON format in UI config");
            return false;
        }

        QJsonObject config_object = doc.object();

        // Load window geometry
        if (config_object.contains("window_geometry")) {
            QJsonObject geometry = config_object["window_geometry"].toObject();
            if (geometry.contains("width") && geometry.contains("height")) {
                resize(geometry["width"].toInt(), geometry["height"].toInt());
            }
        }

        // Load tab index
        if (config_object.contains("current_tab")) {
            ui->tabWidget->setCurrentIndex(config_object["current_tab"].toInt());
        }

        // Load control values
        if (config_object.contains("control_values")) {
            QJsonObject controls = config_object["control_values"].toObject();
            loadControlValuesFromJSON(controls);
        }

        logOperation("JSON Load", "UI configuration loaded successfully");
        return true;

    } catch (const std::exception& e) {
        logOperation("JSON Load Exception", QString("Exception: %1").arg(e.what()));
        return false;
    }
}

void config_scheduler_dlg::loadControlValuesFromJSON(const QJsonObject& controls)
{
    // Process schedule controls
    if (controls.contains("meteor_download_enabled")) {
        ui->meteor_download_enabled->setChecked(controls["meteor_download_enabled"].toBool());
    }
    if (controls.contains("meteor_download_time")) {
        QTime time = QTime::fromString(controls["meteor_download_time"].toString(), "HH:mm");
        if (time.isValid()) ui->meteor_download_time->setTime(time);
    }
    if (controls.contains("meteor_download_timeout")) {
        ui->meteor_download_timeout->setValue(controls["meteor_download_timeout"].toInt());
    }

    if (controls.contains("power_forecast_enabled")) {
        ui->power_forecast_enabled->setChecked(controls["power_forecast_enabled"].toBool());
    }
    if (controls.contains("power_forecast_time")) {
        QTime time = QTime::fromString(controls["power_forecast_time"].toString(), "HH:mm");
        if (time.isValid()) ui->power_forecast_time->setTime(time);
    }
    if (controls.contains("power_forecast_timeout")) {
        ui->power_forecast_timeout->setValue(controls["power_forecast_timeout"].toInt());
    }

    // Load other controls similarly...
    // For brevity, showing pattern for a few controls

    if (controls.contains("ultrashort_enabled")) {
        ui->ultrashort_enabled->setChecked(controls["ultrashort_enabled"].toBool());
    }
    if (controls.contains("ultrashort_interval")) {
        ui->ultrashort_interval->setValue(controls["ultrashort_interval"].toInt());
    }

    // File generation controls
    if (controls.contains("yesterday_capacity_enabled")) {
        ui->yesterday_capacity_enabled->setChecked(controls["yesterday_capacity_enabled"].toBool());
    }
    if (controls.contains("yesterday_capacity_hour")) {
        ui->yesterday_capacity_hour->setValue(controls["yesterday_capacity_hour"].toInt());
    }
    if (controls.contains("yesterday_capacity_minutes")) {
        ui->yesterday_capacity_minutes->setText(controls["yesterday_capacity_minutes"].toString());
    }

    // Path configuration controls
    if (controls.contains("data_upload_folder")) {
        ui->data_upload_folder->setText(controls["data_upload_folder"].toString());
    }
    if (controls.contains("power_station_name")) {
        ui->power_station_name->setText(controls["power_station_name"].toString());
    }

    // Database controls
    if (controls.contains("db_host")) {
        ui->db_host->setText(controls["db_host"].toString());
    }
    if (controls.contains("db_port")) {
        ui->db_port->setText(controls["db_port"].toString());
    }
    if (controls.contains("db_user")) {
        ui->db_user->setText(controls["db_user"].toString());
    }
    if (controls.contains("daily_eval_enabled")) {
            ui->daily_eval_enabled->setChecked(controls["daily_eval_enabled"].toBool());
        }
        if (controls.contains("daily_eval_time")) {
            QTime time = QTime::fromString(controls["daily_eval_time"].toString(), "HH:mm");
            if (time.isValid()) ui->daily_eval_time->setTime(time);
        }
        if (controls.contains("daily_eval_timeout")) {
            ui->daily_eval_timeout_spinbox->setValue(controls["daily_eval_timeout"].toInt());
        }

        if (controls.contains("monthly_eval_enabled")) {
            ui->monthly_eval_enabled->setChecked(controls["monthly_eval_enabled"].toBool());
        }
        if (controls.contains("monthly_eval_day")) {
            ui->monthly_eval_day->setValue(controls["monthly_eval_day"].toInt());
        }
        if (controls.contains("monthly_eval_time")) {
            QTime time = QTime::fromString(controls["monthly_eval_time"].toString(), "HH:mm");
            if (time.isValid()) ui->monthly_eval_time->setTime(time);
        }
        if (controls.contains("monthly_eval_timeout")) {
            ui->monthly_eval_timeout->setValue(controls["monthly_eval_timeout"].toInt());
        }

        if (controls.contains("yearly_eval_enabled")) {
            ui->yearly_eval_enabled->setChecked(controls["yearly_eval_enabled"].toBool());
        }
        if (controls.contains("yearly_eval_date")) {
            ui->yearly_eval_date->setText(controls["yearly_eval_date"].toString());
        }
        if (controls.contains("yearly_eval_time")) {
            QTime time = QTime::fromString(controls["yearly_eval_time"].toString(), "HH:mm");
            if (time.isValid()) ui->yearly_eval_time->setTime(time);
        }
        if (controls.contains("yearly_eval_timeout")) {
            ui->yearly_eval_timeout->setValue(controls["yearly_eval_timeout"].toInt());
        }

        if (controls.contains("meteor_eval_enabled")) {
            ui->meteor_eval_enabled->setChecked(controls["meteor_eval_enabled"].toBool());
        }
        if (controls.contains("meteor_eval_interval")) {
            ui->meteor_eval_interval->setValue(controls["meteor_eval_interval"].toInt());
        }
        if (controls.contains("meteor_eval_timeout")) {
            ui->meteor_eval_timeout->setValue(controls["meteor_eval_timeout"].toInt());
        }
}

bool config_scheduler_dlg::saveUIConfigToJSON()
{
    try {
        QDir config_dir = QFileInfo(m_ui_config_path).absoluteDir();
        if (!config_dir.exists()) {
            if (!config_dir.mkpath(".")) {
                logOperation("JSON Save Error", "Cannot create config directory");
                return false;
            }
        }

        QJsonObject config_object;

        // Save window geometry
        QJsonObject geometry;
        geometry["width"] = width();
        geometry["height"] = height();
        config_object["window_geometry"] = geometry;

        // Save current tab
        config_object["current_tab"] = ui->tabWidget->currentIndex();

        // Save control values
        QJsonObject controls;
        saveControlValuesToJSON(controls);
        config_object["control_values"] = controls;

        // Save timestamp
        config_object["last_saved"] = QDateTime::currentDateTime().toString(Qt::ISODate);

        QJsonDocument doc(config_object);
        QFile config_file(m_ui_config_path);
        if (!config_file.open(QIODevice::WriteOnly)) {
            logOperation("JSON Save Error", "Cannot write UI config file");
            return false;
        }

        config_file.write(doc.toJson(QJsonDocument::Indented));
        config_file.close();

        logOperation("JSON Save", "UI configuration saved successfully");
        return true;

    } catch (const std::exception& e) {
        logOperation("JSON Save Exception", QString("Exception: %1").arg(e.what()));
        QMessageBox::critical(this, "JSON Save Error",
                            QString("Failed to save UI configuration: %1").arg(e.what()));
        return false;
    }
}

void config_scheduler_dlg::saveControlValuesToJSON(QJsonObject& controls)
{
    // Process schedule controls
    controls["meteor_download_enabled"] = ui->meteor_download_enabled->isChecked();
    controls["meteor_download_time"] = ui->meteor_download_time->time().toString("HH:mm");
    controls["meteor_download_timeout"] = ui->meteor_download_timeout->value();

    controls["power_forecast_enabled"] = ui->power_forecast_enabled->isChecked();
    controls["power_forecast_time"] = ui->power_forecast_time->time().toString("HH:mm");
    controls["power_forecast_timeout"] = ui->power_forecast_timeout->value();

    controls["ultrashort_enabled"] = ui->ultrashort_enabled->isChecked();
    controls["ultrashort_interval"] = ui->ultrashort_interval->value();
    controls["ultrashort_timeout"] = ui->ultrashort_timeout->value();
    controls["ultrashort_time_offset"] = ui->ultrashort_time_offset->value();

    controls["daily_eval_enabled"] = ui->daily_eval_enabled->isChecked();
        controls["daily_eval_time"] = ui->daily_eval_time->time().toString("HH:mm");
        controls["daily_eval_timeout"] = ui->daily_eval_timeout_spinbox->value();

        controls["monthly_eval_enabled"] = ui->monthly_eval_enabled->isChecked();
        controls["monthly_eval_day"] = ui->monthly_eval_day->value();
        controls["monthly_eval_time"] = ui->monthly_eval_time->time().toString("HH:mm");
        controls["monthly_eval_timeout"] = ui->monthly_eval_timeout->value();

        controls["yearly_eval_enabled"] = ui->yearly_eval_enabled->isChecked();
        controls["yearly_eval_date"] = ui->yearly_eval_date->text();
        controls["yearly_eval_time"] = ui->yearly_eval_time->time().toString("HH:mm");
        controls["yearly_eval_timeout"] = ui->yearly_eval_timeout->value();

        controls["meteor_eval_enabled"] = ui->meteor_eval_enabled->isChecked();
        controls["meteor_eval_interval"] = ui->meteor_eval_interval->value();
        controls["meteor_eval_timeout"] = ui->meteor_eval_timeout->value();


    // File generation controls
    controls["yesterday_capacity_enabled"] = ui->yesterday_capacity_enabled->isChecked();
    controls["yesterday_capacity_hour"] = ui->yesterday_capacity_hour->value();
    controls["yesterday_capacity_minutes"] = ui->yesterday_capacity_minutes->text();

    controls["weather_24h_enabled"] = ui->weather_24h_enabled->isChecked();
    controls["weather_24h_hour"] = ui->weather_24h_hour->value();
    controls["weather_24h_minutes"] = ui->weather_24h_minutes->text();

    controls["weather_72h_enabled"] = ui->weather_72h_enabled->isChecked();
    controls["weather_72h_hour"] = ui->weather_72h_hour->value();
    controls["weather_72h_minutes"] = ui->weather_72h_minutes->text();

    controls["realtime_enabled"] = ui->realtime_enabled->isChecked();
    controls["realtime_minute_offsets"] = ui->realtime_minute_offsets->text();

    controls["short_mid_830_enabled"] = ui->short_mid_830_enabled->isChecked();
    controls["short_mid_830_hour"] = ui->short_mid_830_hour->value();
    controls["short_mid_830_minutes"] = ui->short_mid_830_minutes->text();

    controls["short_mid_1230_enabled"] = ui->short_mid_1230_enabled->isChecked();
    controls["short_mid_1230_hour"] = ui->short_mid_1230_hour->value();
    controls["short_mid_1230_minutes"] = ui->short_mid_1230_minutes->text();

    controls["ultrashort_file_enabled"] = ui->ultrashort_file_enabled->isChecked();
    controls["ultrashort_minute_offsets"] = ui->ultrashort_minute_offsets->text();
    controls["ultrashort_file_time_offset"] = ui->ultrashort_file_time_offset->value();

    // Path configuration controls
    controls["data_upload_folder"] = ui->data_upload_folder->text();
    controls["power_station_name"] = ui->power_station_name->text();
    controls["province_name"] = ui->province_name->text();
    controls["max_send_length"] = ui->max_send_length->value();

    controls["folder_cdq"] = ui->folder_cdq->text();
    controls["folder_mdq"] = ui->folder_mdq->text();
    controls["folder_dq"] = ui->folder_dq->text();
    controls["folder_zr"] = ui->folder_zr->text();
    controls["folder_24nwp"] = ui->folder_24nwp->text();
    controls["folder_qx"] = ui->folder_qx->text();
    controls["folder_dj"] = ui->folder_dj->text();
    controls["folder_72nwp"] = ui->folder_72nwp->text();

    // Database controls
    controls["db_host"] = ui->db_host->text();
    controls["db_port"] = ui->db_port->text();
    controls["db_user"] = ui->db_user->text();
    controls["db_password"] = ui->db_password->text();
    controls["db_connname"] = ui->db_connname->text();
    controls["db_name"] = ui->db_name->text();
    controls["main_freq"] = ui->main_freq->value();
    controls["station_id"] = ui->station_id->text();

    controls["cal_paras"] = ui->cal_paras->text();
    controls["forecast_weathers"] = ui->forecast_weathers->text();
    controls["forecast_powers"] = ui->forecast_powers->text();
    controls["theory_powers"] = ui->theory_powers->text();
}

// Event handlers implementation
void config_scheduler_dlg::onSaveUIConfig()
{
    // 直接使用默认路径保存，不弹出对话框
        if (saveUIConfigToJSON()) {
            QMessageBox::information(this, "保存成功", "界面配置保存成功！");
        } else {
            QMessageBox::warning(this, "保存失败", "界面配置保存失败！");
        }
}

void config_scheduler_dlg::onLoadUIConfig()
{
    // 直接使用默认路径加载，不弹出对话框
       if (loadUIConfigFromJSON()) {
           QMessageBox::information(this, "加载成功", "界面配置加载成功！");
           m_config_modified = false;
           updateStatusIndicator();
       } else {
           QMessageBox::warning(this, "加载失败", "界面配置加载失败！");
       }
}

void config_scheduler_dlg::onResetToDefaults()
{
    QMessageBox::StandardButton reply = QMessageBox::question(this, "确认重置",
        "确定要恢复所有配置为默认值吗？这将丢失所有未保存的修改。",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        resetAllToDefaults();
        m_config_modified = true;
        updateStatusIndicator();
        logOperation("Reset to Defaults", "All configurations reset to default values");
    }
}

void config_scheduler_dlg::resetAllToDefaults()
{
    // Process schedule defaults
    ui->meteor_download_enabled->setChecked(true);
    ui->meteor_download_time->setTime(QTime(7, 30));
    ui->meteor_download_timeout->setValue(10);

    ui->power_forecast_enabled->setChecked(true);
    ui->power_forecast_time->setTime(QTime(8, 30));
    ui->power_forecast_timeout->setValue(15);

    ui->ultrashort_enabled->setChecked(true);
    ui->ultrashort_interval->setValue(15);
    ui->ultrashort_timeout->setValue(5);
    ui->ultrashort_time_offset->setValue(4);

    ui->daily_eval_enabled->setChecked(true);
       ui->daily_eval_time->setTime(QTime(0, 10));
       ui->daily_eval_timeout_spinbox->setValue(10);

       ui->monthly_eval_enabled->setChecked(true);
       ui->monthly_eval_day->setValue(1);
       ui->monthly_eval_time->setTime(QTime(0, 10));
       ui->monthly_eval_timeout->setValue(10);

       ui->yearly_eval_enabled->setChecked(true);
       ui->yearly_eval_date->setText("01-01");
       ui->yearly_eval_time->setTime(QTime(0, 10));
       ui->yearly_eval_timeout->setValue(10);

       ui->meteor_eval_enabled->setChecked(true);
       ui->meteor_eval_interval->setValue(15);
       ui->meteor_eval_timeout->setValue(5);

    // File generation defaults
    ui->yesterday_capacity_enabled->setChecked(true);
    ui->yesterday_capacity_hour->setValue(8);
    ui->yesterday_capacity_minutes->setText("13");

    ui->weather_24h_enabled->setChecked(true);
    ui->weather_24h_hour->setValue(8);
    ui->weather_24h_minutes->setText("18");

    ui->weather_72h_enabled->setChecked(true);
    ui->weather_72h_hour->setValue(8);
    ui->weather_72h_minutes->setText("27");

    ui->realtime_enabled->setChecked(true);
    ui->realtime_minute_offsets->setText("2");

    ui->short_mid_830_enabled->setChecked(true);
    ui->short_mid_830_hour->setValue(8);
    ui->short_mid_830_minutes->setText("27");

    ui->short_mid_1230_enabled->setChecked(true);
    ui->short_mid_1230_hour->setValue(12);
    ui->short_mid_1230_minutes->setText("27");

    ui->ultrashort_file_enabled->setChecked(true);
    ui->ultrashort_minute_offsets->setText("7");
    ui->ultrashort_file_time_offset->setValue(10);

    // Path configuration defaults
    ui->data_upload_folder->setText("/work/int/QScadaL1.10.2.1/upload/");
    ui->power_station_name->setText("固镇钓鱼台光伏");
    ui->province_name->setText("蚌埠");
    ui->max_send_length->setValue(512);

    ui->folder_cdq->setText("CDQ");
    ui->folder_mdq->setText("MDQ");
    ui->folder_dq->setText("DQ");
    ui->folder_zr->setText("ZR");
    ui->folder_24nwp->setText("24NWP");
    ui->folder_qx->setText("qx");
    ui->folder_dj->setText("dj");
    ui->folder_72nwp->setText("72NWP");

    // Database defaults
    ui->db_host->setText("192.168.9.73");
    ui->db_port->setText("3306");
    ui->db_user->setText("root");
    ui->db_password->setText("INT@4001093999");
    ui->db_connname->setText("forecast_power");
    ui->db_name->setText("pvfforecast");
    ui->main_freq->setValue(60);
    ui->station_id->setText("INT");

    ui->cal_paras->setText("cal_paras");
    ui->forecast_weathers->setText("forecast_weather,front_forecast_weather");
    ui->forecast_powers->setText("forecast_power,front_forecast_power");
    ui->theory_powers->setText("theory_powers,front_theory_power");
}

void config_scheduler_dlg::onValidateConfig()
{
    QStringList errors;

    // Validate process schedule configurations
    if (ui->meteor_download_enabled->isChecked() &&
        ui->meteor_download_timeout->value() <= 0) {
        errors << "气象下载超时时间必须大于0";
    }

    if (ui->power_forecast_enabled->isChecked() &&
        ui->power_forecast_timeout->value() <= 0) {
        errors << "功率预测超时时间必须大于0";
    }

    if (ui->ultrashort_enabled->isChecked() &&
        (ui->ultrashort_interval->value() < 5 || ui->ultrashort_interval->value() > 60)) {
        errors << "超短期预测间隔必须在5-60分钟之间";
    }

    // Validate file generation configurations
    if (ui->yesterday_capacity_enabled->isChecked()) {
        if (!validateMinutesList(ui->yesterday_capacity_minutes->text())) {
            errors << "昨日开机容量分钟列表格式错误";
        }
    }

    if (ui->realtime_enabled->isChecked()) {
        if (!validateMinutesList(ui->realtime_minute_offsets->text())) {
            errors << "实测值分钟偏移列表格式错误";
        }
    }

    // Validate path configurations
    if (ui->data_upload_folder->text().isEmpty()) {
        errors << "数据上传目录不能为空";
    }

    if (ui->power_station_name->text().isEmpty()) {
        errors << "电站名称不能为空";
    }

    // Validate database configurations
    if (ui->db_host->text().isEmpty()) {
        errors << "数据库主机不能为空";
    }

    if (ui->db_port->text().isEmpty()) {
        errors << "数据库端口不能为空";
    }

    if (ui->db_user->text().isEmpty()) {
        errors << "数据库用户名不能为空";
    }

    if (errors.isEmpty()) {
        QMessageBox::information(this, "验证成功", "所有配置项验证通过！");
        logOperation("Config Validation", "All configurations validated successfully");
    } else {
        QString error_msg = "发现以下配置错误：\n\n" + errors.join("\n");
        QMessageBox::warning(this, "验证失败", error_msg);
        logOperation("Config Validation Error", QString("Validation failed: %1 errors").arg(errors.count()));
    }
}

bool config_scheduler_dlg::validateMinutesList(const QString& minutesStr)
{
    if (minutesStr.isEmpty()) return false;

    QStringList minutes = minutesStr.split(',');
    for (const QString& minute : minutes) {
        bool ok;
        int min = minute.trimmed().toInt(&ok);
        if (!ok || min < 0 || min > 59) {
            return false;
        }
    }
    return true;
}

void config_scheduler_dlg::onEnableAllProcesses()
{
    // Enable all process checkboxes
    QList<QCheckBox*> processCheckboxes = {
        ui->meteor_download_enabled, ui->power_forecast_enabled, ui->ultrashort_enabled,
        ui->daily_eval_enabled, ui->monthly_eval_enabled, ui->yearly_eval_enabled,
        ui->meteor_eval_enabled
    };

    for (QCheckBox* checkbox : processCheckboxes) {
        checkbox->setChecked(true);
    }

    logOperation("Enable All Processes", "All processes enabled");
}

void config_scheduler_dlg::onDisableAllProcesses()
{
    // Disable all process checkboxes
    QList<QCheckBox*> processCheckboxes = {
        ui->meteor_download_enabled, ui->power_forecast_enabled, ui->ultrashort_enabled,
        ui->daily_eval_enabled, ui->monthly_eval_enabled, ui->yearly_eval_enabled,
        ui->meteor_eval_enabled
    };

    for (QCheckBox* checkbox : processCheckboxes) {
        checkbox->setChecked(false);
    }

    logOperation("Disable All Processes", "All processes disabled");
}

void config_scheduler_dlg::onBrowseUploadFolder()
{
    QString folder = QFileDialog::getExistingDirectory(this, "选择数据上传目录",
                                                     ui->data_upload_folder->text());
    if (!folder.isEmpty()) {
        ui->data_upload_folder->setText(QDir::toNativeSeparators(folder));
    }
}

void config_scheduler_dlg::closeEvent(QCloseEvent* event)
{
    if (m_config_modified) {
        QMessageBox::StandardButton reply = QMessageBox::question(this, "未保存的更改",
            "配置已被修改，是否保存更改？",
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

        if (reply == QMessageBox::Save) {
            if (!saveConfigToXML())
            {
                QMessageBox::warning(this, "保存失败", "无法保存配置，请检查文件权限。");

                return;
            }
        } else if (reply == QMessageBox::Cancel) {

            return;
        }
    }

    // Save UI configuration on close
    saveUIConfigToJSON();

    QDialog::closeEvent(event);
}
