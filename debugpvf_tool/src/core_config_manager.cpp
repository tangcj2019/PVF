#include "include/config_manager.h"
#include <QDir>
#include <QFile>

config_manager& config_manager::instance()
{
    static config_manager instance;
    return instance;
}

config_manager::config_manager(QObject *parent)
    : QObject(parent)
    , m_settings("debugpvf_tool", "config")
{
}

void config_manager::set_database_config(const QVariantMap &config)
{
    m_settings.beginGroup("Database");
    for (auto it = config.constBegin(); it != config.constEnd(); ++it) {
        m_settings.setValue(it.key(), it.value());
    }
    m_settings.endGroup();
    m_settings.sync();
}

QVariantMap config_manager::get_database_config()
{
    return read_group_config("Database");
}

void config_manager::set_ftp_config(const QVariantMap &config)
{
    m_settings.beginGroup("FTP");
    for (auto it = config.constBegin(); it != config.constEnd(); ++it) {
        m_settings.setValue(it.key(), it.value());
    }
    m_settings.endGroup();
    m_settings.sync();
}

QVariantMap config_manager::get_ftp_config()
{
    return read_group_config("FTP");
}

void config_manager::set_calculation_params(const QVariantMap &params)
{
    m_settings.beginGroup("Calculation");
    for (auto it = params.constBegin(); it != params.constEnd(); ++it) {
        m_settings.setValue(it.key(), it.value());
    }
    m_settings.endGroup();
    m_settings.sync();
}

QVariantMap config_manager::get_calculation_params()
{
    return read_group_config("Calculation");
}

QVariantMap config_manager::read_group_config(const QString &group_name)
{
    QVariantMap config;
    m_settings.beginGroup(group_name);
    QStringList keys = m_settings.allKeys();
    for (const QString &key : keys) {
        config[key] = m_settings.value(key);
    }
    m_settings.endGroup();
    return config;
}

bool config_manager::save_to_file(const QString &file_path)
{
    // 确保目录存在
    QFileInfo file_info(file_path);
    QDir dir = file_info.dir();
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    // 使用QSettings保存到指定文件
    QSettings file_settings(file_path, QSettings::IniFormat);

    // 复制所有设置
    m_settings.sync();
    QStringList all_keys = m_settings.allKeys();
    for (const QString &key : all_keys) {
        file_settings.setValue(key, m_settings.value(key));
    }

    file_settings.sync();
    return file_settings.status() == QSettings::NoError;
}

bool config_manager::load_from_file(const QString &file_path)
{
    if (!QFile::exists(file_path)) {
        return false;
    }

    QSettings file_settings(file_path, QSettings::IniFormat);
    file_settings.sync();

    if (file_settings.status() != QSettings::NoError) {
        return false;
    }

    // 复制所有设置
    QStringList all_keys = file_settings.allKeys();
    for (const QString &key : all_keys) {
        m_settings.setValue(key, file_settings.value(key));
    }

    m_settings.sync();
    return m_settings.status() == QSettings::NoError;
}
