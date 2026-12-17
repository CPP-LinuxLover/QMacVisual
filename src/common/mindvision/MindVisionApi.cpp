#include "MindVisionApi.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QLibrary>
#include <QMutex>
#include <QMutexLocker>
#include <QStringList>
#include <QtDebug>

namespace {

using PFnCameraEnumerateDevice = CameraSdkStatus (__stdcall *)(tSdkCameraDevInfo*, INT*);
using PFnCameraInit = CameraSdkStatus (__stdcall *)(tSdkCameraDevInfo*, int, int, CameraHandle*);
using PFnCameraUnInit = CameraSdkStatus (__stdcall *)(CameraHandle);
using PFnCameraGetCapability = CameraSdkStatus (__stdcall *)(CameraHandle, tSdkCameraCapbility*);
using PFnCameraAlignMalloc = BYTE* (__stdcall *)(int, int);
using PFnCameraAlignFree = void (__stdcall *)(BYTE*);
using PFnCameraSetAeState = CameraSdkStatus (__stdcall *)(CameraHandle, BOOL);
using PFnCameraSetExposureTime = CameraSdkStatus (__stdcall *)(CameraHandle, double);
using PFnCameraSetAnalogGain = CameraSdkStatus (__stdcall *)(CameraHandle, INT);
using PFnCameraSetGamma = CameraSdkStatus (__stdcall *)(CameraHandle, int);
using PFnCameraSetContrast = CameraSdkStatus (__stdcall *)(CameraHandle, int);
using PFnCameraSetTriggerMode = CameraSdkStatus (__stdcall *)(CameraHandle, int);
using PFnCameraSaveParameter = CameraSdkStatus (__stdcall *)(CameraHandle, int);
using PFnCameraSetIspOutFormat = CameraSdkStatus (__stdcall *)(CameraHandle, UINT);
using PFnCameraPlay = CameraSdkStatus (__stdcall *)(CameraHandle);
using PFnCameraStop = CameraSdkStatus (__stdcall *)(CameraHandle);
using PFnCameraSoftTrigger = CameraSdkStatus (__stdcall *)(CameraHandle);
using PFnCameraGetImageBuffer = CameraSdkStatus (__stdcall *)(CameraHandle, tSdkFrameHead*, BYTE**, UINT);
using PFnCameraReleaseImageBuffer = CameraSdkStatus (__stdcall *)(CameraHandle, BYTE*);
using PFnCameraImageProcess = CameraSdkStatus (__stdcall *)(CameraHandle, BYTE*, BYTE*, tSdkFrameHead*);
using PFnCameraImageOverlay = CameraSdkStatus (__stdcall *)(CameraHandle, BYTE*, tSdkFrameHead*);
using PFnCameraFlipFrameBuffer = CameraSdkStatus (__stdcall *)(BYTE*, tSdkFrameHead*, int);

struct CameraApi
{
    PFnCameraEnumerateDevice CameraEnumerateDevice = nullptr;
    PFnCameraInit CameraInit = nullptr;
    PFnCameraUnInit CameraUnInit = nullptr;
    PFnCameraGetCapability CameraGetCapability = nullptr;
    PFnCameraAlignMalloc CameraAlignMalloc = nullptr;
    PFnCameraAlignFree CameraAlignFree = nullptr;
    PFnCameraSetAeState CameraSetAeState = nullptr;
    PFnCameraSetExposureTime CameraSetExposureTime = nullptr;
    PFnCameraSetAnalogGain CameraSetAnalogGain = nullptr;
    PFnCameraSetGamma CameraSetGamma = nullptr;
    PFnCameraSetContrast CameraSetContrast = nullptr;
    PFnCameraSetTriggerMode CameraSetTriggerMode = nullptr;
    PFnCameraSaveParameter CameraSaveParameter = nullptr;
    PFnCameraSetIspOutFormat CameraSetIspOutFormat = nullptr;
    PFnCameraPlay CameraPlay = nullptr;
    PFnCameraStop CameraStop = nullptr;
    PFnCameraSoftTrigger CameraSoftTrigger = nullptr;
    PFnCameraGetImageBuffer CameraGetImageBuffer = nullptr;
    PFnCameraReleaseImageBuffer CameraReleaseImageBuffer = nullptr;
    PFnCameraImageProcess CameraImageProcess = nullptr;
    PFnCameraImageOverlay CameraImageOverlay = nullptr;
    PFnCameraFlipFrameBuffer CameraFlipFrameBuffer = nullptr;
};

QMutex g_mutex;
CameraApi g_api;
bool g_loaded = false;
QString g_lastError;
QString g_libraryPath;
QLibrary* g_library = nullptr;

template <typename Fn>
void resolveSymbol(QLibrary* library, const char* name, Fn& target, QStringList& missing)
{
    target = reinterpret_cast<Fn>(library->resolve(name));
    if (!target)
        missing << QString::fromLatin1(name);
}

bool tryLoadLibrary(const QString& filePath, QString* error)
{
    QLibrary* library = new QLibrary(filePath);
    if (!library->load()) {
        *error = QStringLiteral("Failed to load %1: %2").arg(filePath, library->errorString());
        delete library;
        return false;
    }

    CameraApi api;
    QStringList missing;
    resolveSymbol(library, "CameraEnumerateDevice", api.CameraEnumerateDevice, missing);
    resolveSymbol(library, "CameraInit", api.CameraInit, missing);
    resolveSymbol(library, "CameraUnInit", api.CameraUnInit, missing);
    resolveSymbol(library, "CameraGetCapability", api.CameraGetCapability, missing);
    resolveSymbol(library, "CameraAlignMalloc", api.CameraAlignMalloc, missing);
    resolveSymbol(library, "CameraAlignFree", api.CameraAlignFree, missing);
    resolveSymbol(library, "CameraSetAeState", api.CameraSetAeState, missing);
    resolveSymbol(library, "CameraSetExposureTime", api.CameraSetExposureTime, missing);
    resolveSymbol(library, "CameraSetAnalogGain", api.CameraSetAnalogGain, missing);
    resolveSymbol(library, "CameraSetGamma", api.CameraSetGamma, missing);
    resolveSymbol(library, "CameraSetContrast", api.CameraSetContrast, missing);
    resolveSymbol(library, "CameraSetTriggerMode", api.CameraSetTriggerMode, missing);
    resolveSymbol(library, "CameraSaveParameter", api.CameraSaveParameter, missing);
    resolveSymbol(library, "CameraSetIspOutFormat", api.CameraSetIspOutFormat, missing);
    resolveSymbol(library, "CameraPlay", api.CameraPlay, missing);
    resolveSymbol(library, "CameraStop", api.CameraStop, missing);
    resolveSymbol(library, "CameraSoftTrigger", api.CameraSoftTrigger, missing);
    resolveSymbol(library, "CameraGetImageBuffer", api.CameraGetImageBuffer, missing);
    resolveSymbol(library, "CameraReleaseImageBuffer", api.CameraReleaseImageBuffer, missing);
    resolveSymbol(library, "CameraImageProcess", api.CameraImageProcess, missing);
    resolveSymbol(library, "CameraImageOverlay", api.CameraImageOverlay, missing);
    resolveSymbol(library, "CameraFlipFrameBuffer", api.CameraFlipFrameBuffer, missing);

    if (!missing.isEmpty()) {
        *error = QStringLiteral("%1 is missing required symbols: %2")
                     .arg(filePath, missing.join(QStringLiteral(", ")));
        delete library;
        return false;
    }

    g_api = api;
    g_library = library; // keep loaded for the process lifetime
    g_libraryPath = QFileInfo(filePath).absoluteFilePath();
    g_loaded = true;
    g_lastError.clear();
    return true;
}

bool ensureLoaded()
{
    QMutexLocker locker(&g_mutex);
    if (g_loaded)
        return true;

    QStringList candidates;
    const QByteArray envPath = qgetenv("QMACVISUAL_MVCAMSDK_PATH");
    if (!envPath.isEmpty())
        candidates << QString::fromLocal8Bit(envPath);
    const QString appDir = QCoreApplication::applicationDirPath();
    if (!appDir.isEmpty())
        candidates << QDir(appDir).filePath(QStringLiteral("MVCAMSDK_X64.dll"));
    candidates.removeDuplicates();

    QString lastError;
    for (const QString& candidate : candidates) {
        if (!QFileInfo::exists(candidate)) {
            lastError = QStringLiteral("MVCAMSDK_X64.dll not found at %1").arg(candidate);
            continue;
        }
        QString error;
        if (tryLoadLibrary(candidate, &error))
            return true;
        lastError = error;
    }

    // Last resort: let the Windows loader search PATH.
    QString error;
    if (tryLoadLibrary(QStringLiteral("MVCAMSDK_X64.dll"), &error))
        return true;
    if (!error.isEmpty())
        lastError = error;

    if (g_lastError.isEmpty()) {
        g_lastError = lastError.isEmpty()
                          ? QStringLiteral("MVCAMSDK_X64.dll is not available")
                          : lastError;
        qWarning().noquote() << "MindVision camera SDK unavailable:" << g_lastError;
    }
    return false;
}

} // namespace

bool MindVisionApi::isAvailable()
{
    return ensureLoaded();
}

QString MindVisionApi::lastError()
{
    QMutexLocker locker(&g_mutex);
    return g_lastError;
}

QString MindVisionApi::libraryPath()
{
    QMutexLocker locker(&g_mutex);
    return g_libraryPath;
}

CameraSdkStatus MindVisionApi::CameraEnumerateDevice(tSdkCameraDevInfo* pCameraList, INT* piNums)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraEnumerateDevice(pCameraList, piNums);
}

CameraSdkStatus MindVisionApi::CameraInit(tSdkCameraDevInfo* pCameraInfo,
                                          int emParamLoadMode,
                                          int emTeam,
                                          CameraHandle* pCameraHandle)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraInit(pCameraInfo, emParamLoadMode, emTeam, pCameraHandle);
}

CameraSdkStatus MindVisionApi::CameraUnInit(CameraHandle hCamera)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraUnInit(hCamera);
}

CameraSdkStatus MindVisionApi::CameraGetCapability(CameraHandle hCamera,
                                                   tSdkCameraCapbility* pCameraInfo)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraGetCapability(hCamera, pCameraInfo);
}

BYTE* MindVisionApi::CameraAlignMalloc(int size, int align)
{
    if (!ensureLoaded())
        return nullptr;
    return g_api.CameraAlignMalloc(size, align);
}

void MindVisionApi::CameraAlignFree(BYTE* membuffer)
{
    if (!membuffer || !ensureLoaded())
        return;
    g_api.CameraAlignFree(membuffer);
}

CameraSdkStatus MindVisionApi::CameraSetAeState(CameraHandle hCamera, BOOL bAeState)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSetAeState(hCamera, bAeState);
}

CameraSdkStatus MindVisionApi::CameraSetExposureTime(CameraHandle hCamera, double fExposureTime)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSetExposureTime(hCamera, fExposureTime);
}

CameraSdkStatus MindVisionApi::CameraSetAnalogGain(CameraHandle hCamera, INT iAnalogGain)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSetAnalogGain(hCamera, iAnalogGain);
}

CameraSdkStatus MindVisionApi::CameraSetGamma(CameraHandle hCamera, int iGamma)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSetGamma(hCamera, iGamma);
}

CameraSdkStatus MindVisionApi::CameraSetContrast(CameraHandle hCamera, int iContrast)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSetContrast(hCamera, iContrast);
}

CameraSdkStatus MindVisionApi::CameraSetTriggerMode(CameraHandle hCamera, int iModeSel)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSetTriggerMode(hCamera, iModeSel);
}

CameraSdkStatus MindVisionApi::CameraSaveParameter(CameraHandle hCamera, int iTeam)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSaveParameter(hCamera, iTeam);
}

CameraSdkStatus MindVisionApi::CameraSetIspOutFormat(CameraHandle hCamera, UINT uFormat)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSetIspOutFormat(hCamera, uFormat);
}

CameraSdkStatus MindVisionApi::CameraPlay(CameraHandle hCamera)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraPlay(hCamera);
}

CameraSdkStatus MindVisionApi::CameraStop(CameraHandle hCamera)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraStop(hCamera);
}

CameraSdkStatus MindVisionApi::CameraSoftTrigger(CameraHandle hCamera)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraSoftTrigger(hCamera);
}

CameraSdkStatus MindVisionApi::CameraGetImageBuffer(CameraHandle hCamera,
                                                    tSdkFrameHead* pFrameInfo,
                                                    BYTE** pbyBuffer,
                                                    UINT wTimes)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraGetImageBuffer(hCamera, pFrameInfo, pbyBuffer, wTimes);
}

CameraSdkStatus MindVisionApi::CameraReleaseImageBuffer(CameraHandle hCamera, BYTE* pbyBuffer)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraReleaseImageBuffer(hCamera, pbyBuffer);
}

CameraSdkStatus MindVisionApi::CameraImageProcess(CameraHandle hCamera,
                                                  BYTE* pbyIn,
                                                  BYTE* pbyOut,
                                                  tSdkFrameHead* pFrInfo)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraImageProcess(hCamera, pbyIn, pbyOut, pFrInfo);
}

CameraSdkStatus MindVisionApi::CameraImageOverlay(CameraHandle hCamera,
                                                  BYTE* pRgbBuffer,
                                                  tSdkFrameHead* pFrInfo)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraImageOverlay(hCamera, pRgbBuffer, pFrInfo);
}

CameraSdkStatus MindVisionApi::CameraFlipFrameBuffer(BYTE* pFrameBuffer,
                                                     tSdkFrameHead* pFrameHead,
                                                     int Flags)
{
    if (!ensureLoaded())
        return CAMERA_STATUS_NOT_INITIALIZED;
    return g_api.CameraFlipFrameBuffer(pFrameBuffer, pFrameHead, Flags);
}
