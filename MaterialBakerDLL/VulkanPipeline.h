#pragma once
#include "VkGuid.h"

struct VulkanPipeline
{
    VkGuid RenderPipelineId;
    VkPipeline Pipeline = VK_NULL_HANDLE;
    VkPipelineCache PipelineCache = VK_NULL_HANDLE;
    VkPipelineLayout PipelineLayout = VK_NULL_HANDLE;
    Vector<VkDescriptorSetLayout> DescriptorSetLayoutList = Vector<VkDescriptorSetLayout>();
    Vector<VkDescriptorSet> DescriptorSetList = Vector<VkDescriptorSet>();
};