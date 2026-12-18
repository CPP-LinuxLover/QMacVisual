#pragma once

#include <QString>
// MindVision headers use Windows base types (BYTE/BOOL/INT/UINT...).
#include "MvWinCompat.h"
#include "CameraDefine.h"
#include "CameraStatus.h"

// Dynamically loaded MindVision camera SDK facade.
// The application and plugins do not link MVCAMSDK_X64.lib directly, so the
// executable/plugin can start even when MVCAMSDK_X64.dll is not installed.
class MindVisionApi
{
public:
    static bool isAvailable();
    static QString lastError();
    static QString libraryPath();

    static CameraSdkStatus CameraEnumerateDevice(tSdkCameraDevInfo* pCameraList, INT* piNums);
    static CameraSdkStatus CameraInit(tSdkCameraDevInfo* pCameraInfo,
                                      int emParamLoadMode,
                                      int emTeam,
                                      CameraHandle* pCameraHandle);
    static CameraSdkStatus CameraUnInit(CameraHandle hCamera);
    static CameraSdkStatus CameraGetCapability(CameraHandle hCamera,
                                               tSdkCameraCapbility* pCameraInfo);
    static BYTE* CameraAlignMalloc(int size, int align);
    static void CameraAlignFree(BYTE* membuffer);

    static CameraSdkStatus CameraSetAeState(CameraHandle hCamera, BOOL bAeState);
    static CameraSdkStatus CameraSetExposureTime(CameraHandle hCamera, double fExposureTime);
    static CameraSdkStatus CameraSetAnalogGain(CameraHandle hCamera, INT iAnalogGain);
    static CameraSdkStatus CameraSetGamma(CameraHandle hCamera, int iGamma);
    static CameraSdkStatus CameraSetContrast(CameraHandle hCamera, int iContrast);
    static CameraSdkStatus CameraSetTriggerMode(CameraHandle hCamera, int iModeSel);
    static CameraSdkStatus CameraSaveParameter(CameraHandle hCamera, int iTeam);
    static CameraSdkStatus CameraSetIspOutFormat(CameraHandle hCamera, UINT uFormat);

    static CameraSdkStatus CameraPlay(CameraHandle hCamera);
    static CameraSdkStatus CameraStop(CameraHandle hCamera);
    static CameraSdkStatus CameraSoftTrigger(CameraHandle hCamera);
    static CameraSdkStatus CameraGetImageBuffer(CameraHandle hCamera,
                                                tSdkFrameHead* pFrameInfo,
                                                BYTE** pbyBuffer,
                                                UINT wTimes);
    static CameraSdkStatus CameraReleaseImageBuffer(CameraHandle hCamera, BYTE* pbyBuffer);
    static CameraSdkStatus CameraImageProcess(CameraHandle hCamera,
                                              BYTE* pbyIn,
                                              BYTE* pbyOut,
                                              tSdkFrameHead* pFrInfo);
    static CameraSdkStatus CameraImageOverlay(CameraHandle hCamera,
                                              BYTE* pRgbBuffer,
                                              tSdkFrameHead* pFrInfo);
    static CameraSdkStatus CameraFlipFrameBuffer(BYTE* pFrameBuffer,
                                                 tSdkFrameHead* pFrameHead,
                                                 int Flags);
};
