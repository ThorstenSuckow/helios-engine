module;

export module helios.engine.rendering.renderPass.types:RenderPass;

import :RenderPassType;


export namespace helios::rendering {

    template<typename TRenderHandles>
    struct RenderPass {

        using RenderPassHandle = TRenderHandles::RenderPassHandle;
        using TextureHandle = TRenderHandles::TextureHandle;

        RenderPassHandle* handle;

        RenderPassType type;

        TextureHandle* in = nullptr;
        TextureHandle* out = nullptr;
    };
}