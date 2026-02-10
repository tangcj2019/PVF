
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "include/debug_steps_dlg.h"
#include "include/load_forecast_weather_dlg.h"
#include "include/load_measure_data_dlg.h"
#include "include/calc_used_weather_dlg.h"
#include "include/calc_preliminary_power_dlg.h"
#include "include/calc_evaluation_weather_dlg.h"
#include "include/calc_evaluation_power_dlg.h"
#include "include/calc_evaluate_dlg.h"
#include "include/dispatch_upload_dlg.h"
#include "include/config_sys_dlg.h"
#include "include/config_calc_paras_dlg.h"
#include "include/check_hisdbtables_dlg.h"  // 添加头文件包含
#include "include/check_hisdbtables_dlg.h"
#include "include/pvfsim_configandexe_dlg.h"
#include "include/pvfsim_resultandmng_dlg.h"
#include "include/pvfsim_attrandcompare_dlg.h"
#include "include/config_ftp_http_dlg.h"
#include "include/config_scheduler_dlg.h"

#include "db_manager.h"
#include "db_mysql_mng.h"

// 完整的日志方法实现
void MainWindow::log_to_file(Logger::LogType type, const QString& function, 
                            const QString& className, const QString& step, 
                            const QString& variableName, const QString& variableValue)
{
    if (m_logger) {
        m_logger->log(type, function, className, step, variableName, variableValue);
    }
}

void MainWindow::log_info(const QString& step, const QString& variableName, const QString& variableValue)
{
    log_to_file(Logger::INFO, __FUNCTION__, "MainWindow", step, variableName, variableValue);
}

void MainWindow::log_error(const QString& step, const QString& variableName, const QString& variableValue)
{
    log_to_file(Logger::ERROR, __FUNCTION__, "MainWindow", step, variableName, variableValue);
}

void MainWindow::log_warning(const QString& step, const QString& variableName, const QString& variableValue)
{
    log_to_file(Logger::WARNING, __FUNCTION__, "MainWindow", step, variableName, variableValue);
}

//2.构造函数和析构函数

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_ui(new Ui::MainWindow)
    , m_dbManager(std::make_unique<db_mysql_mng>())
    , m_logger(Logger::getInstance())
    , m_isShuttingDown(false)
{
    m_ui->setupUi(this);
    
    // 使用完整的6参数日志调用
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_mainwindow_construction", "step", "1/8");
    }
    
    // 为数据库管理器设置日志
    if (m_dbManager && m_logger) {
        m_dbManager->setLogger(m_logger);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "logger_injected_to_db_manager", "step", "2/8");
        }
    }
    
    setup_ui();
    setup_connections();
    setup_database_connections();
    initializeDatabase();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_mainwindow_construction", "step", "8/8");
    }
}
//2.构造函数和析构函数

MainWindow::~MainWindow()
{
    m_isShuttingDown = true;
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_mainwindow_destruction", "step", "1/6");
    }
    
    append_log("Application shutdown started...");
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "cleanup_open_dialogs", "step", "2/6");
    }
    for (QWidget* dialog : m_openDialogs) {
        if (dialog) {
            dialog->close();
            dialog->deleteLater();
        }
    }
    m_openDialogs.clear();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "close_database_connections", "step", "3/6");
    }
    if (m_dbManager) {
        m_dbManager->cleanupAllConnections();
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "database_connections_cleaned", "step", "4/6");
        }
    }
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "cleanup_ui_components", "step", "5/6");
    }
    delete m_ui;
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_mainwindow_destruction", "step", "6/6");
    }
}

//3.事件处理和清理方法
void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_isShuttingDown) {
        event->accept();
        return;
    }
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "application_close_event", "step", "1/3");
    }
    
    append_log("Application close event received");
    
    cleanup_resources();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "application_close_complete", "step", "3/3");
    }
    
    event->accept();
}

void MainWindow::shutdownApplication()
{
    if (m_isShuttingDown) return;
    
    m_isShuttingDown = true;
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_application_shutdown", "step", "1/4");
    }
    
    cleanup_resources();
    
    Logger::destroyInstance();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "logger_destroyed", "step", "2/4");
    }
    
    close();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "application_shutdown_complete", "step", "4/4");
    }
}

void MainWindow::cleanup_resources()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_resource_cleanup", "step", "1/3");
    }
    
    for (QWidget* dialog : m_openDialogs) {
        if (dialog && dialog->isVisible()) {
            dialog->close();
        }
    }
    m_openDialogs.clear();
    
    if (m_dbManager) {
        m_dbManager->cleanupAllConnections();
    }
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_resource_cleanup", "step", "3/3");
    }
}

//4.初始化方法
void MainWindow::initializeDatabase()
{
    append_log("Initializing database...");
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_database_initialization", "step", "1/5");
    }
    
    if (!m_dbManager) {
        append_log("Database manager is null!");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "MainWindow", "check_database_manager", "m_dbManager", "null");
        }
        return;
    }
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "load_system_config", "step", "2/5");
    }
    loadSystemConfig();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "load_global_database_config", "step", "3/5");
    }
    db_config globalConfig = db_manager::loadGlobalConfig();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "apply_database_config", "step", "4/5");
    }
    m_dbManager->setConfig(globalConfig);
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "connect_database", "step", "5/5");
    }
    if (m_dbManager->connectDB()) {
        append_log("Database connected successfully on startup");
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "database_connection_result", "status", "success");
        }
    } else {
        append_log("Database connection failed on startup - please check configuration");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "MainWindow", "database_connection_result", "status", "failed");
        }
    }
}
db_config MainWindow::getGlobalDatabaseConfig() const
{
    if (m_dbManager) {
        return m_dbManager->getConfig();
    }
    return db_manager::loadGlobalConfig(); // 回退到加载配置文件
}


void MainWindow::loadSystemConfig()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "load_system_config_file", "config_file", "config_sys_dlg.json");
    }
    
    QString configPath = "D:/QtPrj/debugpvf_tool/config/config_sys_dlg.json";
    QFile file(configPath);
    
    if (!file.exists()) {
        if (m_logger) {
            m_logger->log(Logger::WARNING, __FUNCTION__, "MainWindow", "config_file_not_exists", "configPath", configPath);
        }
        return;
    }
    
    if (file.open(QIODevice::ReadOnly)) {
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        file.close();
        
        if (!doc.isNull() && doc.isObject()) {
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "parse_system_config", "status", "success");
            }
        } else {
            if (m_logger) {
                m_logger->log(Logger::ERROR, __FUNCTION__, "MainWindow", "parse_system_config", "status", "failed");
            }
        }
    } else {
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "MainWindow", "open_config_file", "status", "failed");
        }
    }
}

void MainWindow::setup_ui()
{
    if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_ui_setup", "step", "1/3");
        }

        setMinimumSize(1200, 900);
        setWindowTitle("debugpvf_tool");

        // Set splitter sizes (1:3 ratio)
        QList<int> sizes;
        sizes << width() / 4 << width() * 3 / 4;
        m_ui->splitter->setSizes(sizes);

        // Make tree widget expand to fill entire left area
        m_ui->verticalLayout->setContentsMargins(0, 0, 0, 0);
        m_ui->verticalLayout->setSpacing(0);

        // Remove spacer to allow tree widget to expand fully
        QLayoutItem* spacer = m_ui->verticalLayout->takeAt(2); // Remove the vertical spacer
        if (spacer) {
            delete spacer;
        }

        // Set tree widget size policy to expand
        m_ui->nav_tree->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        // Initialize navigation tree
        initialize_navigation_tree();

        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_ui_setup", "step", "3/3");
        }
        append_log("Main window UI setup completed");
}
void MainWindow::initialize_navigation_tree()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "initialize_navigation_tree", "step", "1/1");
    }
    
    // Clear existing items
    m_ui->nav_tree->clear();
    
    // Debug Steps Section
    QTreeWidgetItem *debugStepsRoot = new QTreeWidgetItem(m_ui->nav_tree);
    debugStepsRoot->setText(0, "🔧 调试步骤");
    debugStepsRoot->setExpanded(true);
    
    QTreeWidgetItem *debugStepsItems[] = {
        new QTreeWidgetItem(debugStepsRoot), // 1. Debug Steps Interface
        new QTreeWidgetItem(debugStepsRoot), // 2. FTP Download Forecast Weather
        new QTreeWidgetItem(debugStepsRoot), // 3. HTTP Get Measure Data
        new QTreeWidgetItem(debugStepsRoot), // 4. Calculation Parameters Config
        new QTreeWidgetItem(debugStepsRoot), // 5. Calculate Used Weather
        new QTreeWidgetItem(debugStepsRoot), // 6. Calculate Preliminary Power
        new QTreeWidgetItem(debugStepsRoot), // 7. Calculate Evaluation Weather
        new QTreeWidgetItem(debugStepsRoot), // 8. Calculate Evaluation Power
        new QTreeWidgetItem(debugStepsRoot), // 9. Calculate Evaluation Metrics
        new QTreeWidgetItem(debugStepsRoot)  // 10. Dispatch Upload Config
    };
    
   QString debugStepNames[] = {
        "1. 🚀 调试步骤界面",
        "2. 🌤️ FTP下载预测气象文件和写入数据表", 
        "3. 📊 HTTP获取实采数据和处理数据表",
        "4. 🔧 计算参数配置界面",
        "5. 🌡️ 计算-预测气象-可用气象数据",
        "6. ⚡ 计算-可用气象-初步功率数据",
        "7. 📈 计算-评估气象和写入数据表",
        "8. 📊 计算-评估功率和处理数据表",
        "9. 🎯 计算-评估指标调试界面",
         "10.📤调度上传配置和调试界面"
    };
   /* QString debugStepNames[] = {
        "1. 🚀 Debug Steps",
        "2. 🌤️ FTP Weather Download",
        "3. 📊 HTTP Measure Data",
        "4. 🔧 Calc Parameters Config",
        "5. 🌡️ Calc - Forecast Weather",
        "6. ⚡ Calc - Preliminary Power",
        "7. 📈 Calc - Eval Weather",
        "8. 📊 Calc - Eval Power",
        "9. 🎯 Calc - Eval Metrics",
        "10. 📤 Dispatch Upload"
    };*/
    for (int i = 0; i < 10; ++i) {
        debugStepsItems[i]->setText(0, debugStepNames[i]);
        debugStepsItems[i]->setData(0, Qt::UserRole, i + 1); // Store item ID
    }
    
    // Simulation Platform Section
    QTreeWidgetItem *simulationRoot = new QTreeWidgetItem(m_ui->nav_tree);
    simulationRoot->setText(0, "🖥️ 仿真平台");
    simulationRoot->setExpanded(true);
    
    QTreeWidgetItem *simulationItems[] = {
        new QTreeWidgetItem(simulationRoot), // 1. Simulation Config and Execute
        new QTreeWidgetItem(simulationRoot), // 2. Simulation Result and Management  
        new QTreeWidgetItem(simulationRoot),  // 3. Simulation Attribution and Compare
        new QTreeWidgetItem(simulationRoot)
    };
    QString simulationNames[] = {
                "1. ⚙️ 仿真平台配置与执行",
                "2. 📋 仿真平台结果与管理",
                "3. 🔍 仿真平台归因与对比",
                "4. 🗃️ 仿真平台数据库表检查"  // 新增菜单项名称
            };
   /* QString simulationNames[] = {
        "1. ⚙️ Sim Config & Execute",
        "2. 📋 Sim Results & Manage",
        "3. 🔍 Sim Attribution & Compare"
    };*/

    for (int i = 0; i < 4; ++i) {
        simulationItems[i]->setText(0, simulationNames[i]);
        simulationItems[i]->setData(0, Qt::UserRole, i + 11); // Store item ID
    }

    // System Configuration Section

    QTreeWidgetItem *systemRoot = new QTreeWidgetItem(m_ui->nav_tree);
        systemRoot->setText(0, "⚙️ 系统配置与工具");
        systemRoot->setExpanded(true);

        // 创建系统配置子菜单项
           QTreeWidgetItem *systemItems[] = {
               new QTreeWidgetItem(systemRoot), // 1. 系统配置 (itemId: 15)
               new QTreeWidgetItem(systemRoot), // 2. FTP/HTTP配置 (itemId: 16)
               new QTreeWidgetItem(systemRoot)  // 3. 流程调度配置 (itemId: 17)
           };

           QString systemNames[] = {
               "1. ⚙️ 系统配置",
               "2. 📡 FTP/HTTP配置",
               "3. ⏰ 流程调度配置"
           };
           for (int i = 0; i < 3; ++i) {
                   systemItems[i]->setText(0, systemNames[i]);
                   systemItems[i]->setData(0, Qt::UserRole, i + 15); // Store item ID starting from 15
               }



  /*  QTreeWidgetItem *systemRoot = new QTreeWidgetItem(m_ui->nav_tree);
    systemRoot->setText(0, "⚙️ System & Tools");
    systemRoot->setExpanded(true);

    QTreeWidgetItem *systemItem = new QTreeWidgetItem(systemRoot);
    systemItem->setText(0, "1. ⚙️ System Config");*/
    
    append_log("Navigation tree initialized");
}

// 添加新的对话框创建方法实现
void MainWindow::create_check_hisdbtables_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_check_hisdbtables_dialog", "step", "1/1");
    }
    auto dialog = new check_hisdbtables_dlg(this);
    show_dialog(dialog);
}
void MainWindow::setup_connections()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_connection_setup", "step", "1/2");
    }
    
    // Connect tree widget signals
    connect(m_ui->nav_tree, &QTreeWidget::itemClicked, this, &MainWindow::on_nav_tree_itemClicked);
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_connection_setup", "step", "2/2");
    }
}

void MainWindow::setup_database_connections()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_database_connection_setup", "step", "1/3");
    }
 
    if (!m_dbManager) {
        append_log("Database manager is null, cannot setup connections");
        if (m_logger) {
            m_logger->log(Logger::ERROR, __FUNCTION__, "MainWindow", "check_database_manager", "m_dbManager", "null");
        }
        return;
    }
    
    connect(m_dbManager.get(), &db_mysql_mng::globalDatabaseConfigChanged, 
            this, &MainWindow::on_database_config_changed);
    connect(m_dbManager.get(), &db_mysql_mng::errorOccurred, 
            this, &MainWindow::on_database_error);
   /* connect(m_dbManager.get(), &db_mysql_mng::connectionStatusChanged,
            this, &MainWindow::on_database_connection_changed);
    connect(m_dbManager.get(), &db_mysql_mng::autoRunStatusChanged,
            this, &MainWindow::on_auto_run_status_changed);*/
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_database_connection_setup", "step", "3/3");
    }
    append_log("Database signal connections established");
}
// Tree navigation handler
void MainWindow::on_nav_tree_itemClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);
    
    if (!item || item->childCount() > 0) {
        // Clicked on a parent item (first level), do nothing or toggle expansion
        return;
    }
    
    int itemId = item->data(0, Qt::UserRole).toInt();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "tree_item_clicked", "item_id", QString::number(itemId));
    }
    
    switch (itemId) {
    case 1: create_debug_steps_dialog(); break;
    case 2: create_forecast_weather_dialog(); break;
    case 3: create_measure_data_dialog(); break;
    case 4: create_calc_paras_dialog(); break;
    case 5: create_used_weather_dialog(); break;
    case 6: create_preliminary_power_dialog(); break;
    case 7: create_evaluation_weather_dialog(); break;
    case 8: create_evaluation_power_dialog(); break;
    case 9: create_evaluate_dialog(); break;
    case 10: create_dispatch_upload_dialog(); break;
    case 11: create_pvfsim_configandexe_dialog(); break;
    case 12: create_pvfsim_resultandmng_dialog(); break;
    case 13: create_pvfsim_attrandcompare_dialog(); break;
    case 14: create_check_hisdbtables_dialog(); break;  // 添加新菜单项的处理
    case 15: create_config_sys_dialog(); break;  // 注意：这里需要调整原来的case 14为case 15
    case 16: create_config_ftp_http_dialog(); break;
    case 17: create_config_scheduler_dialog(); break;
    default:
        if (m_logger) {
            m_logger->log(Logger::WARNING, __FUNCTION__, "MainWindow", "unknown_tree_item", "item_id", QString::number(itemId));
        }
        break;
    }
}
void MainWindow::create_config_ftp_http_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_config_ftp_http_dialog", "step", "1/1");
    }
    auto dialog = new config_ftp_http_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_config_scheduler_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_config_scheduler_dialog", "step", "1/1");
    }
    auto dialog = new config_scheduler_dlg(this);
    show_dialog(dialog);
}

//5.数据库事件处理和对话框管理
void MainWindow::on_database_config_changed(const db_config &newConfig)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "handle_database_config_change", "step", "1/2");
    }
    append_log("Global database configuration changed");
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "update_all_dialogs_config", "step", "2/2");
    }
    update_all_dialogs_database_config(newConfig);
}

void MainWindow::on_database_error(const QString &error)
{
    if (m_logger) {
        m_logger->log(Logger::ERROR, __FUNCTION__, "MainWindow", "handle_database_error", "error_message", error);
    }
    append_log(QString("Database error: %1").arg(error));
    m_ui->statusBar->showMessage(QString("Database error: %1").arg(error), 5000);
}

void MainWindow::on_database_connection_changed(bool connected, db_manager::ConnectionType type)
{
    QString connType = (type == db_manager::PersistentConnection) ? "Persistent" : "Temporary";
    QString status = connected ? "connected" : "disconnected";
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "handle_connection_status_change", "connection_type", connType);
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "update_connection_status", "status", status);
    }
    
    append_log(QString("Database %1 connection %2").arg(connType).arg(status));
    
    if (connected) {
        m_ui->statusBar->showMessage(QString("Database %1 connected").arg(connType), 3000);
    } else {
        m_ui->statusBar->showMessage(QString("Database %1 disconnected").arg(connType), 3000);
    }
}

void MainWindow::on_auto_run_status_changed(bool running, const QString& moduleName)
{
    QString status = running ? "started" : "stopped";
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "handle_auto_run_status_change", "module_name", moduleName);
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "update_auto_run_status", "status", status);
    }
    
    append_log(QString("Auto run %1 in %2").arg(status).arg(moduleName));
    
    if (running) {
        m_ui->statusBar->showMessage(QString("Auto run active in %1").arg(moduleName));
    } else {
        m_ui->statusBar->showMessage("Auto run stopped");
    }
}

/*void MainWindow::show_dialog(QWidget *dialog)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_show_dialog", "dialog_type", dialog->metaObject()->className());
    }
    
    QLayoutItem *child;
    while ((child = m_ui->verticalLayout_2->takeAt(0)) != nullptr)
    {
        if (child->widget()) {
            if (child->widget() != m_ui->log_textedit) {
                m_openDialogs.removeAll(child->widget());
                child->widget()->deleteLater();
            }
        }
        delete child;
    }

 //   m_ui->verticalLayout_2->addWidget(m_ui->log_textedit);

    // 只注入数据库管理器
    if (auto dbDialog = dynamic_cast<DatabaseConfigInterface*>(dialog))
    {
        dbDialog->setDatabaseManager(m_dbManager);
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "inject_database_manager", "dialog", dialog->metaObject()->className());
        }
        append_log(QString("Injected database manager to: %1").arg(dialog->metaObject()->className()));
    }

    m_ui->verticalLayout_2->insertWidget(0, dialog);
    m_openDialogs.append(dialog);
    dialog->show();
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_show_dialog", "dialog", dialog->metaObject()->className());
    }
    append_log(QString("Dialog opened: %1").arg(dialog->metaObject()->className()));
}*/
void MainWindow::show_dialog(QWidget *dialog)
{

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_show_dialog", "dialog_type", dialog->metaObject()->className());
    }

    // 安全地关闭和清理当前活动的对话框
    if (!m_openDialogs.isEmpty())
    {
        QWidget* currentDialog = m_openDialogs.last();
        if (currentDialog && currentDialog != dialog)
        {
            if (m_logger)
            {
                m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "close_current_dialog", "dialog", currentDialog->metaObject()->className());
            }

            // 安全停止对话框的活动操作
            stop_dialog_operations(currentDialog);

            // 从布局中移除但不立即删除
            m_ui->verticalLayout_2->removeWidget(currentDialog);

            // 隐藏对话框
            currentDialog->hide();

            append_log(QString("Dialog hidden: %1").arg(currentDialog->metaObject()->className()));
        }
    }

    // 只注入数据库管理器
    if (auto dbDialog = dynamic_cast<DatabaseConfigInterface*>(dialog))
    {
        dbDialog->setDatabaseManager(m_dbManager);
        if (m_logger)
        {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "inject_database_manager", "dialog", dialog->metaObject()->className());
        }
        append_log(QString("Injected database manager to: %1").arg(dialog->metaObject()->className()));
    }



    // 添加新对话框到布局
    m_ui->verticalLayout_2->insertWidget(0, dialog);

    // 更新对话框列表 - 移除重复的（如果有）
    m_openDialogs.removeAll(dialog);
    m_openDialogs.append(dialog);
    dialog->show();

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_show_dialog", "dialog", dialog->metaObject()->className());
    }
    append_log(QString("Dialog opened: %1").arg(dialog->metaObject()->className()));
}



void MainWindow::stop_dialog_operations(QWidget* dialog)
{
    if (!dialog) return;

    QString dialogName = dialog->metaObject()->className();

    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_dialog_operations", "dialog_type", dialogName);
    }

    // 根据对话框类型停止相应的操作
    if (auto measureDialog = qobject_cast<load_measure_data_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_measure_dialog_operations", "dialog", "load_measure_data_dlg");
        }
        // 停止自动运行

        // 清理数据库连接
        measureDialog->cleanupDatabaseConnection();
    }
    else if (auto forecastDialog = qobject_cast<load_forecast_weather_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_forecast_dialog_operations", "dialog", "load_forecast_weather_dlg");
        }
        // 停止预测天气对话框的操作
        // 如果有自动运行或定时器，在这里停止
        append_log("Stopped operations in load_forecast_weather_dlg");
    }
    else if (auto usedWeatherDialog = qobject_cast<calc_used_weather_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_used_weather_operations", "dialog", "calc_used_weather_dlg");
        }
        // 停止使用的天气数据计算操作
        append_log("Stopped operations in calc_used_weather_dlg");
    }
    else if (auto preliminaryPowerDialog = qobject_cast<calc_preliminary_power_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_preliminary_power_operations", "dialog", "calc_preliminary_power_dlg");
        }
        // 停止初步功率计算操作
        append_log("Stopped operations in calc_preliminary_power_dlg");
    }
    else if (auto evaluationWeatherDialog = qobject_cast<calc_evaluation_weather_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_evaluation_weather_operations", "dialog", "calc_evaluation_weather_dlg");
        }
        // 停止评估天气数据操作
        append_log("Stopped operations in calc_evaluation_weather_dlg");
    }
    else if (auto evaluationPowerDialog = qobject_cast<calc_evaluation_power_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_evaluation_power_operations", "dialog", "calc_evaluation_power_dlg");
        }
        // 停止评估功率计算操作
        append_log("Stopped operations in calc_evaluation_power_dlg");
    }
    else if (auto evaluateDialog = qobject_cast<calc_evaluate_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_evaluate_operations", "dialog", "calc_evaluate_dlg");
        }
        // 停止评估操作
        append_log("Stopped operations in calc_evaluate_dlg");
    }
    else if (auto dispatchDialog = qobject_cast<dispatch_upload_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_dispatch_operations", "dialog", "dispatch_upload_dlg");
        }
        // 停止调度上传操作
        append_log("Stopped operations in dispatch_upload_dlg");
    }
    else if (auto configSysDialog = qobject_cast<config_sys_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_config_sys_operations", "dialog", "config_sys_dlg");
        }
        // 停止系统配置操作
        append_log("Stopped operations in config_sys_dlg");
    }
    else if (auto configCalcDialog = qobject_cast<config_calc_paras_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_config_calc_operations", "dialog", "config_calc_paras_dlg");
        }
        // 停止计算参数配置操作
        append_log("Stopped operations in config_calc_paras_dlg");
    }
    else if (auto checkHisDbDialog = qobject_cast<check_hisdbtables_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_check_hisdb_operations", "dialog", "check_hisdbtables_dlg");
        }
        // 停止历史数据库表检查操作
        append_log("Stopped operations in check_hisdbtables_dlg");
    }
    else if (auto debugStepsDialog = qobject_cast<debug_steps_dlg*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_debug_steps_operations", "dialog", "debug_steps_dlg");
        }
        // 停止调试步骤操作
        append_log("Stopped operations in debug_steps_dlg");
    }
    else {
        // 通用处理：尝试停止可能存在的定时器或后台操作
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_generic_operations", "dialog", dialogName);
        }

        // 查找并停止所有定时器
        QList<QTimer*> timers = dialog->findChildren<QTimer*>();
        for (QTimer* timer : timers) {
            if (timer && timer->isActive()) {
                timer->stop();
                if (m_logger) {
                    m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "stop_timer", "timer_object", QString::number(reinterpret_cast<quintptr>(timer)));
                }
            }
        }

        append_log(QString("Stopped generic operations in: %1").arg(dialogName));
    }

    // 对于所有实现了 DatabaseConfigInterface 的对话框，清理数据库连接
    if (auto dbDialog = dynamic_cast<DatabaseConfigInterface*>(dialog)) {
        if (m_logger) {
            m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "cleanup_database_connection", "dialog", dialogName);
        }
        // 调用对话框的数据库清理方法（如果存在）
        // 注意：这里假设对话框有 cleanupDatabaseConnection() 方法
        // 如果没有，需要在相应的对话框类中添加
    }

    append_log(QString("All operations stopped for: %1").arg(dialogName));
}

void MainWindow::update_all_dialogs_database_config(const db_config &newConfig)
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "start_update_dialogs_config", "step", "1/2");
    }
    append_log("Updating database configuration for all open dialogs...");
    
    int updatedCount = 0;
    for (QWidget* dialog : m_openDialogs) {
        if (!dialog) continue;
        
        DatabaseConfigInterface* configInterface = dynamic_cast<DatabaseConfigInterface*>(dialog);
        if (configInterface) {
            configInterface->updateDatabaseConfig(newConfig);
            updatedCount++;
            if (m_logger) {
                m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "update_dialog_config", "dialog", dialog->metaObject()->className());
            }
            append_log(QString("Updated database config for: %1").arg(dialog->metaObject()->className()));
        }
    }
    
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "complete_update_dialogs_config", "updated_count", QString::number(updatedCount));
    }
    append_log(QString("Updated %1 dialog(s)").arg(updatedCount));
}
//6.日志功能和导航按钮
void MainWindow::append_log(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    //m_ui->log_textedit->append(QString("[%1] %2").arg(timestamp, message));
}


// Dialog creation methods implementation
void MainWindow::create_debug_steps_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_debug_steps_dialog", "step", "1/1");
    }
    auto dialog = new debug_steps_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_forecast_weather_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_forecast_weather_dialog", "step", "1/1");
    }
    auto dialog = new load_forecast_weather_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_measure_data_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_measure_data_dialog", "step", "1/1");
    }
    auto dialog = new load_measure_data_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_calc_paras_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_calc_paras_dialog", "step", "1/1");
    }
    auto dialog = new config_calc_paras_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_used_weather_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_used_weather_dialog", "step", "1/1");
    }
    auto dialog = new calc_used_weather_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_preliminary_power_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_preliminary_power_dialog", "step", "1/1");
    }
    auto dialog = new calc_preliminary_power_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_evaluation_weather_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_evaluation_weather_dialog", "step", "1/1");
    }
    auto dialog = new calc_evaluation_weather_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_evaluation_power_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_evaluation_power_dialog", "step", "1/1");
    }
    auto dialog = new calc_evaluation_power_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_evaluate_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_evaluate_dialog", "step", "1/1");
    }
    auto dialog = new calc_evaluate_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_dispatch_upload_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_dispatch_upload_dialog", "step", "1/1");
    }
    auto dialog = new dispatch_upload_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_config_sys_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_config_sys_dialog", "step", "1/1");
    }
    auto dialog = new config_sys_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_pvfsim_configandexe_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_pvfsim_configandexe_dialog", "step", "1/1");
    }

    auto dialog = new pvfsim_configandexe_dlg(this);    
    show_dialog(dialog);
}

void MainWindow::create_pvfsim_resultandmng_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_pvfsim_resultandmng_dialog", "step", "1/1");
    }
    auto dialog = new pvfsim_resultandmng_dlg(this);
    show_dialog(dialog);
}

void MainWindow::create_pvfsim_attrandcompare_dialog()
{
    if (m_logger) {
        m_logger->log(Logger::INFO, __FUNCTION__, "MainWindow", "create_pvfsim_attrandcompare_dialog", "step", "1/1");
    }
    auto dialog = new pvfsim_attrandcompare_dlg(this);
    show_dialog(dialog);
}
