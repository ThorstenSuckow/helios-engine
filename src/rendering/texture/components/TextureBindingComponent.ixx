module;


export module helios.engine.rendering.texture.components:TextureBindingComponent;

import helios.ecs.component.components;


export namespace helios::rendering {

    struct TextureBindingComponentDomain{};

    template<typename TRenderHandles>
    using TextureBindingComponent = helios::ecs::components::BindingComponent<
        typename TRenderHandles::TextureHandle,
        TextureBindingComponentDomain
    >;




}