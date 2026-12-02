/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
 
#include "overlay_for_single_layer_hdr_input_info.h"
#include "overlay_for_single_layer_hdr_output_info.h"
#include "overlay_for_dual_layer_hdr_input_info.h"
#include "overlay_for_dual_layer_hdr_output_info.h"
 
#include "vpe_log.h"
 
using namespace OHOS;
 
namespace {
// Helper to marshal a nested SurfaceBufferInfo. Marshalling requires a non-null surfacebuffer;
// SurfaceBufferInfo::Marshalling returns false when surfacebuffer is null, so guard accordingly.
bool WriteSurfaceBufferInfo(Parcel &parcel, const SurfaceBufferInfo &info)
{
    // SurfaceBufferInfo::Marshalling returns false when surfacebuffer is null. To allow IPC transfer
    // of structures that may have null buffer (e.g. output structures filled by server), write a
    // presence flag first.
    bool hasBuffer = info.surfacebuffer != nullptr;
    if (!parcel.WriteBool(hasBuffer)) {
        VPE_LOGE("Write hasBuffer failed");
        return false;
    }
    if (!hasBuffer) {
        return true;
    }
    return info.Marshalling(parcel);
}
 
bool ReadSurfaceBufferInfo(Parcel &parcel, SurfaceBufferInfo &info)
{
    bool hasBuffer = false;
    if (!parcel.ReadBool(hasBuffer)) {
        VPE_LOGE("Read hasBuffer failed");
        return false;
    }
    if (!hasBuffer) {
        return true;
    }
    return info.ReadFromParcel(parcel);
}
} // namespace
 
// ===== OverlayForSingleLayerHdrInputInfo =====
bool OverlayForSingleLayerHdrInputInfo::ReadFromParcel(Parcel &parcel)
{
    bool ret = ReadSurfaceBufferInfo(parcel, sourceImage) && ReadSurfaceBufferInfo(parcel, overlay) &&
        parcel.ReadDouble(hdrBrightnessRatio);
    CHECK_AND_RETURN_RET_LOG(ret, false, "Read OverlayForSingleLayerHdrInputInfo from parcel failed");
    return true;
}
 
bool OverlayForSingleLayerHdrInputInfo::Marshalling(Parcel &parcel) const
{
    bool ret = WriteSurfaceBufferInfo(parcel, sourceImage) && WriteSurfaceBufferInfo(parcel, overlay) &&
        parcel.WriteDouble(hdrBrightnessRatio);
    CHECK_AND_RETURN_RET_LOG(ret, false, "Write OverlayForSingleLayerHdrInputInfo to parcel failed");
    return true;
}
 
OverlayForSingleLayerHdrInputInfo *OverlayForSingleLayerHdrInputInfo::Unmarshalling(Parcel &parcel)
{
    OverlayForSingleLayerHdrInputInfo *info = new (std::nothrow) OverlayForSingleLayerHdrInputInfo();
    if (info == nullptr) [[unlikely]] {
        return nullptr;
    }
    if (!info->ReadFromParcel(parcel)) [[unlikely]] {
        delete info;
        return nullptr;
    }
    return info;
}
 
// ===== OverlayForSingleLayerHdrOutputInfo =====
bool OverlayForSingleLayerHdrOutputInfo::ReadFromParcel(Parcel &parcel)
{
    bool ret = ReadSurfaceBufferInfo(parcel, destinationImage);
    CHECK_AND_RETURN_RET_LOG(ret, false, "Read OverlayForSingleLayerHdrOutputInfo from parcel failed");
    return true;
}
 
bool OverlayForSingleLayerHdrOutputInfo::Marshalling(Parcel &parcel) const
{
    bool ret = WriteSurfaceBufferInfo(parcel, destinationImage);
    CHECK_AND_RETURN_RET_LOG(ret, false, "Write OverlayForSingleLayerHdrOutputInfo to parcel failed");
    return true;
}
 
OverlayForSingleLayerHdrOutputInfo *OverlayForSingleLayerHdrOutputInfo::Unmarshalling(Parcel &parcel)
{
    OverlayForSingleLayerHdrOutputInfo *info = new (std::nothrow) OverlayForSingleLayerHdrOutputInfo();
    if (info == nullptr) [[unlikely]] {
        return nullptr;
    }
    if (!info->ReadFromParcel(parcel)) [[unlikely]] {
        delete info;
        return nullptr;
    }
    return info;
}
 
// ===== OverlayForDualLayerHdrInputInfo =====
bool OverlayForDualLayerHdrInputInfo::ReadFromParcel(Parcel &parcel)
{
    bool ret = ReadSurfaceBufferInfo(parcel, sourceImage) && ReadSurfaceBufferInfo(parcel, sourceGainmap) &&
        ReadSurfaceBufferInfo(parcel, overlay) && parcel.ReadDouble(hdrBrightnessRatio);
    CHECK_AND_RETURN_RET_LOG(ret, false, "Read OverlayForDualLayerHdrInputInfo from parcel failed");
    return true;
}
 
bool OverlayForDualLayerHdrInputInfo::Marshalling(Parcel &parcel) const
{
    bool ret = WriteSurfaceBufferInfo(parcel, sourceImage) && WriteSurfaceBufferInfo(parcel, sourceGainmap) &&
        WriteSurfaceBufferInfo(parcel, overlay) && parcel.WriteDouble(hdrBrightnessRatio);
    CHECK_AND_RETURN_RET_LOG(ret, false, "Write OverlayForDualLayerHdrInputInfo to parcel failed");
    return true;
}
 
OverlayForDualLayerHdrInputInfo *OverlayForDualLayerHdrInputInfo::Unmarshalling(Parcel &parcel)
{
    OverlayForDualLayerHdrInputInfo *info = new (std::nothrow) OverlayForDualLayerHdrInputInfo();
    if (info == nullptr) [[unlikely]] {
        return nullptr;
    }
    if (!info->ReadFromParcel(parcel)) [[unlikely]] {
        delete info;
        return nullptr;
    }
    return info;
}
 
// ===== OverlayForDualLayerHdrOutputInfo =====
bool OverlayForDualLayerHdrOutputInfo::ReadFromParcel(Parcel &parcel)
{
    bool ret = ReadSurfaceBufferInfo(parcel, destinationImage) &&
        ReadSurfaceBufferInfo(parcel, destinationGainmap);
    CHECK_AND_RETURN_RET_LOG(ret, false, "Read OverlayForDualLayerHdrOutputInfo from parcel failed");
    return true;
}
 
bool OverlayForDualLayerHdrOutputInfo::Marshalling(Parcel &parcel) const
{
    bool ret = WriteSurfaceBufferInfo(parcel, destinationImage) &&
        WriteSurfaceBufferInfo(parcel, destinationGainmap);
    CHECK_AND_RETURN_RET_LOG(ret, false, "Write OverlayForDualLayerHdrOutputInfo to parcel failed");
    return true;
}
 
OverlayForDualLayerHdrOutputInfo *OverlayForDualLayerHdrOutputInfo::Unmarshalling(Parcel &parcel)
{
    OverlayForDualLayerHdrOutputInfo *info = new (std::nothrow) OverlayForDualLayerHdrOutputInfo();
    if (info == nullptr) [[unlikely]] {
        return nullptr;
    }
    if (!info->ReadFromParcel(parcel)) [[unlikely]] {
        delete info;
        return nullptr;
    }
    return info;
}