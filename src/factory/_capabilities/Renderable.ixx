module;

#include <cassert>
#include <optional>

export module helios.engine.factory:Renderable;

import helios.ecs.entity;
import helios.engine.core;
import helios.engine.spatial;

import helios.engine.rendering.common.components;

import :Shader;
import :Mesh;
import :Material;
import :InstanceBufferLayout;
import :Texture;

export namespace helios::engine::factory {

    class Renderable {

        template<typename THandle>
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        using World = helios::engine::core::types::World;

        using WorldTransformComponent = helios::engine::spatial::components::TransformComponent<World>;

        template<typename TRenderHandles>
        using RenderPrototypeComponent = helios::engine::rendering::common::components::RenderPrototypeComponent<TRenderHandles>;

    public:

        template<typename THandle, typename TRenderHandles>
        static void applyTo(
            Entity<THandle>& entity,
            Shader<TRenderHandles>& shader,
            Material<TRenderHandles>& material,
            Mesh<TRenderHandles>& mesh,
            std::optional<Texture<TRenderHandles>>& texture,
            std::optional<InstanceBufferLayout<TRenderHandles>>& instanceBufferLayout
        ) noexcept {

            entity.template add<WorldTransformComponent>(1.0f);


            auto& cmp = entity.template add<RenderPrototypeComponent<TRenderHandles>>(
                shader.handle(), material.handle(), mesh.handle()
            );

            if (texture) {
                cmp.setTextureHandle(texture->handle());
            }

            if (instanceBufferLayout) {
                cmp.setInstanceBufferLayoutHandle(instanceBufferLayout->handle());
            }
        }


    };

}