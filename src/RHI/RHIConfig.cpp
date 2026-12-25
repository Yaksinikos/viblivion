// Engine glue: the ini setting that picks the RHI backend.
#include "RHI/RHI.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"


// [Display] bVkProfile: Vulkan per-frame profile (VkProfile.csv).
SettingT<INISettingCollection> bVkProfile("bVkProfile:Display", false);

SettingT<INISettingCollection> iRHIUploadRingMB("iRHIUploadRingMB:Display", 4);
SettingT<INISettingCollection> iRHIUploadRingMaxMB("iRHIUploadRingMaxMB:Display", 16);
SettingT<INISettingCollection> iRHIStagingMB("iRHIStagingMB:Display", 16);
SettingT<INISettingCollection> iRHIStagingMaxMB("iRHIStagingMaxMB:Display", 48);
SettingT<INISettingCollection> iRHIHeapBlockMB("iRHIHeapBlockMB:Display", 16);
SettingT<INISettingCollection> iRHIHeapKeepMB("iRHIHeapKeepMB:Display", 256);
SettingT<INISettingCollection> iRHIShaderCacheMB("iRHIShaderCacheMB:Display", 64);
SettingT<INISettingCollection> iRHIPipelineCacheMB("iRHIPipelineCacheMB:Display", 64);
SettingT<INISettingCollection> iRHIMaxPipelines("iRHIMaxPipelines:Display", 8192);
SettingT<INISettingCollection> iRHIWorkerThreads("iRHIWorkerThreads:Display", 1);
SettingT<INISettingCollection> iRHIQueueDepth("iRHIQueueDepth:Display", 2);
SettingT<INISettingCollection> iRHIUploadQueue("iRHIUploadQueue:Display", 0);

rhi::Limits rhi::GetConfiguredLimits()
{
    Limits k;
    k.uploadRingMB = iRHIUploadRingMB.uValue.u;
    k.uploadRingMaxMB = iRHIUploadRingMaxMB.uValue.u;
    k.stagingMB = iRHIStagingMB.uValue.u;
    k.stagingMaxMB = iRHIStagingMaxMB.uValue.u;
    k.heapBlockMB = iRHIHeapBlockMB.uValue.u;
    k.heapKeepMB = iRHIHeapKeepMB.uValue.u;
    k.shaderCacheMB = iRHIShaderCacheMB.uValue.u;
    k.pipelineCacheMB = iRHIPipelineCacheMB.uValue.u;
    k.maxPipelines = iRHIMaxPipelines.uValue.u;
    k.workerThreads = iRHIWorkerThreads.uValue.u;
    k.queueDepth = iRHIQueueDepth.uValue.u;
    k.uploadQueue = iRHIUploadQueue.uValue.u;
    return k;
}

bool rhi::IsProfilingConfigured()
{
    return bVkProfile.uValue.b;
}

rhi::Backend rhi::GetConfiguredBackend()
{
#if defined(VIBLIVION_DEKO3D)
    return BACKEND_DEKO3D;
#else
    return BACKEND_VULKAN;
#endif
}
