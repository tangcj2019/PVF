#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <QObject>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QDir>
#include <QDebug>

class ConfigManager
{
public:
    static bool saveConfig(const QString &configName, const QJsonObject &config);
    static QJsonObject loadConfig(const QString &configName);
    static QString getConfigPath(const QString &configName);
    static bool ensureConfigDirectory();
};

#endif // CONFIG_MANAGER_H