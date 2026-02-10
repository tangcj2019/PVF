#include "logger.h"
#include <QCoreApplication>
#include <QDebug>

std::shared_ptr<Logger> Logger::instance = nullptr;

std::shared_ptr<Logger> Logger::getInstance()
{
    if (!instance) {
       instance = std::make_shared<Logger>();
        qDebug() << "Logger instance created, use_count:" << instance.use_count();
    }
    return instance;
}

void Logger::destroyInstance()
{
    if (instance) {
        qDebug() << "Destroying Logger instance, use_count:" << instance.use_count();
        instance.reset();
        qDebug() << "Logger instance destroyed";
    }
}

Logger::Logger(QObject* parent) : QObject(parent)
{
    QString logPath = ensureLogDirectory();
    QString fileName = QDateTime::currentDateTime().toString("yyyyMMdd___hh_mm_ss") + ".log";
    QString fullPath = logPath + "/" + fileName;
    
    logFile.setFileName(fullPath);
    if (logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        logStream.setDevice(&logFile);
        logStream.setCodec("UTF-8");
        
        logStream << "=== Application Log Started ===\n";
        logStream << "Time: " << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n";
        logStream << "================================\n";
        logStream.flush();
        
        log(INFO, __FUNCTION__, "Logger", "logger_initialized", "log_file", fullPath);
    }
}

Logger::~Logger()
{
    // 注意：这里不能使用 log() 方法，因为文件可能已经关闭
    if (logFile.isOpen()) {
        logStream << "\n=== Application Log Ended ===\n";
        logStream << "Time: " << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n";
        logStream << "==============================\n";
        logStream.flush();
        logFile.close();
    }
    qDebug() << "Logger destructor called";
}

QString Logger::ensureLogDirectory()
{
    QDir logDir("D:/QtPrj/debugpvf_tool/log");
    if (!logDir.exists()) {
        logDir.mkpath(".");
    }
    return logDir.absolutePath();
}

QString Logger::getTypeString(LogType type)
{
    switch (type) {
    case INFO: return "INFO";
    case DEBUG: return "DEBUG";
    case WARNING: return "WARNING";
    case ERROR: return "ERROR";
    case TEST: return "TEST";
    default: return "UNKNOWN";
    }
}

void Logger::log(LogType type, const QString& function, const QString& className, 
                const QString& step, const QString& variableName, const QString& variableValue)
{
    if (!logFile.isOpen()) return;
    
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString typeStr = getTypeString(type);
    
  /*  QString logEntry = QString("%1---%2--- fun: %3 --- class: %4 --- step: %5")
                          .arg(timestamp, typeStr, function, className, step);*/
    QString logEntry = QString("%1---%2--- fun: %3 --- --- step: %4")
                             .arg(timestamp, typeStr, function, step);
    
    if (!variableName.isEmpty()) {
        logEntry += QString(" --- variable: %1 = %2").arg(variableName, variableValue);
    }
    
    logStream << logEntry << "\n";
    logStream.flush();
}
