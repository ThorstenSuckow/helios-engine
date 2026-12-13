/**
 * @file SceneBindingComponent.ixx
 * @brief Common Binding component alias for entities associated with a scene.
 */
module;


export module helios.engine.scene.components.SceneBindingComponent;

import helios.ecs.component;

using namespace helios::ecs::components;
export namespace helios::engine::scene::components {

    struct SceneBindingComponentTag;
    template<typename TRenderHandles>
    using SceneBindingComponent = BindingComponent<typename TRenderHandles::SceneHandle, SceneBindingComponentTag>;

}