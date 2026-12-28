module;


export module helios.engine.rendering.viewport.components:ViewportBindingComponent;

import helios.ecs;

export namespace helios::rendering {

    struct ViewportBindingDomain{};

    template<typename TRenderHandles>
    using ViewportBindingComponent = ecs::components::BindingComponent<typename TRenderHandles::ViewportHandle, ViewportBindingDomain>;
}