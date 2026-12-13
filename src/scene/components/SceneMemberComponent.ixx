/**
 * @file SceneMemberComponent.ixx
 * @brief Binding component alias for scene rendering membership.
 */
module;


export module helios.engine.scene.components.SceneMemberComponent;

import helios.ecs.component;

using namespace helios::ecs::components;
export namespace helios::engine::scene::components {

    struct SceneMemberComponentTag;
    template<typename TRenderHandles>
    using SceneMemberComponent = BindingComponent<typename TRenderHandles::SceneHandle, SceneMemberComponentTag>;

}