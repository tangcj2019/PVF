#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDir>
#include <memory>
struct db_config {
    QString host;
    QString port;
    QString dbname;
    QString user;
    QString password;
    QString db_type;
};
class Logger : public QObject
{
    Q_OBJECT

public:
    enum LogType {
        INFO,
        DEBUG,
        WARNING,
        ERROR,
        TEST
    };

    static std::shared_ptr<Logger> getInstance();
    static void destroyInstance();

    void log(LogType type, const QString& function, const QString& className, 
             const QString& step, const QString& variableName = "", 
             const QString& variableValue = "");

public:
    Logger(QObject* parent = nullptr);
    ~Logger();
    
    static std::shared_ptr<Logger> instance;
    QFile logFile;
    QTextStream logStream;
    
    QString getTypeString(LogType type);
    QString ensureLogDirectory();
};

#endif // LOGGER_H
