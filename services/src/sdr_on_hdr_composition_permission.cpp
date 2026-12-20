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

#include "video_processing_server.h"
#include "algorithm_errors.h"
#include "accesstoken_kit.h"
#include "ipc_skeleton.h"

namespace OHOS::Media::VideoProcessingEngine {
ErrCode VideoProcessingServer::CheckSdrOnHdrCompositionPermission(bool& isSystemApp)
{
    isSystemApp = OHOS::Security::AccessToken::AccessTokenKit::IsSystemAppByFullTokenID(
        OHOS::IPCSkeleton::GetCallingFullTokenID());
    return VPE_ALGO_ERR_OK;
}
} // namespace OHOS::Media::VideoProcessingEngine
