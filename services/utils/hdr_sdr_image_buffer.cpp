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

#include "hdr_sdr_image_buffer.h"
#include <memory>
#include "message_parcel.h"

namespace OHOS {
namespace {
bool WriteBuffer(Parcel &parcel, const sptr<SurfaceBuffer> &buffer)
{
    return buffer != nullptr &&
        buffer->WriteToMessageParcel(static_cast<MessageParcel&>(parcel)) == GSERROR_OK;
}

bool ReadBuffer(Parcel &parcel, sptr<SurfaceBuffer> &buffer)
{
    buffer = SurfaceBuffer::Create();
    return buffer != nullptr &&
        buffer->ReadFromMessageParcel(static_cast<MessageParcel&>(parcel)) == GSERROR_OK &&
        buffer->GetWidth() > 0 && buffer->GetHeight() > 0;
}

template<class T>
T *ReadInfo(Parcel &parcel)
{
    auto info = std::make_unique<T>();
    return info->ReadFromParcel(parcel) ? info.release() : nullptr;
}
} // namespace

bool EnhancedSdrImageBuffer::Marshalling(Parcel &parcel) const
{
    return parcel.WriteDouble(hdrBrightnessRatio) && WriteBuffer(parcel, sdr);
}

bool EnhancedSdrImageBuffer::ReadFromParcel(Parcel &parcel)
{
    return parcel.ReadDouble(hdrBrightnessRatio) && IsHdrBrightnessRatioValid(hdrBrightnessRatio) &&
        ReadBuffer(parcel, sdr);
}

EnhancedSdrImageBuffer *EnhancedSdrImageBuffer::Unmarshalling(Parcel &parcel)
{
    return ReadInfo<EnhancedSdrImageBuffer>(parcel);
}

bool HdrImageBuffer::IsValid(Type expected) const
{
    if (type != expected || (type != Type::SINGLE && type != Type::DUAL) ||
        images.size() != static_cast<size_t>(type)) {
        return false;
    }
    return images[0] != nullptr && (type == Type::SINGLE || images[1] != nullptr);
}

bool HdrImageBuffer::Marshalling(Parcel &parcel) const
{
    if (!IsValid(type) || !parcel.WriteUint32(static_cast<uint32_t>(type))) {
        return false;
    }
    for (const auto &image : images) {
        if (!WriteBuffer(parcel, image)) {
            return false;
        }
    }
    return true;
}

bool HdrImageBuffer::ReadFromParcel(Parcel &parcel)
{
    uint32_t count = 0;
    if (!parcel.ReadUint32(count) ||
        (count != static_cast<uint32_t>(Type::SINGLE) && count != static_cast<uint32_t>(Type::DUAL))) {
        return false;
    }
    std::vector<sptr<SurfaceBuffer>> buffers(count);
    for (auto &image : buffers) {
        if (!ReadBuffer(parcel, image)) {
            return false;
        }
    }
    type = static_cast<Type>(count);
    images.swap(buffers);
    return true;
}

HdrImageBuffer *HdrImageBuffer::Unmarshalling(Parcel &parcel)
{
    return ReadInfo<HdrImageBuffer>(parcel);
}
} // namespace OHOS
