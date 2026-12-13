module;

#include <cassert>

export module helios.engine.factory:MotionBehavior;

import helios.ecs.entity;
import helios.engine.core;
import helios.engine.spatial;

export namespace helios::engine::factory {

    class MotionBehavior {

        template<typename THandle>
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        using Local = helios::engine::core::types::Local;

        using LocalVelocity3DComponent = helios::engine::core::components::Velocity3DComponent<Local>;
        using LocalPositionComponent = helios::engine::spatial::components::Position3DComponent<Local>;

    public:

        template<typename THandle>
        static void applyTo(Entity<THandle>& entity) noexcept {

            entity.template getOrAdd<LocalVelocity3DComponent>();
            entity.template getOrAdd<LocalPositionComponent>();
        }


    };

}