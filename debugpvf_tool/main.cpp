#include "mainwindow.h"

#include <QApplication>
#include <QSurfaceFormat>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QOffscreenSurface>
#include <QDebug>
#include <gl/GL.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

   /* qDebug() << "=== 检查OpenGL支持 ===";

       // 1. 创建OpenGL上下文
       QOpenGLContext context;

       if (context.create()) {
           qDebug() << "✓ OpenGL支持: 是";

           // 2. 创建离屏surface来激活上下文
           QOffscreenSurface surface;
           surface.create();
           context.makeCurrent(&surface);

           // 3. 获取OpenGL信息
           auto* funcs = context.functions();
           if (funcs) {
               const char* vendor = (const char*)funcs->glGetString(GL_VENDOR);
               const char* renderer = (const char*)funcs->glGetString(GL_RENDERER);
               const char* version = (const char*)funcs->glGetString(GL_VERSION);

               qDebug() << "供应商:" << (vendor ? vendor : "未知");
               qDebug() << "渲染器:" << (renderer ? renderer : "未知");
               qDebug() << "版本:" << (version ? version : "未知");
           }

           context.doneCurrent();
       }
       else
       {
           qDebug() << "✗ OpenGL支持: 否";
           qDebug() << "错误: 无法创建OpenGL上下文";
       }*/




    MainWindow w;
    w.show();
    return a.exec();
}
