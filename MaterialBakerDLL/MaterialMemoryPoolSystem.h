#pragma once
#include "Platform.h"
#include "BufferSystem.h"
#include "RenderStruct.h"
#include "MaterialMemoryPoolSystem.h"

struct TextureMetadataHeader
{
    uint32 Width = 0;
    uint32 Height = 0;
    uint32 Depth = 0;
    uint32 MipLevels = 1;
    uint32 LayerCount = 1; // 1 = 2D, 6 = Cubemap
    uint32 Format = 1;
    uint32 Type = 0; // 0 = 2D, 1 = Cube
    uint32 ArrayIndex = 0; // Index into the correct sampler array
};

enum MaterialBakerMemoryPoolTypes
{
    BakerMaterialBuffer,
    BakerTexture2DMetadataBuffer,
    //BakerTexture3DMetadataBuffer,
    //BakerTextureCubeMapMetadataBuffer,
    BakerEndofPool
};

struct MaterialBakerBufferHeader
{
    uint64 MaterialOffset = UINT64_MAX;
    uint32 MaterialCount = UINT32_MAX;
    uint32 MaterialSize = UINT32_MAX;
    uint64 Texture2DOffset = UINT64_MAX;
    uint32 Texture2DCount = UINT32_MAX;
    uint32 Texture2DSize = UINT32_MAX;
    //uint64 Texture3DOffset = UINT64_MAX;
    //uint32 Texture3DCount = UINT32_MAX;
    //uint32 Texture3DSize = UINT32_MAX;
    //uint64 TextureCubeMapOffset = UINT64_MAX;
    //uint32 TextureCubeMapCount = UINT32_MAX;
    //uint32 TextureCubeMapSize = UINT32_MAX;
};

struct MemoryPoolSubBufferHeader
{
    uint32					ActiveCount = UINT32_MAX;
    size_t					Offset = UINT32_MAX;
    uint32					Count = UINT32_MAX;
    uint32					Size = UINT32_MAX;
    Vector<byte>			IsActive;         // 0 = inactive, 1 = active
    Vector<uint32>			FreeIndices;
    bool					IsDirty = true;
};

struct ImportMaterialShader
{
    vec3  Albedo;
    vec3  SheenColor;
    vec3  SubSurfaceScatteringColor;
    vec3  Emission;
    float ClearcoatTint;
    float Metallic;
    float Roughness;
    float AmbientOcclusion;
    float ClearcoatStrength;
    float ClearcoatRoughness;
    float SheenIntensity;
    float Thickness;
    float Anisotropy;
    float AnisotropyRotation;
    float NormalStrength;
    float HeightScale;
    float Height;
    float Alpha;

    uint AlbedoMap;
    uint MetallicMap;
    uint RoughnessMap;
    uint ThicknessMap;
    uint SubSurfaceScatteringColorMap;
    uint SheenMap;
    uint ClearCoatMap;
    uint AnisotropyMap;
    uint AmbientOcclusionMap;
    uint NormalMap;
    uint AlphaMap;
    uint EmissionMap;
    uint HeightMap;
};

class MaterialMemoryPoolSystem
{
public:
    static MaterialMemoryPoolSystem& Get();

private:
    MaterialMemoryPoolSystem() = default;
    ~MaterialMemoryPoolSystem() = default;
    MaterialMemoryPoolSystem(const MaterialMemoryPoolSystem&) = delete;
    MaterialMemoryPoolSystem& operator=(const MaterialMemoryPoolSystem&) = delete;
    MaterialMemoryPoolSystem(MaterialMemoryPoolSystem&&) = delete;
    MaterialMemoryPoolSystem& operator=(MaterialMemoryPoolSystem&&) = delete;

    void													              UpdateMemoryPoolHeader(MaterialBakerMemoryPoolTypes memoryPoolType, uint32 newPoolSize);
    void													              ResizeMemoryPool(MaterialBakerMemoryPoolTypes memoryPoolToUpdate, uint32 resizeCount);
    void													              CreateMaterialBakerBindlessDescriptorSet();

public:
    static constexpr size_t									              BakerMaterialCapacity = 1;
    static constexpr size_t									              BakerTexture2DCapacity = 20;
    static constexpr size_t									              BakerTexture3DCapacity = 4;
    static constexpr size_t									              BakerTextureCubeMapCapacity = 4;

    static constexpr uint									              BakerMaterialDescriptorBinding = 0;
    static constexpr uint									              BakerTexture2DBinding = 1;
    //static constexpr uint									              BakerTexture3DBinding = 2;
    //static constexpr uint									              BakerTextureCubeMapBinding = 3;

    void*                                                                 MaterialBufferPtr = nullptr;
    bool													              IsHeaderDirty = true;
    bool													              IsDescriptorSetDirty = true;

    VkDescriptorPool										              MaterialBakerBindlessPool = VK_NULL_HANDLE;
    VkDescriptorSet											              MaterialBakerBindlessDescriptorSet = VK_NULL_HANDLE;
    VkDescriptorSetLayout									              MaterialBakerBindlessDescriptorSetLayout = VK_NULL_HANDLE;

    uint32                                                                MaterialBakerBufferId = UINT32_MAX;
    size_t													              MaterialMemoryPoolSize = UINT32_MAX;
    UnorderedMap<MaterialBakerMemoryPoolTypes, MemoryPoolSubBufferHeader> MemorySubPoolHeader;
    MaterialBakerBufferHeader									          MaterialPoolHeader;
    Vector<byte>											              MaterialBufferMemoryPool;

    DLL_EXPORT void											              StartUp();
    DLL_EXPORT uint32										              AllocateObject(MaterialBakerMemoryPoolTypes memoryPoolToUpdate);
    DLL_EXPORT void											              UpdateMemoryPool(Vector<VulkanPipeline>& pipelineList);
    DLL_EXPORT ImportMaterialShader&                                      UpdateMaterial(uint32 index);
    DLL_EXPORT void											              UpdateTextureDescriptorSet(Texture& texture, uint binding);
    DLL_EXPORT void											              UpdateDataBufferDescriptorSet(uint32 vulkanBufferIndex, uint binding);
    DLL_EXPORT void											              FreeObject(MaterialBakerMemoryPoolTypes memoryPoolToUpdate, uint32 index);
    DLL_EXPORT void                                                       BakerResetMemoryPool();

};
extern DLL_EXPORT MaterialMemoryPoolSystem& materialMemoryPoolSystem;
inline MaterialMemoryPoolSystem& MaterialMemoryPoolSystem::Get()
{
    static MaterialMemoryPoolSystem instance;
    return instance;
}

#ifdef __cplusplus
extern "C" {
#endif
    DLL_EXPORT void											              MaterialMemoryPoolSystem_StartUp();
    DLL_EXPORT uint32										              MaterialMemoryPoolSystem_AllocateObject(MaterialBakerMemoryPoolTypes memoryPoolToUpdate);
    DLL_EXPORT void											              MaterialMemoryPoolSystem_UpdateMemoryPool(Vector<VulkanPipeline>& pipelineList);
    DLL_EXPORT ImportMaterialShader&                                      MaterialMemoryPoolSystem_UpdateMaterial(uint32 index);
    DLL_EXPORT void											              MaterialMemoryPoolSystem_UpdateTextureDescriptorSet(Texture& texture, uint binding);
    DLL_EXPORT void											              MaterialMemoryPoolSystem_UpdateDataBufferDescriptorSet(uint32 vulkanBufferIndex, uint binding);
    DLL_EXPORT void											              MaterialMemoryPoolSystem_FreeObject(MaterialBakerMemoryPoolTypes memoryPoolToUpdate, uint32 index);
    DLL_EXPORT void                                                       MaterialMemoryPoolSystem_BakerResetMemoryPool();
#ifdef __cplusplus
}
#endif