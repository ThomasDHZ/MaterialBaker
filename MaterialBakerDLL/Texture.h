#pragma once
#include "TypeDef.h"

struct TextureLoader
{
    Vector<String> TextureFilePath;
    VkGuid TextureId;
    VkFormat TextureByteFormat;
    VkImageAspectFlags ImageType;
    TextureTypeEnum TextureType;
    VkSamplerCreateInfo SamplerCreateInfo;
    uint32 MipMapCount;
    bool UsingSRGBFormat;
    bool IsSkyBox;
};


struct Texture
{
    TextureGuid           textureGuid = TextureGuid();
    size_t                textureIndex = SIZE_MAX;
    size_t                bindlessTextureIndex = SIZE_MAX;
    int                   width = 1;
    int                   height = 1;
    int                   depth = 1;
    uint32                mipMapLevels = 0;

    VkImage               textureImage = VK_NULL_HANDLE;
    Vector<VkImageView>   textureViewList;
    VkImageView           RenderedCubeMapView = VK_NULL_HANDLE;
    VkImageView           AttachmentArrayView = VK_NULL_HANDLE;
    VkSampler             textureSampler = VK_NULL_HANDLE;
    VkDescriptorSet       ImGuiDescriptorSet = VK_NULL_HANDLE;
    VmaAllocation         TextureAllocation = VK_NULL_HANDLE;

    TextureUsageEnum      textureUsage = TextureUsageEnum::kUse_Undefined;
    TextureTypeEnum       textureType = TextureTypeEnum::TextureType_UNKNOWN;
    VkFormat              textureByteFormat = VK_FORMAT_UNDEFINED;
    VkImageLayout         textureImageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT;
    ColorChannelUsed      colorChannels = ColorChannelUsed::ChannelRGBA;
};