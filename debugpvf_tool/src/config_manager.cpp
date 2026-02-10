#include "config_manager.h"

bool ConfigManager::saveConfig(const QString &configName, const QJsonObject &config)
{
    try {
        if (!ensureConfigDirectory()) {
            qCritical() << "Failed to create config directory";
            return false;
        }
        
        QString configPath = getConfigPath(configName);
        QFile file(configPath);
        
        if (!file.open(QIODevice::WriteOnly)) {
            qCritical() << "Failed to open config file for writing:" << configPath;
            return false;
        }
        
        QJsonDocument doc(config);
        qint64 bytesWritten = file.write(doc.toJson());
        file.close();
        
        if (bytesWritten == -1) {
            qCritical() << "Failed to write config file:" << configPath;
            return false;
        }
        
        qDebug() << "Config saved successfully:" << configPath;
        return true;
    }
    catch (const std::exception &e) {
        qCritical() << "saveConfig exception:" << e.what();
        return false;
    }
}

QJsonObject ConfigManager::loadConfig(const QString &configName)
{
    try {
        QString configPath = getConfigPath(configName);
        QFile file(configPath);
        
        if (!file.exists()) {
            qDebug() << "Config file does not exist:" << configPath;
            return QJsonObject();
        }
        
        if (!file.open(QIODevice::ReadOnly)) {
            qCritical() << "Failed to open config file for reading:" << configPath;
            return QJsonObject();
        }
        
        QByteArray data = file.readAll();
        file.close();
        
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isNull() || !doc.isObject()) {
            qCritical() << "Invalid JSON format in config file:" << configPath;
            return QJsonObject();
        }
        
        qDebug() << "Config loaded successfully:" << configPath;
        return doc.object();
    }
    catch (const std::exception &e) {
        qCritical() << "loadConfig exception:" << e.what();
        return QJsonObject();
    }
}

QString ConfigManager::getConfigPath(const QString &configName)
{
    QDir configDir("D:/QtPrj/debugpvf_tool/config/");
    return configDir.absoluteFilePath(configName + ".json");
}

bool ConfigManager::ensureConfigDirectory()
{
    try {
        QDir configDir("D:/QtPrj/debugpvf_tool/config");
        if (!configDir.exists()) {
            return configDir.mkpath(".");
        }
        return true;
    }
    catch (const std::exception &e) {
        qCritical() << "ensureConfigDirectory exception:" << e.what();
        return false;
    }
}
