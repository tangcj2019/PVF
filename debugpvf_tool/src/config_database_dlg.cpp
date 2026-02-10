#include "include/config_database_dlg.h"
#include "ui_config_database_dlg.h"
#include "config_manager.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QFileDialog>
#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>

config_database_dlg::config_database_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::config_database_dlg)
{
    m_ui->setupUi(this);
    setup_ui();
    setup_connections();
    load_config();
}

config_database_dlg::~config_database_dlg()
{
    delete m_ui;
}

void config_database_dlg::setup_ui()
{
    // Set database type combo box
    QStringList db_types = {"MySQL", "SQL Server", "PostgreSQL", "Oracle"};
    m_ui->history_db_type->addItems(db_types);
    
    append_log("Database Configuration Interface Initialization Completed");
}

void config_database_dlg::setup_connections()
{
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &config_database_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &config_database_dlg::on_load_config_clicked);
    connect(m_ui->open_config_btn, &QPushButton::clicked, this, &config_database_dlg::on_open_config_clicked);
    connect(m_ui->test_realtime_db_btn, &QPushButton::clicked, this, &config_database_dlg::on_test_realtime_db_clicked);
    connect(m_ui->test_history_db_btn, &QPushButton::clicked, this, &config_database_dlg::on_test_history_db_clicked);
}

void config_database_dlg::on_save_config_clicked()
{
    QJsonObject config;
    
    // Save real-time database configuration
    config["realtime_host"] = m_ui->realtime_host->text();
    config["realtime_db_name"] = m_ui->realtime_db_name->text();
    config["realtime_user"] = m_ui->realtime_user->text();
    config["realtime_password"] = m_ui->realtime_password->text();
    
    // Save historical database configuration
    config["history_host"] = m_ui->history_host->text();
    config["history_db_name"] = m_ui->history_db_name->text();
    config["history_user"] = m_ui->history_user->text();
    config["history_password"] = m_ui->history_password->text();
    config["history_db_type"] = m_ui->history_db_type->currentText();
    
    if (ConfigManager::saveConfig("config_database_dlg", config)) {
        append_log("Configuration saved successfully");
    } else {
        append_log("Configuration save failed");
    }
}

void config_database_dlg::on_load_config_clicked()
{
    QJsonObject config = ConfigManager::loadConfig("config_database_dlg");
    
    if (config.isEmpty()) {
        append_log("Configuration load failed or configuration file does not exist");
        return;
    }
    
    // Load real-time database configuration
    if (config.contains("realtime_host")) {
        m_ui->realtime_host->setText(config["realtime_host"].toString());
    }
    
    if (config.contains("realtime_db_name")) {
        m_ui->realtime_db_name->setText(config["realtime_db_name"].toString());
    }
    
    if (config.contains("realtime_user")) {
        m_ui->realtime_user->setText(config["realtime_user"].toString());
    }
    
    if (config.contains("realtime_password")) {
        m_ui->realtime_password->setText(config["realtime_password"].toString());
    }
    
    // Load historical database configuration
    if (config.contains("history_host")) {
        m_ui->history_host->setText(config["history_host"].toString());
    }
    
    if (config.contains("history_db_name")) {
        m_ui->history_db_name->setText(config["history_db_name"].toString());
    }
    
    if (config.contains("history_user")) {
        m_ui->history_user->setText(config["history_user"].toString());
    }
    
    if (config.contains("history_password")) {
        m_ui->history_password->setText(config["history_password"].toString());
    }
    
    if (config.contains("history_db_type")) {
        QString dbType = config["history_db_type"].toString();
        int index = m_ui->history_db_type->findText(dbType);
        if (index >= 0) m_ui->history_db_type->setCurrentIndex(index);
    }
    
    append_log("Configuration loaded successfully");
}

void config_database_dlg::on_open_config_clicked()
{
    QString file_path = QFileDialog::getOpenFileName(this, "Select Configuration File", "config", "JSON Files (*.json)");
    if (!file_path.isEmpty()) {
        // Load selected configuration file
        QFile file(file_path);
        if (file.open(QIODevice::ReadOnly)) {
            QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
            file.close();
            
            if (!doc.isNull() && doc.isObject()) {
                QJsonObject config = doc.object();
                // Parse and apply configuration...
                append_log(QString("Configuration file loaded: %1").arg(file_path));
            }
        }
    }
}

void config_database_dlg::on_test_realtime_db_clicked()
{
    QString host = m_ui->realtime_host->text();
    QString db_name = m_ui->realtime_db_name->text();
    QString user = m_ui->realtime_user->text();
    QString password = m_ui->realtime_password->text();
    
    bool success = test_database_connection("Real-time Database", host, db_name, user, password, "QMYSQL");
    
    if (success) {
        QMessageBox::information(this, "Test Result", "Real-time database connection successful!");
    } else {
        QMessageBox::warning(this, "Test Result", "Real-time database connection failed!");
    }
}

void config_database_dlg::on_test_history_db_clicked()
{
    QString host = m_ui->history_host->text();
    QString db_name = m_ui->history_db_name->text();
    QString user = m_ui->history_user->text();
    QString password = m_ui->history_password->text();
    QString db_type = m_ui->history_db_type->currentText();
    
    QString driver;
    if (db_type == "MySQL") driver = "QMYSQL";
    else if (db_type == "SQL Server") driver = "QODBC";
    else if (db_type == "PostgreSQL") driver = "QPSQL";
    else if (db_type == "Oracle") driver = "QOCI";
    
    bool success = test_database_connection("Historical Database", host, db_name, user, password, driver);
    
    if (success) {
        QMessageBox::information(this, "Test Result", "Historical database connection successful!");
    } else {
        QMessageBox::warning(this, "Test Result", "Historical database connection failed!");
    }
}

bool config_database_dlg::test_database_connection(const QString &db_type, const QString &host, 
                                                 const QString &db_name, const QString &user, 
                                                 const QString &password, const QString &driver)
{
    append_log(QString("Starting %1 connection test...").arg(db_type));
    append_log(QString("Host: %1, Database: %2, User: %3").arg(host, db_name, user));
    
    QString connection_name = QString("test_connection_%1").arg(QDateTime::currentMSecsSinceEpoch());
    QSqlDatabase test_db = QSqlDatabase::addDatabase(driver, connection_name);
    
    test_db.setHostName(host);
    test_db.setDatabaseName(db_name);
    test_db.setUserName(user);
    test_db.setPassword(password);
    
    if (!test_db.open()) {
        QString error = test_db.lastError().text();
        append_log(QString("%1 connection failed: %2").arg(db_type, error));
        QSqlDatabase::removeDatabase(connection_name);
        return false;
    }
    
    append_log(QString("%1 connection successful").arg(db_type));
    test_db.close();
    QSqlDatabase::removeDatabase(connection_name);
    return true;
}

void config_database_dlg::load_config()
{
    QString config_path = "config/config_database_dlg.json";
    QFile file(config_path);
    
    if (!file.exists()) {
        append_log("Configuration file does not exist, using default configuration");
        return;
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        append_log("Unable to open configuration file");
        return;
    }
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    
    if (doc.isNull() || !doc.isObject()) {
        append_log("Configuration file format error");
        return;
    }
    
    QJsonObject config = doc.object();
    
    // Load real-time database configuration
    m_ui->realtime_host->setText(config.value("realtime_host").toString("localhost"));
    m_ui->realtime_db_name->setText(config.value("realtime_db_name").toString("pvf_realtime"));
    m_ui->realtime_user->setText(config.value("realtime_user").toString("root"));
    m_ui->realtime_password->setText(config.value("realtime_password").toString(""));
    
    // Load historical database configuration
    m_ui->history_host->setText(config.value("history_host").toString("localhost"));
    m_ui->history_db_name->setText(config.value("history_db_name").toString("pvf_history"));
    m_ui->history_user->setText(config.value("history_user").toString("root"));
    m_ui->history_password->setText(config.value("history_password").toString(""));
    
    QString db_type = config.value("history_db_type").toString("MySQL");
    int index = m_ui->history_db_type->findText(db_type);
    if (index >= 0) {
        m_ui->history_db_type->setCurrentIndex(index);
    }
}

void config_database_dlg::save_config()
{
    // Ensure configuration directory exists
    QDir config_dir("config");
    if (!config_dir.exists()) {
        config_dir.mkpath(".");
    }
    
    QJsonObject config;
    
    // Save real-time database configuration
    config["realtime_host"] = m_ui->realtime_host->text();
    config["realtime_db_name"] = m_ui->realtime_db_name->text();
    config["realtime_user"] = m_ui->realtime_user->text();
    config["realtime_password"] = m_ui->realtime_password->text();
    
    // Save historical database configuration
    config["history_host"] = m_ui->history_host->text();
    config["history_db_name"] = m_ui->history_db_name->text();
    config["history_user"] = m_ui->history_user->text();
    config["history_password"] = m_ui->history_password->text();
    config["history_db_type"] = m_ui->history_db_type->currentText();
    
    QString config_path = "config/config_database_dlg.json";
    QFile file(config_path);
    
    if (!file.open(QIODevice::WriteOnly)) {
        append_log("Unable to save configuration file");
        return;
    }
    
    file.write(QJsonDocument(config).toJson());
    file.close();
}

void config_database_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp, message));
}