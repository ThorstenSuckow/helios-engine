/**
 * @file RenderHandles.ixx
 * @brief List of RenderHandles used throughout the rendering system for domain partitioning,
 */
module;


export module helios.engine.rendering.common.types:RenderHandles;

export namespace helios::rendering {

    template<
        typename TRenderTargetHandle,
        typename TViewportHandle,
        typename TSceneHandle,
        typename TCameraHandle,
        typename TShaderHandle,
        typename TMaterialHandle,
        typename TTextureHandle,
        typename TTextureSetHandle,
        typename TMeshHandle,
        typename TShaderMappingHandle,
        typename TInstanceBufferLayoutHandle,
        typename TRenderPassHandle
    >
    struct RenderHandles {
        using RenderTargetHandle = TRenderTargetHandle;
        using ViewportHandle = TViewportHandle;
        using TextureHandle = TTextureHandle;
        using TextureSetHandle = TTextureSetHandle;
        using ShaderHandle = TShaderHandle;
        using MaterialHandle = TMaterialHandle;
        using MeshHandle = TMeshHandle;
        using SceneHandle = TSceneHandle;
        using CameraHandle = TCameraHandle;
        using ShaderMappingHandle = TShaderMappingHandle;
        using InstanceBufferLayoutHandle = TInstanceBufferLayoutHandle;
        using RenderPassHandle = TRenderPassHandle;
    };


}