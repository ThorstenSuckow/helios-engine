/**
 * @file RenderTargetBindingComponent.ixx
 * @brief Binding component alias for renderTarget targets.
 */
module;


export module helios.engine.rendering.renderTarget.components:RenderTargetBindingComponent;

import helios.ecs.component;

export namespace helios::rendering {

    struct RenderTargetBindingComponentTag;
    template<typename TRenderHandles>
    using RenderTargetBindingComponent = helios::ecs::components::BindingComponent<typename TRenderHandles::RenderTargetHandle, RenderTargetBindingComponentTag>;

}