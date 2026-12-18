#include "showcpumemory.h"
#include <QThread>
#include <QProcess>
#include <QLabel>
#include <QFile>
#include <QStringList>
#include <cmath>
#include "datavar.h"

#ifdef Q_OS_WIN
#define MB (1024 * 1024)
#define KB (1024)

ShowCpuMemory::ShowCpuMemory(QObject *parent) : QObject(parent)
{
    memoryPercent = 0;
    memoryAll = 0;
    memoryUse = 0;
    labMemory = 0;
}

void ShowCpuMemory::SetLab(QLabel *labMemory)
{
    this->labMemory = labMemory;
    this->labMemory->setObjectName("CPU");
}

void ShowCpuMemory::GetCpuMemory()
{
    while (true)
    {
        cpu = calCpuUsage();
        MEMORYSTATUSEX statex;
        statex.dwLength = sizeof(statex);
        GlobalMemoryStatusEx(&statex);
        memoryPercent = statex.dwMemoryLoad;
        memoryAll = statex.ullTotalPhys / MB;
        memoryFree = statex.ullAvailPhys / MB;
        memoryUse = memoryAll - memoryFree;
        QString msg = QString("CPU使用率: %1% | 内存使用率: %2%(已用 %3 MB/共 %4 MB) | ")
            .arg(cpu).arg(memoryPercent).arg(memoryUse).arg(memoryAll);
        //labMemory->setText(msg);			//debug 这一段代码会导致 qarraydataops.h中truncate函数的 Q_ASSERT(newSize < size_t(this->size));语句报警
    }
}

int ShowCpuMemory::calCpuUsage()
{
    HANDLE hEvent;
    bool res;
    static FILETIME preIdleTime;
    static FILETIME preKernelTime;
    static FILETIME preUserTime;
    FILETIME idleTime;
    FILETIME kernelTime;
    FILETIME userTime;
    res = GetSystemTimes(&idleTime, &kernelTime, &userTime);
    preIdleTime = idleTime;
    preKernelTime = kernelTime;
    preUserTime = userTime;
    hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
    WaitForSingleObject(hEvent, 1000);	//等待1000毫秒
    res = GetSystemTimes(&idleTime, &kernelTime, &userTime);
    long long idle = CompareFileTime(preIdleTime, idleTime);
    long long kernel = CompareFileTime(preKernelTime, kernelTime);
    long long user = CompareFileTime(preUserTime, userTime);
    auto nCpuRate = (int)ceil(100.0 * (kernel + user - idle) / (kernel + user));
    return nCpuRate;
}

//时间转换
__int64 ShowCpuMemory::Filetime2Int64(const FILETIME* ftime)
{
    LARGE_INTEGER li;
    li.LowPart = ftime->dwLowDateTime;
    li.HighPart = ftime->dwHighDateTime;
    return li.QuadPart;
}

//两个时间相减运算
__int64 ShowCpuMemory::CompareFileTime(FILETIME preTime, FILETIME nowTime)
{
    return Filetime2Int64(&nowTime) - Filetime2Int64(&preTime);
}

#else // !Q_OS_WIN

namespace {
bool readCpuTimes(unsigned long long &idle, unsigned long long &total)
{
    QFile f(QStringLiteral("/proc/stat"));
    if (!f.open(QIODevice::ReadOnly))
        return false;
    const QByteArray line = f.readLine();
    const QList<QByteArray> parts = line.simplified().split(' ');
    if (parts.size() < 5 || parts.first() != "cpu")
        return false;
    unsigned long long user = parts.value(1).toULongLong();
    unsigned long long nice = parts.value(2).toULongLong();
    unsigned long long system = parts.value(3).toULongLong();
    unsigned long long idleVal = parts.value(4).toULongLong();
    unsigned long long iowait = parts.value(5).toULongLong();
    unsigned long long irq = parts.value(6).toULongLong();
    unsigned long long softirq = parts.value(7).toULongLong();
    unsigned long long steal = parts.value(8).toULongLong();
    idle = idleVal + iowait;
    total = user + nice + system + idleVal + iowait + irq + softirq + steal;
    return total > 0;
}

bool readMemory(unsigned long long &totalKb, unsigned long long &availKb)
{
    QFile f(QStringLiteral("/proc/meminfo"));
    if (!f.open(QIODevice::ReadOnly))
        return false;
    totalKb = 0;
    availKb = 0;
    while (!f.atEnd())
    {
        const QByteArray line = f.readLine();
        if (line.startsWith("MemTotal:"))
            totalKb = line.simplified().split(' ').value(1).toULongLong();
        else if (line.startsWith("MemAvailable:"))
            availKb = line.simplified().split(' ').value(1).toULongLong();
    }
    return totalKb > 0;
}
}

ShowCpuMemory::ShowCpuMemory(QObject *parent) : QObject(parent)
{
    memoryPercent = 0;
    memoryAll = 0;
    memoryUse = 0;
    memoryFree = 0;
    labMemory = nullptr;
    process = nullptr;
    cpu = 0;
}

void ShowCpuMemory::SetLab(QLabel *labMemory)
{
    this->labMemory = labMemory;
    if (this->labMemory)
        this->labMemory->setObjectName("CPU");
}

void ShowCpuMemory::GetCpuMemory()
{
    while (true)
    {
        cpu = calCpuUsage();
        unsigned long long totalKb = 0, availKb = 0;
        if (readMemory(totalKb, availKb))
        {
            memoryAll = static_cast<int>(totalKb / 1024);
            memoryFree = static_cast<int>(availKb / 1024);
            memoryUse = memoryAll - memoryFree;
            memoryPercent = memoryAll > 0 ? static_cast<int>((100.0 * memoryUse) / memoryAll) : 0;
        }
        QString msg = QString("CPU使用率: %1% | 内存使用率: %2%(已用 %3 MB/共 %4 MB) | ")
            .arg(cpu).arg(memoryPercent).arg(memoryUse).arg(memoryAll);
        Q_UNUSED(msg);
    }
}

int ShowCpuMemory::calCpuUsage()
{
    unsigned long long idle1 = 0, total1 = 0, idle2 = 0, total2 = 0;
    if (!readCpuTimes(idle1, total1))
    {
        QThread::msleep(1000);
        return 0;
    }
    QThread::msleep(1000);
    if (!readCpuTimes(idle2, total2) || total2 <= total1)
        return 0;
    const double totalDelta = static_cast<double>(total2 - total1);
    const double idleDelta = static_cast<double>(idle2 - idle1);
    const int usage = static_cast<int>(std::lround((1.0 - idleDelta / totalDelta) * 100.0));
    return qBound(0, usage, 100);
}

#endif
