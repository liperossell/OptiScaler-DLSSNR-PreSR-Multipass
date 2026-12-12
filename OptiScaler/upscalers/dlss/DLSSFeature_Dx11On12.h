#pragma once
#include <upscalers/IFeature_Dx11wDx12.h>

// DLSS across the D3D11 bridge. Neural Rendering only initialises on a D3D12 device.
class DLSSFeatureDx11On12 : public IFeature_Dx11wDx12
{
  public:
    Upscaler GetUpscalerType() const final { return Upscaler::DLSS_on12; }

    // customUpscaler is the name of a custom upscaler run by the DX12 feature, empty for the regular one
    DLSSFeatureDx11On12(unsigned int InHandleId, NVSDK_NGX_Parameter* InParameters,
                        const std::string& customUpscaler = "");
};
