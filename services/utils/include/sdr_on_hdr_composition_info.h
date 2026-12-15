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

#ifndef VPE_SDR_ON_HDR_COMPOSITION_INFO_H
#define VPE_SDR_ON_HDR_COMPOSITION_INFO_H

#include <cstdint>
#include <vector>
#include "parcel.h"
#include "surface_buffer.h"

namespace OHOS {
struct HdrImage : public Parcelable {
    enum class Type : uint32_t { SINGLE = 1, DUAL = 2 };
    Type type {Type::SINGLE};
    // Single: HDR. Dual: SDR followed by gainmap.
    std::vector<sptr<SurfaceBuffer>> images;
    HdrImage() = default;
    explicit HdrImage(const sptr<SurfaceBuffer>& image) : images { image } {}
    HdrImage(const sptr<SurfaceBuffer>& base, const sptr<SurfaceBuffer>& gainmap)
        : type(Type::DUAL), images { base, gainmap } {}

    bool IsValid(Type expected) const;

    bool ReadFromParcel(Parcel &parcel);
    bool Marshalling(Parcel &parcel) const override;
    static HdrImage *Unmarshalling(Parcel &parcel);
};

struct ForegroundImageInfo : public Parcelable {
    sptr<SurfaceBuffer> sdr;
    double hdrBrightnessRatio {1.0};

    ForegroundImageInfo() = default;
    ForegroundImageInfo(const sptr<SurfaceBuffer>& image, double ratio) : sdr(image), hdrBrightnessRatio(ratio) {}

    bool ReadFromParcel(Parcel &parcel);
    bool Marshalling(Parcel &parcel) const override;
    static ForegroundImageInfo *Unmarshalling(Parcel &parcel);
};

inline bool IsValidSdrOnHdrComposition(const HdrImage& input, const ForegroundImageInfo& foreground,
    const HdrImage& output)
{
    return input.IsValid(input.type) && output.IsValid(input.type) &&
        foreground.sdr != nullptr && foreground.hdrBrightnessRatio >= 1.0;
}
} // namespace OHOS
#endif // VPE_SDR_ON_HDR_COMPOSITION_INFO_H
