#pragma once

#include "SysUtils.h"
#include <proxies/Nvngx_Proxy.h>
#include <upscalers/IFeature.h>

class DLSSFeature : public virtual IFeature
{
  private:
    feature_version _version = { 0, 0, 0 };

  protected:
    NVSDK_NGX_Handle _dlssHandle = {};
    NVSDK_NGX_Handle* _p_dlssHandle = nullptr;
    // One flag per API. A shared flag makes the D3D12 bridge skip NVNGXProxy::InitDx12 after D3D11
    // already initialised, so every D3D12 accessor returns nullptr.
    inline static bool _dlssInitedDx11 = false;
    inline static bool _dlssInitedDx12 = false;
    inline static bool _dlssInitedVk = false;
    bool _dlssInited = false;

    void ProcessEvaluateParams(NVSDK_NGX_Parameter* InParameters);
    void ProcessInitParams(NVSDK_NGX_Parameter* InParameters);
    // A custom NGX runtime has no snippet to ask, its file version is used instead
    void ReadVersion(const std::wstring& customDll = L"");

    void Shutdown();
    float GetSharpness(const NVSDK_NGX_Parameter* InParameters);

  public:
    feature_version Version() override { return feature_version { _version.major, _version.minor, _version.patch }; }
    Upscaler GetUpscalerType() const override { return Upscaler::DLSS; }

    DLSSFeature(unsigned int handleId, NVSDK_NGX_Parameter* InParameters);

    ~DLSSFeature();
};
