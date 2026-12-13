module;


export module helios.engine.factory:VelocityProperty;

import helios.ecs.entity;
import helios.engine.core;
import helios.engine.spatial;
import helios.math;

export namespace helios::engine::factory {

    class VelocityProperty {

        template<typename THandle>
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        template<typename TSpace>
        using Velocity3DComponent = helios::engine::core::components::Velocity3DComponent<TSpace>;

    public:

        template<typename THandle, typename TVelocitySpace>
        static void applyTo(Entity<THandle>& entity, helios::math::vec3f velocity) noexcept {
            auto& cmp = entity.template getOrAdd<Velocity3DComponent<TVelocitySpace>>(velocity);

            cmp.setValue(velocity);
        }


    };

}