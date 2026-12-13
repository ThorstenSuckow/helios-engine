/**
 * @file Velocity3DComponent.ixx
 * @brief Velocity component alias.
 */
module;

export module helios.engine.core.components:Velocity3DComponent;

import helios.engine.core.components.Vec3Component;

export namespace helios::engine::core::components {

    /**
     * @brief Domain marker for velocity component typing.
     */
    struct VelocityComponentDomain{};

    /**
     * @brief 3D velocity component alias.
     *
     * @tparam TOwnerHandle ECS handle type.
     * @tparam TArgs Optional component tags.
     */
    template<typename ... TArgs>
    using Velocity3DComponent = helios::engine::core::components::Vec3Component<VelocityComponentDomain, float, TArgs...>;


}