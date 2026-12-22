module;


export module helios.engine.rendering.texture.components:TextureBindingComponent;

import helios.ecs.component.components;

namespace {
    struct TextureBindingComponentDomain{};
    struct InTextureBindingComponentDomain{};
    struct OutTextureBindingComponentDomain{};
}

export namespace helios::rendering {

    template<typename TRenderHandles>
    using TextureBindingComponent = helios::ecs::components::BindingComponent<
        typename TRenderHandles::TextureHandle,
        TextureBindingComponentDomain
    >;

    template<typename TRenderHandles>
    using InTextureBindingComponent = helios::ecs::components::BindingComponent<
        typename TRenderHandles::TextureHandle,
        InTextureBindingComponentDomain
    >;

    template<typename TRenderHandles>
    using OutTextureBindingComponent = helios::ecs::components::BindingComponent<
        typename TRenderHandles::TextureHandle,
        OutTextureBindingComponentDomain
    >;


}