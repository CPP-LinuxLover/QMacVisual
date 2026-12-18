#include "frmRegister.h"
#include "datavar.h"
#include <QtWidgets/QApplication>
#include <QLockFile>
#include <QFile>
#include <QDir>
#include <QTextStream>



int main(int argc, char* argv[])
{
	QApplication a(argc, argv);

	// Always resolve Plugins/Parameters/Database relative to the executable directory.
	QDir::setCurrent(QCoreApplication::applicationDirPath());
	const QString appDir = QDir::currentPath() + "/";
	dataVar::path_P = appDir + "Parameters/";
	dataVar::path_PF = appDir + "Parameters/Formula/";
	dataVar::path_L = appDir + "Log/";
	dataVar::path_LA = appDir + "Log/AppLog/";
	dataVar::path_Image = appDir + "Image/";
	dataVar::path_DB = appDir + "Database/";

	//程序只允许运行一次
	// QLockFile 支持崩溃后的过期锁回收；QSharedMemory 在 Linux 上异常退出后会残留共享内存段导致无法再次启动。
	QLockFile lock(QDir::tempPath() + "/QMacVisual.lock");
	lock.setStaleLockTime(0);
	if (!lock.tryLock(100))
	{
		return 0;
	}
	//更改程序启动后任务栏图标
	a.setWindowIcon(QIcon(":/Bitmaps/app.ico"));
	QApplication::setAttribute(Qt::AA_Use96Dpi);
	//Opengl渲染方式
	QApplication::setAttribute(Qt::AA_UseDesktopOpenGL);
	QApplication::setAttribute(Qt::AA_UseOpenGLES);
	QApplication::setAttribute(Qt::AA_UseSoftwareOpenGL);
	QFile fi(":/res/default.qss");
	fi.open(QIODevice::ReadOnly);
	QTextStream stream(&fi);
	a.setStyleSheet(stream.readAll());
	fi.close();
	frmRegister w;
	return a.exec();
}
