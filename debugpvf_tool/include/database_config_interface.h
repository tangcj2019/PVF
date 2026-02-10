#ifndef DATABASE_CONFIG_INTERFACE_H
#define DATABASE_CONFIG_INTERFACE_H

#include "db_manager.h"
#include "logger.h"
#include <QObject>
#include <memory>
#include "db_mysql_mng.h"
class db_mysql_mng;

class DatabaseConfigInterface
{

public:

    virtual ~DatabaseConfigInterface() = default;
    
    virtual void setDatabaseManager(std::shared_ptr<db_mysql_mng> manager) = 0;
    virtual void updateDatabaseConfig(const db_config &newConfig) = 0;
    virtual void onDatabaseConnectionChanged(bool connected, db_mysql_mng::ConnectionType type) = 0;
    virtual void onAutoRunStatusChanged(bool running, const QString& moduleName) = 0;
    
    // Logging injection interface with smart pointer

};

#endif // DATABASE_CONFIG_INTERFACE_H
