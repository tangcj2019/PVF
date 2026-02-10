#ifndef CONFIG_SYS_DLG_H
#define CONFIG_SYS_DLG_H

#include <QDialog>
#include <QCloseEvent>
#include <memory>
#include "db_manager.h"
#include "database_config_interface.h"
#include "logger.h"

// Forward declarations
class db_mysql_mng;

namespace Ui {
class config_sys_dlg;
}

class config_sys_dlg : public QDialog, public DatabaseConfigInterface
{
    Q_OBJECT
    //Q_INTERFACES(DatabaseConfigInterface)

public:
    explicit config_sys_dlg(QWidget *parent = nullptr);
    ~config_sys_dlg();

    // DatabaseConfigInterface implementation
    void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) override;
    void updateDatabaseConfig(const db_config &newConfig) ;
    void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) ;
    void onAutoRunStatusChanged(bool running, const QString& moduleName) ;
    
    // Logging interface with smart pointer
    void setLogger(std::shared_ptr<Logger> logger);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void on_save_config_clicked();
    void on_load_config_clicked();
    void on_open_config_clicked();
    void on_test_realtime_db_clicked();
    void on_test_history_db_clicked();
    void on_apply_global_config_clicked();

private:
    Ui::config_sys_dlg *m_ui;
    std::shared_ptr<db_mysql_mng> m_dbManager;  // 由MainWindow管理生命周期
    std::shared_ptr<Logger> m_logger;  // 共享Logger实例
    bool m_isClosing;

    // Cleanup method
    void cleanup_resources();

    void setup_ui();
    void setup_connections();
    void load_config();
    void save_config();
    void append_log(const QString &message);

    void log(Logger::LogType type, const QString& function,
                 const QString& className, const QString& step,
                 const QString& variableName = "",
                 const QString& variableValue = "") const;

    bool test_database_connection(const QString &db_type, const QString &host,
                                const QString& db_name, const QString &user,
                                const QString& password, const QString &driver);

    void update_ui_from_config(const db_config &config);
    void save_current_config_to_global();

    // Check database connection status
    bool check_database_connection() const;
};

#endif // CONFIG_SYS_DLG_H
