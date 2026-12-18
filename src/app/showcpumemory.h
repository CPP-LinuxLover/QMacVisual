#pragma once
#pragma execution_character_set("utf-8")

#include <QObject>
#ifdef Q_OS_WIN
#include <windows.h>
#else
#include <cstdint>
#endif

class QLabel;
class QTimer;
class QProcess;

class ShowCpuMemory : public QObject
{
    Q_OBJECT

public:
    explicit ShowCpuMemory(QObject *parent = 0);

    void SetLab(QLabel *labCPUMemory);

private:
    int memoryPercent;
    int memoryAll;
    int memoryUse;
    int memoryFree;
    QLabel *labMemory;
    QProcess *process;
    int cpu;

public slots:
    void GetCpuMemory();

private slots:
    int calCpuUsage();
#ifdef Q_OS_WIN
    //时间转换
    __int64 Filetime2Int64(const FILETIME* ftime);
    //两个时间相减运算
    __int64 CompareFileTime(FILETIME preTime, FILETIME nowTime);
#endif
};
