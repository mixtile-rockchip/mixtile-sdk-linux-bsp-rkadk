/*
 * Copyright (c) 2025 Rockchip, Inc. All Rights Reserved.
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#include <string.h>
#include "rkadk_scaler.h"
#include "rkadk_log.h"

#ifdef JPEG_SLICE
#include "libRkScalerApi.h"
#endif

#ifdef JPEG_SLICE
RKADK_S32 RKADK_ScalerInit(void **pCtx, RKADK_S32 cores) {
    if (*pCtx) {
        RKADK_LOGE("ctx has been created");
        return RKADK_FAILURE;
    }

    return RkScalerInit(pCtx, cores);
}

RKADK_S32 RKADK_ScalerProcessor(RKADK_SCALER_PARAMS *pScalerParams) {
    RkScalerContext context = NULL;
    RkScalerParams scalerParam;
    RK_U32 format;

    if (!pScalerParams)
        return RKADK_FAILURE;

    context = (RkScalerContext)pScalerParams->context;
    if (!context)
        return RKADK_FAILURE;

    if (pScalerParams->format == RKADK_SCALER_FMT_YUV420SP)
        format = SCALER_FMT_YUV420SP;
    else if (pScalerParams->format == RKADK_SCALER_FMT_YUV422SP)
        format = SCALER_FMT_YUV422SP;
    else {
        RKADK_LOGE("Unsupported format[%d]", pScalerParams->format);
        return RKADK_FAILURE;
    }

    memset(&scalerParam, 0, sizeof(RkScalerParams));
    scalerParam.nMethodLuma = SCALER_METHOD_BILINEAR;
    scalerParam.nMethodChrm = SCALER_METHOD_NEAREST;
    scalerParam.nCores = 1;
    scalerParam.nCallCnt = (RK_U32)pScalerParams->nCallCnt;
    scalerParam.nSrcFmt = format;
    scalerParam.nSrcWid = (RK_U32)pScalerParams->nSrcWid;
    scalerParam.nSrcHgt = (RK_U32)pScalerParams->nSrcHgt;
    scalerParam.nSrcWStrides[0] = (RK_U32)pScalerParams->nSrcWStrides[0];
    scalerParam.nSrcWStrides[1] = (RK_U32)pScalerParams->nSrcWStrides[1];
    scalerParam.nSrcHStrides[0] = (RK_U32)pScalerParams->nSrcHStrides[0];
    scalerParam.nSrcHStrides[1] = (RK_U32)pScalerParams->nSrcHStrides[1];
    scalerParam.pSrcBufs[0] = (RK_U8*)pScalerParams->pSrcBufs[0];
    scalerParam.pSrcBufs[1] = (RK_U8*)pScalerParams->pSrcBufs[1];
    scalerParam.pSrcBufs[2] = NULL;
    scalerParam.nDstFmt = format;
    scalerParam.nDstWid = (RK_U32)pScalerParams->nDstWid;
    scalerParam.nDstHgt = (RK_U32)pScalerParams->nDstHgt;
    scalerParam.nDstWStrides[0] = (RK_U32)pScalerParams->nDstWStrides[0];
    scalerParam.nDstWStrides[1] = (RK_U32)pScalerParams->nDstWStrides[1];
    scalerParam.nDstHStrides[0] = (RK_U32)pScalerParams->nDstHStrides[0];
    scalerParam.nDstHStrides[1] = (RK_U32)pScalerParams->nDstHStrides[1];
    scalerParam.pDstBufs[0] = (RK_U8*)pScalerParams->pDstBufs[0];
    scalerParam.pDstBufs[1] = (RK_U8*)pScalerParams->pDstBufs[1];
    scalerParam.pDstBufs[2] = NULL;

    return RkScalerProcessor(context, &scalerParam);
}

RKADK_S32 RKADK_ScalerDeinit(void *ctx) {
    if (!ctx)
         return RKADK_FAILURE;

    return RkScalerDeinit((RkScalerContext)ctx);
}
#endif
