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
 
#ifndef OVERLAY_FOR_DUAL_LAYER_HDR_INPUT_INFO_H
#define OVERLAY_FOR_DUAL_LAYER_HDR_INPUT_INFO_H
 
#include "parcel.h"
#include "surface_buffer_info.h"
 
namespace OHOS {
 
// Input info for dual-layer HDR overlay blend.
struct OverlayForDualLayerHdrInputInfo : public Parcelable {
    SurfaceBufferInfo sourceImage;
    SurfaceBufferInfo sourceGainmap;
    SurfaceBufferInfo overlay;
    double hdrBrightnessRatio {0.0};
 
    bool ReadFromParcel(Parcel &parcel);
    virtual bool Marshalling(Parcel &parcel) const override;
    static OverlayForDualLayerHdrInputInfo *Unmarshalling(Parcel &parcel);
};
 
} // namespace OHOS
 
#endif // OVERLAY_FOR_DUAL_LAYER_HDR_INPUT_INFO_H