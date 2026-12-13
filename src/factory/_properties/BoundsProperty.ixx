module;


export module helios.engine.factory:BoundsProperty;

import helios.ecs.entity;
import helios.engine.core;
import helios.engine.spatial;
import helios.math;

export namespace helios::engine::factory {

    class BoundsProperty {

        template<typename THandle>
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        using World = helios::engine::core::types::World;
        using Local = helios::engine::core::types::Local;

        using LocalBoundsComponent = helios::engine::spatial::components::BoundsComponent<Local>;
        using WorldBoundsComponent = helios::engine::spatial::components::BoundsComponent<World>;

    public:

        template<typename THandle>
        static void applyTo(Entity<THandle>& entity, helios::math::aabbf boundsData) noexcept {
            entity.template getOrAdd<LocalBoundsComponent>(boundsData);
            entity.template getOrAdd<WorldBoundsComponent>();

        }


    };

}