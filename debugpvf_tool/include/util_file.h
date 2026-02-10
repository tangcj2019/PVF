#ifndef FILE_UTIL_H
#define FILE_UTIL_H

#include <QObject>
#include <QString>
#include <QFile>
#include <QDir>

class file_util : public QObject
{
    Q_OBJECT

public:
    explicit file_util(QObject *parent = nullptr);
    
    static bool ensure_dir_exists(const QString &dir_path);
    static bool copy_directory(const QString &source, const QString &destination);
    static QString read_file_text(const QString &file_path);
    static bool write_file_text(const QString &file_path, const QString &content);
    static qint64 get_file_size(const QString &file_path);
    static QDateTime get_file_modified_time(const QString &file_path);
    
    // 配置文件相关方法
    static bool save_json_config(const QString &file_path, const QJsonObject &config);
    static QJsonObject load_json_config(const QString &file_path);
};

#endif // FILE_UTIL_H