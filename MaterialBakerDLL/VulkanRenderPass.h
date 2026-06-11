#pragma once
#include "VkGuid.h"

struct VulkanRenderPass
{
    RenderPassGuid                       RenderPassId = VkGuid();
    ivec2                                RenderPassResolution = ivec2(INT32_MAX, INT32_MAX);
    VkRenderPass                         RenderPass = VK_NULL_HANDLE;
    Vector<VkFramebuffer>                FrameBufferList;
    Vector<Vector<VulkanSubPass>>        VulkanSubPassList;
    Vector<VkClearValue>                 ClearValueList;
    VkSampleCountFlagBits                SampleCount = VK_SAMPLE_COUNT_1_BIT;
    bool                                 UseCubeMapMultiView = false;
    bool                                 IsCubeMapRenderPass = false;
};