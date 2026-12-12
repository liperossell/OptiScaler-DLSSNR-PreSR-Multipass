#pragma once

#include "SysUtils.h"
#include <proxies/Nvngx_Proxy.h>
#include <upscalers/IFeature.h>
#include <proxies/Nvngx_RRDllProxy.h>

class DLSSDFeature : public virtual IFeature
{
  private:
    feature_version _version = { 0, 0, 0 };

  protected:
    NVSDK_NGX_Handle _dlssdHandle = {};
    NVSDK_NGX_Handle* _p_dlssdHandle = nullptr;
    // One flag per API. A shared flag makes the D3D12 bridge skip NVNGXProxy::InitDx12 after D3D11
    // already initialised, so every D3D12 accessor returns nullptr.
    inline static bool _dlssdInitedDx11 = false;
    inline static bool _dlssdInitedDx12 = false;
    inline static bool _dlssdInitedVk = false;
    bool _dlssdInited = false;

    // Custom DLSSD, nullptr for NVIDIA's
    Nvngx_RRDllProxy* _custom = nullptr;

    void ProcessEvaluateParams(NVSDK_NGX_Parameter* InParameters);
    void ProcessInitParams(NVSDK_NGX_Parameter* InParameters);
    void ReadVersion();

    float GetSharpness(const NVSDK_NGX_Parameter* InParameters);

  public:
    feature_version Version() override { return feature_version { _version.major, _version.minor, _version.patch }; }
    Upscaler GetUpscalerType() const override { return Upscaler::DLSSD; }

    DLSSDFeature(unsigned int handleId, NVSDK_NGX_Parameter* InParameters);

    ~DLSSDFeature();
};
