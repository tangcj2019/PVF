#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QWidget>
#include <QLayoutItem>
#include <QDateTime>
#include <QCloseEvent>
#include <QTreeWidgetItem>
#include <memory>
#include "db_manager.h"
#include "db_mysql_mng.h"
#include "logger.h"

// Forward declarations for new simulation platform dialogs
class pvfsim_configandexe_dlg;
class pvfsim_resultandmng_dlg;
class pvfsim_attrandcompare_dlg;
class check_hisdbtables_dlg;  // 添加前向声明

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void stop_dialog_operations(QWidget* dialog);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    // Tree navigation slot
    void on_nav_tree_itemClicked(QTreeWidgetItem *item, int column);

    // Database related slots
    void on_database_config_changed(const db_config &newConfig);
    void on_database_error(const QString &error);
    void on_database_connection_changed(bool connected, db_manager::ConnectionType type);
    void on_auto_run_status_changed(bool running, const QString& moduleName);

public:
    Ui::MainWindow *m_ui;
    std::shared_ptr<db_mysql_mng> m_dbManager;
    QList<QWidget*> m_openDialogs;
    std::shared_ptr<Logger> m_logger;
    bool m_isShuttingDown;

    std::shared_ptr<db_mysql_mng> getDatabaseManager() const { return m_dbManager; }
    db_config getGlobalDatabaseConfig() const;

    // Initialization methods
    void setup_ui();
    void setup_connections();
    void setup_database_connections();
    void initializeDatabase();
    void loadSystemConfig();

    // Cleanup methods
    void cleanup_resources();

    // Dialog management
    void show_dialog(QWidget *dialog);
    void update_all_dialogs_database_config(const db_config &newConfig);

    // Log functionality
    void append_log(const QString &message);

    // Complete logging methods with 6 parameters
    void log_to_file(Logger::LogType type, const QString& function,
                     const QString& className, const QString& step,
                     const QString& variableName = "", const QString& variableValue = "");

    // Simplified logging methods
    void log_info(const QString& step, const QString& variableName = "", const QString& variableValue = "");
    void log_error(const QString& step, const QString& variableName = "", const QString& variableValue = "");
    void log_warning(const QString& step, const QString& variableName = "", const QString& variableValue = "");

    // Application shutdown management
    void shutdownApplication();

private:
    // Tree navigation initialization
    void initialize_navigation_tree();

    // Dialog creation methods
    void create_debug_steps_dialog();
    void create_forecast_weather_dialog();
    void create_measure_data_dialog();
    void create_calc_paras_dialog();
    void create_used_weather_dialog();
    void create_preliminary_power_dialog();
    void create_evaluation_weather_dialog();
    void create_evaluation_power_dialog();
    void create_evaluate_dialog();
    void create_dispatch_upload_dialog();
    void create_config_sys_dialog();
    void create_pvfsim_configandexe_dialog();
    void create_pvfsim_resultandmng_dialog();
    void create_pvfsim_attrandcompare_dialog();
    void create_check_hisdbtables_dialog();
    void create_config_ftp_http_dialog();
    void create_config_scheduler_dialog();





};

#endif // MAINWINDOW_H
