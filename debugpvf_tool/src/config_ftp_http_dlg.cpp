#include "config_ftp_http_dlg.h"
#include "ui_config_ftp_http_dlg.h"
#include "logger.h"
#include "ftpDownloader.h"
#include "QThread"

#include <QFile>
#include <QDir>
#include <QMessageBox>
#include <QDateTime>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTextStream>
#include <QDomDocument>

config_ftp_http_dlg::config_ftp_http_dlg(QWidget *parent)
    : QDialog(parent)
    , m_ui(new Ui::config_ftp_http_dlg)
    , m_logger(Logger::getInstance())
    , m_autoSaveTimer(nullptr)
{
    m_ui->setupUi(this);
    
    // Set configuration file paths
    m_ftpConfigPath = "D:/QtPrj/debugpvf_tool/config_CSU/CSU_ftpdownloadfiles.config";
    m_httpConfigPath = "D:/QtPrj/debugpvf_tool/config_CSU/CSU_http2sqltable.config";
    m_jsonConfigPath = "D:/QtPrj/debugpvf_tool/config/config_ftp_http_config.json";
    
    try {
        setup_ui();
        setup_connections();
        
        // Load existing configurations
        load_ftp_config_from_xml(m_ftpConfigPath);
        load_http_config_from_xml(m_httpConfigPath);
        load_config();
        update_ui_from_config();
        
        append_log("FTP/HTTP configuration dialog initialized successfully");
        
    } catch (const std::exception& e) {
        append_log(QString("Error during initialization: %1").arg(e.what()));
        QMessageBox::critical(this, "初始化错误", 
                            QString("对话框初始化失败: %1").arg(e.what()));
    }
}

config_ftp_http_dlg::~config_ftp_http_dlg()
{
    if (m_autoSaveTimer) {
        m_autoSaveTimer->stop();
        delete m_autoSaveTimer;
    }
    delete m_ui;
}

void config_ftp_http_dlg::setup_ui()
{
    log_test_step("setup_ui", 5, 1, "start_ui_setup",
                 "config_ftp_http_dlg", "setup_ui",
                 "step", "1/5");
    
    // Set window properties
    setWindowTitle("光伏预测系统 FTP/HTTP 配置");
    resize(1000, 700);
    setMinimumSize(800, 600);
    
    log_test_step("setup_ui", 5, 2, "set_window_properties",
                 "config_ftp_http_dlg", "setup_ui",
                 "window_configured", "true");
    
    // Initialize auto-save timer
    m_autoSaveTimer = new QTimer(this);
    m_autoSaveTimer->setSingleShot(true);
    connect(m_autoSaveTimer, &QTimer::timeout, this, &config_ftp_http_dlg::save_config);
    
    log_test_step("setup_ui", 5, 3, "initialize_auto_save_timer",
                 "config_ftp_http_dlg", "setup_ui",
                 "auto_save_timer_initialized", "true");
    
    append_log("UI setup completed successfully");
    
    log_test_step("setup_ui", 5, 4, "ui_setup_complete",
                 "config_ftp_http_dlg", "setup_ui",
                 "setup_result", "success");
}

void config_ftp_http_dlg::setup_connections()
{
    log_test_step("setup_connections", 6, 1, "start_connection_setup",
                 "config_ftp_http_dlg", "setup_connections",
                 "step", "1/6");
    
    // Configuration buttons
    connect(m_ui->save_config_btn, &QPushButton::clicked, this, &config_ftp_http_dlg::on_save_config_clicked);
    connect(m_ui->load_config_btn, &QPushButton::clicked, this, &config_ftp_http_dlg::on_load_config_clicked);
    // 测试按钮连接
     connect(m_ui->ftp_test_btn, &QPushButton::clicked, this, &config_ftp_http_dlg::on_ftp_test_clicked);
     connect(m_ui->http_nbqzts_test_btn, &QPushButton::clicked, this, &config_ftp_http_dlg::on_http_nbqzts_test_clicked);
     connect(m_ui->http_weathers_test_btn, &QPushButton::clicked, this, &config_ftp_http_dlg::on_http_weathers_test_clicked);
     connect(m_ui->http_powers_test_btn, &QPushButton::clicked, this, &config_ftp_http_dlg::on_http_powers_test_clicked);
     connect(m_ui->http_kjrls_test_btn, &QPushButton::clicked, this, &config_ftp_http_dlg::on_http_kjrls_test_clicked);



    log_test_step("setup_connections", 6, 2, "connect_config_buttons",
                 "config_ftp_http_dlg", "setup_connections",
                 "config_buttons_connected", "true");
    
    // Setup FTP and HTTP connections
    setup_ftp_connections();
    setup_http_connections();
    
    log_test_step("setup_connections", 6, 3, "setup_ftp_http_connections",
                 "config_ftp_http_dlg", "setup_connections",
                 "ftp_http_connections_setup", "true");
    
    append_log("All signal-slot connections established successfully");
    
    log_test_step("setup_connections", 6, 4, "connections_complete",
                 "config_ftp_http_dlg", "setup_connections",
                 "setup_result", "success");
}
void config_ftp_http_dlg::on_ftp_test_clicked()
{
    log_test_step("ftp_test", 5, 1, "button_clicked",
                 "config_ftp_http_dlg", "on_ftp_test_clicked",
                 "button_name", "ftp_test_btn");
    
    try {
        append_log("开始FTP下载测试...");
        
        // 更新成员变量确保使用最新界面参数
        update_member_variables();
        
        // 验证FTP配置
        if (!validate_ftp_config()) {
            append_log("FTP配置验证失败，请检查参数");
            log_test_step("ftp_test", 5, 2, "config_validation_failed",
                         "config_ftp_http_dlg", "on_ftp_test_clicked",
                         "validation_result", "failed");
            return;
        }
        
        log_test_step("ftp_test", 5, 2, "config_validation_passed",
                     "config_ftp_http_dlg", "on_ftp_test_clicked",
                     "validation_result", "passed");
        
        // 创建ftpDownloader实例
     //   ftpDownloader* downloader = new ftpDownloader(this);
        
        // 设置FTP参数（使用界面控件参数）
        m_ftpDownloader.m_ftpserver = m_ftpConfig.server;
        m_ftpDownloader.m_ftpport = m_ftpConfig.port;
        m_ftpDownloader.m_ftpuser = m_ftpConfig.user;
        m_ftpDownloader.m_ftppassword = m_ftpConfig.password;
        m_ftpDownloader.m_filePrefix = m_ftpConfig.filePrefix;
        m_ftpDownloader.m_fileSuffix = m_ftpConfig.fileSuffix;
        m_ftpDownloader.m_localDir = m_ftpConfig.downloadDir;
        
        append_log(QString("FTP服务器: %1:%2").arg(m_ftpConfig.server).arg(m_ftpConfig.port));
        append_log(QString("用户名: %1").arg(m_ftpConfig.user));
        append_log(QString("文件命名: %1[日期]%2").arg(m_ftpConfig.filePrefix).arg(m_ftpConfig.fileSuffix));
        append_log(QString("下载目录: %1").arg(m_ftpConfig.downloadDir));
        
        log_test_step("ftp_test", 5, 3, "downloader_configured",
                     "config_ftp_http_dlg", "on_ftp_test_clicked",
                     "downloader_status", "configured");

        qDebug() << "=== 界面参数验证 ===";
           qDebug() << "FTP服务器:" << m_ui->ftp_server_edit->text();
           qDebug() << "FTP端口:" << m_ui->ftp_port_edit->text();
           qDebug() << "FTP用户:" << m_ui->ftp_user_edit->text();
           qDebug() << "FTP密码长度:" << m_ui->ftp_password_edit->text().length();
           qDebug() << "文件前缀:" << m_ui->ftp_filePrefix_edit->text();
           qDebug() << "文件后缀:" << m_ui->ftp_fileSuffix_edit->text();
           qDebug() << "下载目录:" << m_ui->ftp_downloadDir_edit->text();
        
        // 执行下载测试
        append_log("正在连接FTP服务器并下载文件...");
        bool downloadResult = m_ftpDownloader.downloadFile();
        QThread::sleep(20); // 休眠5秒
        
        if (downloadResult) {
            append_log("FTP下载测试启动成功，等待下载完成...");
            log_test_step("ftp_test", 5, 4, "download_started",
                         "config_ftp_http_dlg", "on_ftp_test_clicked",
                         "download_status", "started");
            
            // 注意：由于ftpDownloader是异步操作，实际结果需要通过信号获取
            // 这里我们暂时只检查启动状态，完整实现需要添加信号连接
            
        } else {
            QString errorMsg = m_ftpDownloader.getLastError();
            append_log(QString("FTP下载测试失败: %1").arg(errorMsg));
            log_test_step("ftp_test", 5, 4, "download_failed",
                         "config_ftp_http_dlg", "on_ftp_test_clicked",
                         "download_status", QString("failed: %1").arg(errorMsg));
        }
        
        // 清理资源

        
    } catch (const std::exception& e) {
        append_log(QString("FTP下载测试异常: %1").arg(e.what()));
        log_test_step("ftp_test", 5, 5, "test_exception",
                     "config_ftp_http_dlg", "on_ftp_test_clicked",
                     "exception", QString(e.what()));
    }
}

void config_ftp_http_dlg::on_http_nbqzts_test_clicked()
{
    log_test_step("http_nbqzts_test", 3, 1, "button_clicked",
                 "config_ftp_http_dlg", "on_http_nbqzts_test_clicked",
                 "button_name", "http_nbqzts_test_btn");
    
    append_log("内部权重API测试功能待实现");
    
    log_test_step("http_nbqzts_test", 3, 2, "test_pending",
                 "config_ftp_http_dlg", "on_http_nbqzts_test_clicked",
                 "test_status", "pending_implementation");
}

void config_ftp_http_dlg::on_http_weathers_test_clicked()
{
    log_test_step("http_weathers_test", 3, 1, "button_clicked",
                 "config_ftp_http_dlg", "on_http_weathers_test_clicked",
                 "button_name", "http_weathers_test_btn");
    
    append_log("气象数据API测试功能待实现");
    
    log_test_step("http_weathers_test", 3, 2, "test_pending",
                 "config_ftp_http_dlg", "on_http_weathers_test_clicked",
                 "test_status", "pending_implementation");
}

void config_ftp_http_dlg::on_http_powers_test_clicked()
{
    log_test_step("http_powers_test", 3, 1, "button_clicked",
                 "config_ftp_http_dlg", "on_http_powers_test_clicked",
                 "button_name", "http_powers_test_btn");
    
    append_log("功率数据API测试功能待实现");
    
    log_test_step("http_powers_test", 3, 2, "test_pending",
                 "config_ftp_http_dlg", "on_http_powers_test_clicked",
                 "test_status", "pending_implementation");
}

void config_ftp_http_dlg::on_http_kjrls_test_clicked()
{
    log_test_step("http_kjrls_test", 3, 1, "button_clicked",
                 "config_ftp_http_dlg", "on_http_kjrls_test_clicked",
                 "button_name", "http_kjrls_test_btn");
    
    append_log("空间容量API测试功能待实现");
    
    log_test_step("http_kjrls_test", 3, 2, "test_pending",
                 "config_ftp_http_dlg", "on_http_kjrls_test_clicked",
                 "test_status", "pending_implementation");
}
void config_ftp_http_dlg::setup_ftp_connections()
{
    // FTP server connections
    connect(m_ui->ftp_server_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_server_changed);
    connect(m_ui->ftp_port_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_port_changed);
    connect(m_ui->ftp_user_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_user_changed);
    connect(m_ui->ftp_password_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_password_changed);
    
    // FTP file naming connections
    connect(m_ui->ftp_filePrefix_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_filePrefix_changed);
    connect(m_ui->ftp_fileSuffix_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_fileSuffix_changed);
    
    // FTP schedule connections
    connect(m_ui->ftp_downloadDir_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_downloadDir_changed);
    connect(m_ui->ftp_scanHour_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_scanHour_changed);
    connect(m_ui->ftp_scanMinute_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_ftp_scanMinute_changed);
}

void config_ftp_http_dlg::setup_http_connections()
{
    // HTTP database connections
    connect(m_ui->http_dbHost_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_dbHost_changed);
    connect(m_ui->http_dbPort_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_dbPort_changed);
    connect(m_ui->http_dbUser_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_dbUser_changed);
    connect(m_ui->http_dbPassword_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_dbPassword_changed);
    connect(m_ui->http_dbName_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_dbName_changed);
    connect(m_ui->http_dbConnName_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_dbConnName_changed);
    connect(m_ui->http_freq_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_freq_changed);
    connect(m_ui->http_storeq_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_storeq_changed);
    
    // HTTP URL connections
    connect(m_ui->http_urlNbqzts_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_urlNbqzts_changed);
    connect(m_ui->http_urlWeathers_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_urlWeathers_changed);
    connect(m_ui->http_urlPowers_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_urlPowers_changed);
    connect(m_ui->http_urlKjrls_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_urlKjrls_changed);
    
    // HTTP station and table connections
    connect(m_ui->http_stationIds_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_stationIds_changed);
    connect(m_ui->http_measureNbqzts_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_measureNbqzts_changed);
    connect(m_ui->http_measureWeathers_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_measureWeathers_changed);
    connect(m_ui->http_measurePowers_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_measurePowers_changed);
    connect(m_ui->http_measureKjrls_edit, &QLineEdit::textChanged, this, &config_ftp_http_dlg::on_http_measureKjrls_changed);
}

// Configuration management slots
void config_ftp_http_dlg::on_save_config_clicked()
{
    log_test_step("save_configuration", 4, 1, "button_clicked",
                 "config_ftp_http_dlg", "on_save_config_clicked",
                 "button_name", "save_config_btn");
    
    try {
        update_member_variables();
        
        // Validate configurations before saving
        if (!validate_ftp_config() || !validate_http_config()) {
            append_log("Configuration validation failed, please check your settings");
            QMessageBox::warning(this, "配置验证失败", "请检查配置参数是否正确");
            log_test_step("save_configuration", 4, 2, "validation_failed",
                         "config_ftp_http_dlg", "on_save_config_clicked",
                         "validation_result", "failed");
            return;
        }
        
        log_test_step("save_configuration", 4, 2, "validation_passed",
                     "config_ftp_http_dlg", "on_save_config_clicked",
                     "validation_result", "passed");
        
        save_config();
        append_log("Configuration saved successfully");
        
        log_test_step("save_configuration", 4, 3, "save_complete",
                     "config_ftp_http_dlg", "on_save_config_clicked",
                     "save_result", "success");
        
    } catch (const std::exception& e) {
        append_log(QString("Error saving configuration: %1").arg(e.what()));
        QMessageBox::warning(this, "保存错误", QString("保存配置时发生错误: %1").arg(e.what()));
        log_test_step("save_configuration", 4, 4, "save_failed",
                     "config_ftp_http_dlg", "on_save_config_clicked",
                     "save_result", QString("failed: %1").arg(e.what()));
    }
}

void config_ftp_http_dlg::on_load_config_clicked()
{
    log_test_step("load_configuration", 4, 1, "button_clicked",
                 "config_ftp_http_dlg", "on_load_config_clicked",
                 "button_name", "load_config_btn");
    
    try {
        load_config();
        update_ui_from_config();
        append_log("Configuration loaded successfully");
        
        log_test_step("load_configuration", 4, 2, "load_complete",
                     "config_ftp_http_dlg", "on_load_config_clicked",
                     "load_result", "success");
        
    } catch (const std::exception& e) {
        append_log(QString("Error loading configuration: %1").arg(e.what()));
        QMessageBox::warning(this, "加载错误", QString("加载配置时发生错误: %1").arg(e.what()));
        log_test_step("load_configuration", 4, 3, "load_failed",
                     "config_ftp_http_dlg", "on_load_config_clicked",
                     "load_result", QString("failed: %1").arg(e.what()));
    }
}


void config_ftp_http_dlg::on_reset_defaults_clicked()
{
    log_test_step("reset_defaults", 3, 1, "button_clicked",
                 "config_ftp_http_dlg", "on_reset_defaults_clicked",
                 "button_name", "reset_defaults_btn");
    
    try {
        reset_to_defaults();
        append_log("Configuration reset to defaults");
        
        log_test_step("reset_defaults", 3, 2, "reset_complete",
                     "config_ftp_http_dlg", "on_reset_defaults_clicked",
                     "reset_result", "success");
        
    } catch (const std::exception& e) {
        append_log(QString("Error resetting to defaults: %1").arg(e.what()));
        log_test_step("reset_defaults", 3, 3, "reset_failed",
                     "config_ftp_http_dlg", "on_reset_defaults_clicked",
                     "reset_result", QString("failed: %1").arg(e.what()));
    }
}

// FTP configuration slots implementation
void config_ftp_http_dlg::on_ftp_server_changed() 
{ 
    m_ftpConfig.server = m_ui->ftp_server_edit->text(); 
    append_log(QString("FTP server updated: %1").arg(m_ftpConfig.server));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_ftp_port_changed() 
{ 
    m_ftpConfig.port = m_ui->ftp_port_edit->text(); 
    append_log(QString("FTP port updated: %1").arg(m_ftpConfig.port));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_ftp_user_changed() 
{ 
    m_ftpConfig.user = m_ui->ftp_user_edit->text(); 
    append_log(QString("FTP user updated: %1").arg(m_ftpConfig.user));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_ftp_password_changed() 
{ 
    m_ftpConfig.password = m_ui->ftp_password_edit->text(); 
    append_log("FTP password updated");
    auto_save_config(); 
}

void config_ftp_http_dlg::on_ftp_filePrefix_changed() 
{ 
    m_ftpConfig.filePrefix = m_ui->ftp_filePrefix_edit->text(); 
    append_log(QString("FTP file prefix updated: %1").arg(m_ftpConfig.filePrefix));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_ftp_fileSuffix_changed() 
{ 
    m_ftpConfig.fileSuffix = m_ui->ftp_fileSuffix_edit->text(); 
    append_log(QString("FTP file suffix updated: %1").arg(m_ftpConfig.fileSuffix));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_ftp_downloadDir_changed() 
{ 
    m_ftpConfig.downloadDir = m_ui->ftp_downloadDir_edit->text(); 
    append_log(QString("FTP download directory updated: %1").arg(m_ftpConfig.downloadDir));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_ftp_scanHour_changed() 
{ 
    m_ftpConfig.scanHour = m_ui->ftp_scanHour_edit->text(); 
    append_log(QString("FTP scan hour updated: %1").arg(m_ftpConfig.scanHour));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_ftp_scanMinute_changed() 
{ 
    m_ftpConfig.scanMinute = m_ui->ftp_scanMinute_edit->text(); 
    append_log(QString("FTP scan minute updated: %1").arg(m_ftpConfig.scanMinute));
    auto_save_config(); 
}

// HTTP configuration slots implementation
void config_ftp_http_dlg::on_http_dbHost_changed() 
{ 
    m_httpConfig.dbHost = m_ui->http_dbHost_edit->text(); 
    append_log(QString("HTTP DB host updated: %1").arg(m_httpConfig.dbHost));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_dbPort_changed() 
{ 
    m_httpConfig.dbPort = m_ui->http_dbPort_edit->text(); 
    append_log(QString("HTTP DB port updated: %1").arg(m_httpConfig.dbPort));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_dbUser_changed() 
{ 
    m_httpConfig.dbUser = m_ui->http_dbUser_edit->text(); 
    append_log(QString("HTTP DB user updated: %1").arg(m_httpConfig.dbUser));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_dbPassword_changed() 
{ 
    m_httpConfig.dbPassword = m_ui->http_dbPassword_edit->text(); 
    append_log("HTTP DB password updated");
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_dbName_changed() 
{ 
    m_httpConfig.dbName = m_ui->http_dbName_edit->text(); 
    append_log(QString("HTTP DB name updated: %1").arg(m_httpConfig.dbName));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_dbConnName_changed() 
{ 
    m_httpConfig.dbConnName = m_ui->http_dbConnName_edit->text(); 
    append_log(QString("HTTP DB connection name updated: %1").arg(m_httpConfig.dbConnName));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_freq_changed() 
{ 
    m_httpConfig.freq = m_ui->http_freq_edit->text(); 
    append_log(QString("HTTP frequency updated: %1").arg(m_httpConfig.freq));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_storeq_changed() 
{ 
    m_httpConfig.storeq = m_ui->http_storeq_edit->text(); 
    append_log(QString("HTTP store queue updated: %1").arg(m_httpConfig.storeq));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_urlNbqzts_changed() 
{ 
    m_httpConfig.urlNbqzts = m_ui->http_urlNbqzts_edit->text(); 
    append_log(QString("HTTP URL for NBQZTS updated: %1").arg(m_httpConfig.urlNbqzts));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_urlWeathers_changed() 
{ 
    m_httpConfig.urlWeathers = m_ui->http_urlWeathers_edit->text(); 
    append_log(QString("HTTP URL for weathers updated: %1").arg(m_httpConfig.urlWeathers));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_urlPowers_changed() 
{ 
    m_httpConfig.urlPowers = m_ui->http_urlPowers_edit->text(); 
    append_log(QString("HTTP URL for powers updated: %1").arg(m_httpConfig.urlPowers));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_urlKjrls_changed() 
{ 
    m_httpConfig.urlKjrls = m_ui->http_urlKjrls_edit->text(); 
    append_log(QString("HTTP URL for KJRls updated: %1").arg(m_httpConfig.urlKjrls));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_stationIds_changed() 
{ 
    m_httpConfig.stationIds = m_ui->http_stationIds_edit->text(); 
    append_log(QString("HTTP station IDs updated: %1").arg(m_httpConfig.stationIds));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_measureNbqzts_changed() 
{ 
    m_httpConfig.measureNbqzts = m_ui->http_measureNbqzts_edit->text(); 
    append_log(QString("HTTP measure NBQZTs updated: %1").arg(m_httpConfig.measureNbqzts));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_measureWeathers_changed() 
{ 
    m_httpConfig.measureWeathers = m_ui->http_measureWeathers_edit->text(); 
    append_log(QString("HTTP measure weathers updated: %1").arg(m_httpConfig.measureWeathers));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_measurePowers_changed() 
{ 
    m_httpConfig.measurePowers = m_ui->http_measurePowers_edit->text(); 
    append_log(QString("HTTP measure powers updated: %1").arg(m_httpConfig.measurePowers));
    auto_save_config(); 
}

void config_ftp_http_dlg::on_http_measureKjrls_changed() 
{ 
    m_httpConfig.measureKjrls = m_ui->http_measureKjrls_edit->text(); 
    append_log(QString("HTTP measure KJRls updated: %1").arg(m_httpConfig.measureKjrls));
    auto_save_config(); 
}

// XML configuration methods
bool config_ftp_http_dlg::load_ftp_config_from_xml(const QString& configPath)
{
    log_test_step("load_ftp_xml_config", 6, 1, "start_loading",
                 "config_ftp_http_dlg", "load_ftp_config_from_xml",
                 "config_path", configPath);
    
    try {
        QFile file(configPath);
        if (!file.exists()) {
            append_log(QString("FTP config file not found: %1, using defaults").arg(configPath));
            log_test_step("load_ftp_xml_config", 6, 2, "file_not_found",
                         "config_ftp_http_dlg", "load_ftp_config_from_xml",
                         "file_exists", "false");
            return false;
        }
        
        if (!file.open(QIODevice::ReadOnly)) {
            append_log(QString("Failed to open FTP config file: %1").arg(configPath));
            log_test_step("load_ftp_xml_config", 6, 2, "file_open_failed",
                         "config_ftp_http_dlg", "load_ftp_config_from_xml",
                         "file_opened", "false");
            return false;
        }
        
        QDomDocument doc;
        QString errorMsg;
        int errorLine, errorColumn;
        if (!doc.setContent(&file, &errorMsg, &errorLine, &errorColumn)) {
            append_log(QString("Failed to parse FTP config XML: %1 at line %2, column %3")
                      .arg(errorMsg).arg(errorLine).arg(errorColumn));
            file.close();
            log_test_step("load_ftp_xml_config", 6, 3, "xml_parse_failed",
                         "config_ftp_http_dlg", "load_ftp_config_from_xml",
                         "parse_result", "failed");
            return false;
        }
        file.close();
        
        QDomElement root = doc.documentElement();
        QDomNodeList items = root.elementsByTagName("item");
        
        int loadedItems = 0;
        for (int i = 0; i < items.count(); ++i) {
            QDomElement item = items.at(i).toElement();
            QString key = item.attribute("key");
            QString value = item.attribute("value");
            
            if (key == "m_ftpserver") { m_ftpConfig.server = value; loadedItems++; }
            else if (key == "m_ftpport") { m_ftpConfig.port = value; loadedItems++; }
            else if (key == "m_ftpuser") { m_ftpConfig.user = value; loadedItems++; }
            else if (key == "m_ftppassword") { m_ftpConfig.password = value; loadedItems++; }
            else if (key == "m_filePrefix") { m_ftpConfig.filePrefix = value; loadedItems++; }
            else if (key == "m_fileSuffix") { m_ftpConfig.fileSuffix = value; loadedItems++; }
            else if (key == "m_downloadDir") { m_ftpConfig.downloadDir = value; loadedItems++; }
            else if (key == "m_scanHour") { m_ftpConfig.scanHour = value; loadedItems++; }
            else if (key == "m_scanMinute") { m_ftpConfig.scanMinute = value; loadedItems++; }
        }
        
        append_log(QString("FTP configuration loaded from XML successfully, %1 items loaded").arg(loadedItems));
        log_test_step("load_ftp_xml_config", 6, 4, "load_successful",
                     "config_ftp_http_dlg", "load_ftp_config_from_xml",
                     "items_loaded", QString::number(loadedItems));
        return true;
        
    } catch (const std::exception& e) {
        append_log(QString("Error loading FTP config: %1").arg(e.what()));
        log_test_step("load_ftp_xml_config", 6, 5, "load_failed",
                     "config_ftp_http_dlg", "load_ftp_config_from_xml",
                     "error", QString(e.what()));
        return false;
    }
}

bool config_ftp_http_dlg::load_http_config_from_xml(const QString& configPath)
{
    log_test_step("load_http_xml_config", 6, 1, "start_loading",
                 "config_ftp_http_dlg", "load_http_config_from_xml",
                 "config_path", configPath);
    
    try {
        QFile file(configPath);
        if (!file.exists()) {
            append_log(QString("HTTP config file not found: %1, using defaults").arg(configPath));
            log_test_step("load_http_xml_config", 6, 2, "file_not_found",
                         "config_ftp_http_dlg", "load_http_config_from_xml",
                         "file_exists", "false");
            return false;
        }
        
        if (!file.open(QIODevice::ReadOnly)) {
            append_log(QString("Failed to open HTTP config file: %1").arg(configPath));
            log_test_step("load_http_xml_config", 6, 2, "file_open_failed",
                         "config_ftp_http_dlg", "load_http_config_from_xml",
                         "file_opened", "false");
            return false;
        }
        
        QDomDocument doc;
        QString errorMsg;
        int errorLine, errorColumn;
        if (!doc.setContent(&file, &errorMsg, &errorLine, &errorColumn)) {
            append_log(QString("Failed to parse HTTP config XML: %1 at line %2, column %3")
                      .arg(errorMsg).arg(errorLine).arg(errorColumn));
            file.close();
            log_test_step("load_http_xml_config", 6, 3, "xml_parse_failed",
                         "config_ftp_http_dlg", "load_http_config_from_xml",
                         "parse_result", "failed");
            return false;
        }
        file.close();
        
        QDomElement root = doc.documentElement();
        QDomNodeList items = root.elementsByTagName("item");
        
        int loadedItems = 0;
        for (int i = 0; i < items.count(); ++i) {
            QDomElement item = items.at(i).toElement();
            QString key = item.attribute("key");
            QString value = item.attribute("value");
            
            if (key == "m_dbhost") { m_httpConfig.dbHost = value; loadedItems++; }
            else if (key == "m_dbport") { m_httpConfig.dbPort = value; loadedItems++; }
            else if (key == "m_dbuser") { m_httpConfig.dbUser = value; loadedItems++; }
            else if (key == "m_dbpassword") { m_httpConfig.dbPassword = value; loadedItems++; }
            else if (key == "m_dbname") { m_httpConfig.dbName = value; loadedItems++; }
            else if (key == "m_dbconnname") { m_httpConfig.dbConnName = value; loadedItems++; }
            else if (key == "m_freq") { m_httpConfig.freq = value; loadedItems++; }
            else if (key == "m_storeq") { m_httpConfig.storeq = value; loadedItems++; }
            else if (key == "m_url_nbqzts") { m_httpConfig.urlNbqzts = value; loadedItems++; }
            else if (key == "m_url_weathers") { m_httpConfig.urlWeathers = value; loadedItems++; }
            else if (key == "m_url_powers") { m_httpConfig.urlPowers = value; loadedItems++; }
            else if (key == "m_url_kjrls") { m_httpConfig.urlKjrls = value; loadedItems++; }
            else if (key == "m_station_ids") { m_httpConfig.stationIds = value; loadedItems++; }
            else if (key == "m_measure_nbqzts") { m_httpConfig.measureNbqzts = value; loadedItems++; }
            else if (key == "m_measure_weathers") { m_httpConfig.measureWeathers = value; loadedItems++; }
            else if (key == "m_measure_powers") { m_httpConfig.measurePowers = value; loadedItems++; }
            else if (key == "m_measure_kjrls") { m_httpConfig.measureKjrls = value; loadedItems++; }
        }
        
        append_log(QString("HTTP configuration loaded from XML successfully, %1 items loaded").arg(loadedItems));
        log_test_step("load_http_xml_config", 6, 4, "load_successful",
                     "config_ftp_http_dlg", "load_http_config_from_xml",
                     "items_loaded", QString::number(loadedItems));
        return true;
        
    } catch (const std::exception& e) {
        append_log(QString("Error loading HTTP config: %1").arg(e.what()));
        log_test_step("load_http_xml_config", 6, 5, "load_failed",
                     "config_ftp_http_dlg", "load_http_config_from_xml",
                     "error", QString(e.what()));
        return false;
    }
}

bool config_ftp_http_dlg::save_ftp_config_to_xml(const QString& configPath)
{
    log_test_step("save_ftp_xml_config", 6, 1, "start_saving",
                 "config_ftp_http_dlg", "save_ftp_config_to_xml",
                 "config_path", configPath);
    
    try {
        QDomDocument doc;
        QDomProcessingInstruction instr = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"");
        doc.appendChild(instr);
        
        QDomElement root = doc.createElement("configuration");
        doc.appendChild(root);
        
        QDomElement explain = doc.createElement("Explain");
        root.appendChild(explain);
        
        // Add comment
        QDomComment comment = doc.createComment("FTP服务器连接配置");
        explain.appendChild(comment);
        
        // Create configuration items
        QVector<QPair<QString, QString>> configItems = {
            {"m_ftpserver", m_ftpConfig.server},
            {"m_ftpport", m_ftpConfig.port},
            {"m_ftpuser", m_ftpConfig.user},
            {"m_ftppassword", m_ftpConfig.password},
            {"m_filePrefix", m_ftpConfig.filePrefix},
            {"m_fileSuffix", m_ftpConfig.fileSuffix},
            {"m_downloadDir", m_ftpConfig.downloadDir},
            {"m_scanHour", m_ftpConfig.scanHour},
            {"m_scanMinute", m_ftpConfig.scanMinute}
        };
        
        for (const auto& item : configItems) {
            QDomElement configItem = doc.createElement("item");
            configItem.setAttribute("key", item.first);
            configItem.setAttribute("value", item.second);
            explain.appendChild(configItem);
        }
        
        // Save to file
        QFile file(configPath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            append_log(QString("Failed to open FTP config file for writing: %1").arg(configPath));
            log_test_step("save_ftp_xml_config", 6, 2, "file_open_failed",
                         "config_ftp_http_dlg", "save_ftp_config_to_xml",
                         "file_opened", "false");
            return false;
        }
        
        QTextStream out(&file);
        out.setCodec("UTF-8");
        doc.save(out, 4);
        file.close();
        
        append_log("FTP configuration saved to XML successfully");
        log_test_step("save_ftp_xml_config", 6, 3, "save_successful",
                     "config_ftp_http_dlg", "save_ftp_config_to_xml",
                     "save_result", "success");
        return true;
        
    } catch (const std::exception& e) {
        append_log(QString("Error saving FTP config: %1").arg(e.what()));
        log_test_step("save_ftp_xml_config", 6, 4, "save_failed",
                     "config_ftp_http_dlg", "save_ftp_config_to_xml",
                     "error", QString(e.what()));
        return false;
    }
}

bool config_ftp_http_dlg::save_http_config_to_xml(const QString& configPath)
{
    log_test_step("save_http_xml_config", 6, 1, "start_saving",
                 "config_ftp_http_dlg", "save_http_config_to_xml",
                 "config_path", configPath);
    
    try {
        QDomDocument doc;
        QDomProcessingInstruction instr = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"");
        doc.appendChild(instr);
        
        QDomElement root = doc.createElement("configuration");
        doc.appendChild(root);
        
        QDomElement explain = doc.createElement("Explain");
        root.appendChild(explain);
        
        // Add comment
        QDomComment comment = doc.createComment("HTTP到数据库表配置");
        explain.appendChild(comment);
        
        // Create configuration items
        QVector<QPair<QString, QString>> configItems = {
            {"m_dbhost", m_httpConfig.dbHost},
            {"m_dbport", m_httpConfig.dbPort},
            {"m_dbuser", m_httpConfig.dbUser},
            {"m_dbpassword", m_httpConfig.dbPassword},
            {"m_dbname", m_httpConfig.dbName},
            {"m_dbconnname", m_httpConfig.dbConnName},
            {"m_freq", m_httpConfig.freq},
            {"m_storeq", m_httpConfig.storeq},
            {"m_url_nbqzts", m_httpConfig.urlNbqzts},
            {"m_url_weathers", m_httpConfig.urlWeathers},
            {"m_url_powers", m_httpConfig.urlPowers},
            {"m_url_kjrls", m_httpConfig.urlKjrls},
            {"m_station_ids", m_httpConfig.stationIds},
            {"m_measure_nbqzts", m_httpConfig.measureNbqzts},
            {"m_measure_weathers", m_httpConfig.measureWeathers},
            {"m_measure_powers", m_httpConfig.measurePowers},
            {"m_measure_kjrls", m_httpConfig.measureKjrls}
        };
        
        for (const auto& item : configItems) {
            QDomElement configItem = doc.createElement("item");
            configItem.setAttribute("key", item.first);
            configItem.setAttribute("value", item.second);
            explain.appendChild(configItem);
        }
        
        // Save to file
        QFile file(configPath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            append_log(QString("Failed to open HTTP config file for writing: %1").arg(configPath));
            log_test_step("save_http_xml_config", 6, 2, "file_open_failed",
                         "config_ftp_http_dlg", "save_http_config_to_xml",
                         "file_opened", "false");
            return false;
        }
        
        QTextStream out(&file);
        out.setCodec("UTF-8");
        doc.save(out, 4);
        file.close();
        
        append_log("HTTP configuration saved to XML successfully");
        log_test_step("save_http_xml_config", 6, 3, "save_successful",
                     "config_ftp_http_dlg", "save_http_config_to_xml",
                     "save_result", "success");
        return true;
        
    } catch (const std::exception& e) {
        append_log(QString("Error saving HTTP config: %1").arg(e.what()));
        log_test_step("save_http_xml_config", 6, 4, "save_failed",
                     "config_ftp_http_dlg", "save_http_config_to_xml",
                     "error", QString(e.what()));
        return false;
    }
}

// Configuration validation methods
bool config_ftp_http_dlg::validate_ftp_config()
{
    log_test_step("validate_ftp_config", 5, 1, "start_validation",
                 "config_ftp_http_dlg", "validate_ftp_config",
                 "step", "1/5");
    
    if (m_ftpConfig.server.isEmpty()) {
        append_log("FTP server cannot be empty");
        log_test_step("validate_ftp_config", 5, 2, "server_validation",
                     "config_ftp_http_dlg", "validate_ftp_config",
                     "server_valid", "false");
        return false;
    }
    
    bool portOk;
    int port = m_ftpConfig.port.toInt(&portOk);
    if (!portOk || port <= 0 || port > 65535) {
        append_log("FTP port must be a valid number between 1 and 65535");
        log_test_step("validate_ftp_config", 5, 3, "port_validation",
                     "config_ftp_http_dlg", "validate_ftp_config",
                     "port_valid", "false");
        return false;
    }
    
    if (m_ftpConfig.user.isEmpty()) {
        append_log("FTP user cannot be empty");
        log_test_step("validate_ftp_config", 5, 4, "user_validation",
                     "config_ftp_http_dlg", "validate_ftp_config",
                     "user_valid", "false");
        return false;
    }
    
    // Additional validations can be added here
    
    log_test_step("validate_ftp_config", 5, 5, "validation_complete",
                 "config_ftp_http_dlg", "validate_ftp_config",
                 "validation_result", "success");
    return true;
}

bool config_ftp_http_dlg::validate_http_config()
{
    log_test_step("validate_http_config", 5, 1, "start_validation",
                 "config_ftp_http_dlg", "validate_http_config",
                 "step", "1/5");
    
    if (m_httpConfig.dbHost.isEmpty()) {
        append_log("HTTP database host cannot be empty");
        log_test_step("validate_http_config", 5, 2, "db_host_validation",
                     "config_ftp_http_dlg", "validate_http_config",
                     "db_host_valid", "false");
        return false;
    }
    
    bool portOk;
    int port = m_httpConfig.dbPort.toInt(&portOk);
    if (!portOk || port <= 0 || port > 65535) {
        append_log("HTTP database port must be a valid number between 1 and 65535");
        log_test_step("validate_http_config", 5, 3, "db_port_validation",
                     "config_ftp_http_dlg", "validate_http_config",
                     "db_port_valid", "false");
        return false;
    }
    
    if (m_httpConfig.dbUser.isEmpty()) {
        append_log("HTTP database user cannot be empty");
        log_test_step("validate_http_config", 5, 4, "db_user_validation",
                     "config_ftp_http_dlg", "validate_http_config",
                     "db_user_valid", "false");
        return false;
    }
    
    // Additional validations can be added here
    
    log_test_step("validate_http_config", 5, 5, "validation_complete",
                 "config_ftp_http_dlg", "validate_http_config",
                 "validation_result", "success");
    return true;
}



void config_ftp_http_dlg::load_config()
{
    log_test_step("load_json_config", 5, 1, "start_loading",
                 "config_ftp_http_dlg", "load_config",
                 "config_path", m_jsonConfigPath);
    
    QFile file(m_jsonConfigPath);
    if (!file.exists()) {
        append_log("JSON config file does not exist, using default values");
        log_test_step("load_json_config", 5, 2, "file_not_found",
                     "config_ftp_http_dlg", "load_config",
                     "file_exists", "false");
        return;
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        append_log("Failed to open JSON config file for reading");
        log_test_step("load_json_config", 5, 2, "file_open_failed",
                     "config_ftp_http_dlg", "load_config",
                     "file_opened", "false");
        return;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        append_log("Failed to parse JSON config file");
        log_test_step("load_json_config", 5, 3, "json_parse_failed",
                     "config_ftp_http_dlg", "load_config",
                     "parse_result", "failed");
        return;
    }
    
    QJsonObject config = doc.object();
    
    // Load FTP configuration from JSON
    if (config.contains("ftp_server")) m_ftpConfig.server = config["ftp_server"].toString();
    if (config.contains("ftp_port")) m_ftpConfig.port = config["ftp_port"].toString();
    if (config.contains("ftp_user")) m_ftpConfig.user = config["ftp_user"].toString();
    if (config.contains("ftp_password")) m_ftpConfig.password = config["ftp_password"].toString();
    if (config.contains("ftp_filePrefix")) m_ftpConfig.filePrefix = config["ftp_filePrefix"].toString();
    if (config.contains("ftp_fileSuffix")) m_ftpConfig.fileSuffix = config["ftp_fileSuffix"].toString();
    if (config.contains("ftp_downloadDir")) m_ftpConfig.downloadDir = config["ftp_downloadDir"].toString();
    if (config.contains("ftp_scanHour")) m_ftpConfig.scanHour = config["ftp_scanHour"].toString();
    if (config.contains("ftp_scanMinute")) m_ftpConfig.scanMinute = config["ftp_scanMinute"].toString();
    
    // Load HTTP configuration from JSON
    if (config.contains("http_dbHost")) m_httpConfig.dbHost = config["http_dbHost"].toString();
    if (config.contains("http_dbPort")) m_httpConfig.dbPort = config["http_dbPort"].toString();
    if (config.contains("http_dbUser")) m_httpConfig.dbUser = config["http_dbUser"].toString();
    if (config.contains("http_dbPassword")) m_httpConfig.dbPassword = config["http_dbPassword"].toString();
    if (config.contains("http_dbName")) m_httpConfig.dbName = config["http_dbName"].toString();
    if (config.contains("http_dbConnName")) m_httpConfig.dbConnName = config["http_dbConnName"].toString();
    if (config.contains("http_freq")) m_httpConfig.freq = config["http_freq"].toString();
    if (config.contains("http_storeq")) m_httpConfig.storeq = config["http_storeq"].toString();
    if (config.contains("http_urlNbqzts")) m_httpConfig.urlNbqzts = config["http_urlNbqzts"].toString();
    if (config.contains("http_urlWeathers")) m_httpConfig.urlWeathers = config["http_urlWeathers"].toString();
    if (config.contains("http_urlPowers")) m_httpConfig.urlPowers = config["http_urlPowers"].toString();
    if (config.contains("http_urlKjrls")) m_httpConfig.urlKjrls = config["http_urlKjrls"].toString();
    if (config.contains("http_stationIds")) m_httpConfig.stationIds = config["http_stationIds"].toString();
    if (config.contains("http_measureNbqzts")) m_httpConfig.measureNbqzts = config["http_measureNbqzts"].toString();
    if (config.contains("http_measureWeathers")) m_httpConfig.measureWeathers = config["http_measureWeathers"].toString();
    if (config.contains("http_measurePowers")) m_httpConfig.measurePowers = config["http_measurePowers"].toString();
    if (config.contains("http_measureKjrls")) m_httpConfig.measureKjrls = config["http_measureKjrls"].toString();
    
    append_log("Configuration loaded from JSON successfully");
    log_test_step("load_json_config", 5, 4, "load_successful",
                 "config_ftp_http_dlg", "load_config",
                 "load_result", "success");
}

void config_ftp_http_dlg::save_config()
{
    log_test_step("save_json_config", 5, 1, "start_saving",
                 "config_ftp_http_dlg", "save_config",
                 "config_path", m_jsonConfigPath);
    
    QJsonObject config;
    
    // Save FTP configuration
    config["ftp_server"] = m_ftpConfig.server;
    config["ftp_port"] = m_ftpConfig.port;
    config["ftp_user"] = m_ftpConfig.user;
    config["ftp_password"] = m_ftpConfig.password;
    config["ftp_filePrefix"] = m_ftpConfig.filePrefix;
    config["ftp_fileSuffix"] = m_ftpConfig.fileSuffix;
    config["ftp_downloadDir"] = m_ftpConfig.downloadDir;
    config["ftp_scanHour"] = m_ftpConfig.scanHour;
    config["ftp_scanMinute"] = m_ftpConfig.scanMinute;
    
    // Save HTTP configuration
    config["http_dbHost"] = m_httpConfig.dbHost;
    config["http_dbPort"] = m_httpConfig.dbPort;
    config["http_dbUser"] = m_httpConfig.dbUser;
    config["http_dbPassword"] = m_httpConfig.dbPassword;
    config["http_dbName"] = m_httpConfig.dbName;
    config["http_dbConnName"] = m_httpConfig.dbConnName;
    config["http_freq"] = m_httpConfig.freq;
    config["http_storeq"] = m_httpConfig.storeq;
    config["http_urlNbqzts"] = m_httpConfig.urlNbqzts;
    config["http_urlWeathers"] = m_httpConfig.urlWeathers;
    config["http_urlPowers"] = m_httpConfig.urlPowers;
    config["http_urlKjrls"] = m_httpConfig.urlKjrls;
    config["http_stationIds"] = m_httpConfig.stationIds;
    config["http_measureNbqzts"] = m_httpConfig.measureNbqzts;
    config["http_measureWeathers"] = m_httpConfig.measureWeathers;
    config["http_measurePowers"] = m_httpConfig.measurePowers;
    config["http_measureKjrls"] = m_httpConfig.measureKjrls;
    
    // Save to file
    QFile file(m_jsonConfigPath);
    if (!file.open(QIODevice::WriteOnly)) {
        append_log("Failed to open JSON config file for writing");
        log_test_step("save_json_config", 5, 2, "file_open_failed",
                     "config_ftp_http_dlg", "save_config",
                     "file_opened", "false");
        return;
    }
    
    QJsonDocument doc(config);
    file.write(doc.toJson());
    file.close();
    
    // Also save to XML files
    save_ftp_config_to_xml(m_ftpConfigPath);
    save_http_config_to_xml(m_httpConfigPath);
    
    append_log("Configuration saved successfully to JSON and XML files");
    log_test_step("save_json_config", 5, 3, "save_successful",
                 "config_ftp_http_dlg", "save_config",
                 "save_result", "success");
}

void config_ftp_http_dlg::update_member_variables()
{
    // FTP configuration
    m_ftpConfig.server = m_ui->ftp_server_edit->text();
    m_ftpConfig.port = m_ui->ftp_port_edit->text();
    m_ftpConfig.user = m_ui->ftp_user_edit->text();
    m_ftpConfig.password = m_ui->ftp_password_edit->text();
    m_ftpConfig.filePrefix = m_ui->ftp_filePrefix_edit->text();
    m_ftpConfig.fileSuffix = m_ui->ftp_fileSuffix_edit->text();
    m_ftpConfig.downloadDir = m_ui->ftp_downloadDir_edit->text();
    m_ftpConfig.scanHour = m_ui->ftp_scanHour_edit->text();
    m_ftpConfig.scanMinute = m_ui->ftp_scanMinute_edit->text();
    
    // HTTP configuration
    m_httpConfig.dbHost = m_ui->http_dbHost_edit->text();
    m_httpConfig.dbPort = m_ui->http_dbPort_edit->text();
    m_httpConfig.dbUser = m_ui->http_dbUser_edit->text();
    m_httpConfig.dbPassword = m_ui->http_dbPassword_edit->text();
    m_httpConfig.dbName = m_ui->http_dbName_edit->text();
    m_httpConfig.dbConnName = m_ui->http_dbConnName_edit->text();
    m_httpConfig.freq = m_ui->http_freq_edit->text();
    m_httpConfig.storeq = m_ui->http_storeq_edit->text();
    m_httpConfig.urlNbqzts = m_ui->http_urlNbqzts_edit->text();
    m_httpConfig.urlWeathers = m_ui->http_urlWeathers_edit->text();
    m_httpConfig.urlPowers = m_ui->http_urlPowers_edit->text();
    m_httpConfig.urlKjrls = m_ui->http_urlKjrls_edit->text();
    m_httpConfig.stationIds = m_ui->http_stationIds_edit->text();
    m_httpConfig.measureNbqzts = m_ui->http_measureNbqzts_edit->text();
    m_httpConfig.measureWeathers = m_ui->http_measureWeathers_edit->text();
    m_httpConfig.measurePowers = m_ui->http_measurePowers_edit->text();
    m_httpConfig.measureKjrls = m_ui->http_measureKjrls_edit->text();
}

void config_ftp_http_dlg::update_ui_from_config()
{
    // Update FTP UI
    m_ui->ftp_server_edit->setText(m_ftpConfig.server);
    m_ui->ftp_port_edit->setText(m_ftpConfig.port);
    m_ui->ftp_user_edit->setText(m_ftpConfig.user);
    m_ui->ftp_password_edit->setText(m_ftpConfig.password);
    m_ui->ftp_filePrefix_edit->setText(m_ftpConfig.filePrefix);
    m_ui->ftp_fileSuffix_edit->setText(m_ftpConfig.fileSuffix);
    m_ui->ftp_downloadDir_edit->setText(m_ftpConfig.downloadDir);
    m_ui->ftp_scanHour_edit->setText(m_ftpConfig.scanHour);
    m_ui->ftp_scanMinute_edit->setText(m_ftpConfig.scanMinute);
    
    // Update HTTP UI
    m_ui->http_dbHost_edit->setText(m_httpConfig.dbHost);
    m_ui->http_dbPort_edit->setText(m_httpConfig.dbPort);
    m_ui->http_dbUser_edit->setText(m_httpConfig.dbUser);
    m_ui->http_dbPassword_edit->setText(m_httpConfig.dbPassword);
    m_ui->http_dbName_edit->setText(m_httpConfig.dbName);
    m_ui->http_dbConnName_edit->setText(m_httpConfig.dbConnName);
    m_ui->http_freq_edit->setText(m_httpConfig.freq);
    m_ui->http_storeq_edit->setText(m_httpConfig.storeq);
    m_ui->http_urlNbqzts_edit->setText(m_httpConfig.urlNbqzts);
    m_ui->http_urlWeathers_edit->setText(m_httpConfig.urlWeathers);
    m_ui->http_urlPowers_edit->setText(m_httpConfig.urlPowers);
    m_ui->http_urlKjrls_edit->setText(m_httpConfig.urlKjrls);
    m_ui->http_stationIds_edit->setText(m_httpConfig.stationIds);
    m_ui->http_measureNbqzts_edit->setText(m_httpConfig.measureNbqzts);
    m_ui->http_measureWeathers_edit->setText(m_httpConfig.measureWeathers);
    m_ui->http_measurePowers_edit->setText(m_httpConfig.measurePowers);
    m_ui->http_measureKjrls_edit->setText(m_httpConfig.measureKjrls);
}

void config_ftp_http_dlg::reset_to_defaults()
{
    // Reset FTP configuration to defaults
    m_ftpConfig = FTPConfig();
    
    // Reset HTTP configuration to defaults
    m_httpConfig = HTTPConfig();
    
    // Update UI
    update_ui_from_config();
    
    append_log("Configuration reset to default values");
}

void config_ftp_http_dlg::auto_save_config()
{
    if (m_autoSaveTimer) {
        m_autoSaveTimer->start(2000); // Auto-save after 2 seconds of inactivity
    }
}

void config_ftp_http_dlg::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp).arg(message));
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "config_ftp_http_dlg", "log_message", "message", message);
    }
}

void config_ftp_http_dlg::log_test_step(const QString& test_name, int total_steps, int current_step, 
                                       const QString& step_name, const QString& class_name,
                                       const QString& function_name, const QString& variable_name,
                                       const QString& variable_value)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString log_message = QString("%1;%2--;total_steps-%3---current_step-%4---;%5---;%6---;%7---;%8---;%9---")
        .arg(timestamp)
        .arg(test_name)
        .arg(total_steps)
        .arg(current_step)
        .arg(step_name)
        .arg(class_name)
        .arg(function_name)
        .arg(variable_name)
        .arg(variable_value);
    
    append_log(log_message);
    
    // Use Logger class to record
    if (m_logger) {
        m_logger->log(Logger::INFO, function_name, class_name, step_name, variable_name, variable_value);
    }
}

QString config_ftp_http_dlg::get_config_file_path(const QString& configType)
{
    if (configType == "ftp") return m_ftpConfigPath;
    if (configType == "http") return m_httpConfigPath;
    if (configType == "json") return m_jsonConfigPath;
    return "";
}

// Public methods implementation
void config_ftp_http_dlg::setFTPConfig(const FTPConfig& config)
{
    m_ftpConfig = config;
    update_ui_from_config();
}

void config_ftp_http_dlg::setHTTPConfig(const HTTPConfig& config)
{
    m_httpConfig = config;
    update_ui_from_config();
}
