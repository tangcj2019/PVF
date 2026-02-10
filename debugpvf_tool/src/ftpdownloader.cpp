#include "ftpDownloader.h"
#include <QFileInfo>
#include <QDebug>
#include <QDate>

ftpDownloader::ftpDownloader(QObject *parent) : QObject(parent)
  , m_reply(nullptr)
      , m_file(nullptr)
{

}

ftpDownloader::~ftpDownloader()
{
    if (m_file) {
           m_file->close();
           m_file->remove(); // 删除不完整的文件
           delete m_file;
           m_file = nullptr;
       }

       if (m_reply) {
           m_reply->deleteLater();
           m_reply = nullptr;
       }
}

bool ftpDownloader::downloadFile()
{
    // 重置状态
    m_downloadSuccess = false;
    m_lastError.clear();

    // 如果已有回复，先清理
       if (m_reply) {
           m_reply->abort();
           m_reply->deleteLater();
           m_reply = nullptr;
       }

       // 如果已有文件，先清理
       if (m_file) {
           m_file->close();
           delete m_file;
           m_file = nullptr;
       }




    
    // 1.拼接文件名 创建本地文件目录	
    QString currentDate = QDate::currentDate().toString("yyyyMMdd");
    m_filename = m_filePrefix + currentDate + m_fileSuffix;
    m_filename="INTDYTH-sun-2025032608.txt";
    QString localFilePath = m_localDir + m_filename;

    qDebug() <<"localFilePath:"<<localFilePath;

    // 创建本地目录
    QDir dir(m_localDir);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            m_lastError = "Cannot create download directory: " + m_localDir;
            qDebug() << "ftpDownloader::downloadFile - Error:" << m_lastError;
            return false;
        }
    }
    
    // 创建本地文件
    m_file = new QFile(localFilePath);
    if (!m_file->open(QIODevice::WriteOnly))
    {
        m_lastError = "Cannot open file for writing: " + localFilePath;
        qDebug() << "ftpDownloader::downloadFile - Error:" << m_lastError;
        delete m_file;
        m_file = nullptr;
        return false;
    }

    qDebug() << "ftpDownloader::downloadFile - Starting download to:" << localFilePath;
    
    // ftp://int:int@192.168.9.58/INTDYTH-sun-2025032608.txt
    m_ftpUrl = QString("ftp://%1:%2@%3/%4").arg(m_ftpuser).arg(m_ftppassword).arg(m_ftpserver).arg(m_filename);
   
    qDebug() << "ftpDownloader::m_ftpUrl:" << m_ftpUrl;
   
    QUrl url;  
    url.setUrl(m_ftpUrl);
    url.setPort(m_ftpport.toInt());
    url.setUserName(m_ftpuser);
    url.setPassword(m_ftppassword);  


    qDebug() << "最终URL:" << url.toString();
        qDebug() << "URL端口:" << url.port();
        qDebug() << "URL用户名:" << url.userName();
        qDebug() << "URL密码:" << url.password();

    // 创建网络请求
    QNetworkAccessManager *accessManager = new QNetworkAccessManager(this);
    accessManager->setNetworkAccessible(QNetworkAccessManager::Accessible);
    QNetworkRequest request;
    request.setUrl(url);

    // 创建网络回复
      m_reply = accessManager->get(request);
      qDebug() << "发送网络请求...";

    // 连接信号
  connect((QObject *)m_reply,  SIGNAL(readyRead()), this, SLOT(ftpreadContent));
  connect(accessManager, SIGNAL(finished(QNetworkReply*)), this, SLOT(replyFinished(QNetworkReply*)));
  connect(m_reply, SIGNAL(error(QNetworkReply::NetworkError)),SLOT(replyError(QNetworkReply::NetworkError)));
   qDebug() << "网络请求已发送，等待响应...";
    // 返回下载启动状态
    return true;
}

void ftpDownloader::replyFinished(QNetworkReply*)
{
    qDebug() << "ftpDownloader::replyFinished - Download finished";
    
    if (m_reply->error() == QNetworkReply::NoError) {
        // 下载成功
        if (m_file) {
            m_file->flush();
            m_file->close();
            m_downloadSuccess = true;
            qDebug() << "ftpDownloader::replyFinished - File downloaded successfully:" << m_localDir + "/" + m_filename;
        }
    } else {
        // 下载失败
        m_lastError = m_reply->errorString();
        m_downloadSuccess = false;
        qDebug() << "ftpDownloader::replyFinished - Download failed:" << m_lastError;
        if (m_file) {
            m_file->close();
            m_file->remove(); // 删除不完整的文件
        }
    }

    // 清理资源（智能指针自动管理）
    // 清理资源
       if (m_file) {
           delete m_file;
           m_file = nullptr;
       }
       if (m_reply) {
           m_reply->deleteLater();
           m_reply = nullptr;
       }
    

}

void ftpDownloader::ftpreadContent()
{
    if (m_reply && m_file) {
        QByteArray data = m_reply->readAll();
        if (m_file->write(data) == -1) {
            qDebug() << "ftpDownloader::ftpreadContent - Error writing to file";
            m_lastError = "Error writing to local file";
        }
    }
}

void ftpDownloader::replyError(QNetworkReply::NetworkError error)
{
    qDebug() << "ftpDownloader::replyError - Network error occurred:" << error;
    
    m_lastError = QString("Network error: %1").arg(error);
    m_downloadSuccess = false;
    
    if (m_file) {
        m_file->close();


    }
    if (m_reply) {
            m_reply->deleteLater();

        }

}
