module;

#include <memory>

export module helios.engine.factory:InstanceBufferLayout;

import helios.ecs.entity;
import helios.engine.rendering.vertexInput;
import helios.engine.rendering.vertexInput.components;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class InstanceBufferLayout {

        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<typename TRenderHandles::InstanceBufferLayoutHandle>>;

        helios::engine::rendering::vertexInput::types::VertexBufferLayout vertexBufferLayout_;

        Entity entity_;

    public:

        explicit InstanceBufferLayout(
            Entity entity,
            const helios::engine::rendering::vertexInput::types::VertexBufferLayout&& vertexBufferLayout
        )
        : entity_(entity), vertexBufferLayout_(std::move(vertexBufferLayout)) {

            entity_.template getOrAdd<helios::engine::rendering::vertexInput::components::InstanceBufferLayoutComponent>(
                vertexBufferLayout);

        }


        [[nodiscard]] helios::engine::rendering::vertexInput::types::InstanceBufferLayout& instanceBufferLayout() noexcept {
            return vertexBufferLayout_;
        }

        [[nodiscard]] Entity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] typename TRenderHandles::InstanceBufferLayoutHandle handle() const noexcept {
            return entity_.handle();
        }
    };

}