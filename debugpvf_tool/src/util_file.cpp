#include "include/util_file.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <QDateTime>
file_util::file_util(QObject *parent)
    : QObject(parent)
{
}

bool file_util::ensure_dir_exists(const QString &dir_path)
{
    QDir dir(dir_path);
    if (!dir.exists()) {
        return dir.mkpath(".");
    }
    return true;
}

bool file_util::copy_directory(const QString &source, const QString &destination)
{
    QDir source_dir(source);
    if (!source_dir.exists()) {
        return false;
    }
    
    QDir dest_dir(destination);
    if (!dest_dir.exists()) {
        dest_dir.mkpath(".");
    }
    
    QStringList files = source_dir.entryList(QDir::Files);
    for (const QString &file : files) {
        QString src_file = source + "/" + file;
        QString dest_file = destination + "/" + file;
        QFile::copy(src_file, dest_file);
    }
    
    QStringList dirs = source_dir.entryList(QDir::AllDirs | QDir::NoDotAndDotDot);
    for (const QString &dir : dirs) {
        QString src_dir = source + "/" + dir;
        QString dest_dir_path = destination + "/" + dir;
        copy_directory(src_dir, dest_dir_path);
    }
    
    return true;
}

QString file_util::read_file_text(const QString &file_path)
{
    QFile file(file_path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString();
    }
    
    QTextStream in(&file);
    in.setCodec("UTF-8");
    return in.readAll();
}

bool file_util::write_file_text(const QString &file_path, const QString &content)
{
    QFile file(file_path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream out(&file);
    out.setCodec("UTF-8");
    out << content;
    return true;
}

qint64 file_util::get_file_size(const QString &file_path)
{
    QFileInfo file_info(file_path);
    return file_info.size();
}

QDateTime file_util::get_file_modified_time(const QString &file_path)
{
    QFileInfo file_info(file_path);
    return file_info.lastModified();
}

bool file_util::save_json_config(const QString &file_path, const QJsonObject &config)
{
    ensure_dir_exists(QFileInfo(file_path).path());
    
    QFile file(file_path);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    QJsonDocument doc(config);
    file.write(doc.toJson());
    file.close();
    
    return true;
}

QJsonObject file_util::load_json_config(const QString &file_path)
{
    QFile file(file_path);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return QJsonObject();
    }
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    
    if (doc.isNull() || !doc.isObject()) {
        return QJsonObject();
    }
    
    return doc.object();
}
