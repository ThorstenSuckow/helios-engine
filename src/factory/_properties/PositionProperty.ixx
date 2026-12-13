module;


export module helios.engine.factory:PositionProperty;

import helios.ecs.entity;
import helios.engine.core;
import helios.engine.spatial;
import helios.math;

export namespace helios::engine::factory {

    class PositionProperty {

        template<typename THandle>
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        template<typename TSpace>
        using Position3DComponent = helios::engine::spatial::components::Position3DComponent<TSpace>;

    public:

        template<typename THandle, typename TSpace>
        static void applyTo(Entity<THandle>& entity, helios::math::vec3f position) noexcept {
            auto& cmp = entity.template getOrAdd<Position3DComponent<TSpace>>(position);

            cmp.setValue(position);
        }


    };

}