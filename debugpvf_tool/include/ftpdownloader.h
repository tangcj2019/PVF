#ifndef FTPDOWNLOADER_H
#define FTPDOWNLOADER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QFile>
#include <QUrl>
#include <QString>
#include <QDir>
#include <QEventLoop>
#include <QDate>
#include <memory>

class ftpDownloader : public QObject
{
    Q_OBJECT
public:
    explicit ftpDownloader(QObject *parent = nullptr);
    ~ftpDownloader();

    bool downloadFile();
    QString getLastError() const { return m_lastError; }
    bool isDownloadSuccess() const { return m_downloadSuccess; }
   
    QString m_ftpserver;  //服务器端地址
    QString m_ftpport;
    QString m_ftpuser;
    QString m_ftppassword;	
    QString m_filePrefix;
    QString m_fileSuffix;
    QString m_filename;  //拼接文件名 m_filePrefix+年月日
    QString m_ftpUrl;    //拼接成ftpurl 用于发送请求
    

    QString m_scanHour;
    QString m_scanMinute;

    QString m_localDir; //存到本地
    


    QNetworkReply* m_reply;
    QFile* m_file;  // 改为普通指针
    
    QString m_lastError;
    bool m_downloadSuccess = false;

public slots:
    void replyFinished(QNetworkReply*);
    void ftpreadContent();
    void replyError(QNetworkReply::NetworkError error);

   
};

#endif // FTPDOWNLOADER_H
