module;

#include <cassert>
#include <optional>
#include <exception>


export module helios.engine.factory:Renderable;

import helios.ecs.entity;
import helios.engine.core;
import helios.engine.spatial;

import helios.engine.rendering.common.components;
import helios.engine.rendering.renderPass.types;

import :Shader;
import :Mesh;
import :Material;
import :InstanceBufferLayout;
import :TextureSet;
import :RenderPass;


export namespace helios::engine::factory {

    class Renderable {

        template<typename THandle>
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        using World = helios::engine::core::types::World;

        using WorldTransformComponent = helios::engine::spatial::components::TransformComponent<World>;

        template<typename TRenderHandles>
        using RenderPrototypeComponent = helios::engine::rendering::common::components::RenderPrototypeComponent<TRenderHandles>;

        template<typename TRenderHandles>
        using RenderPass = RenderPass<TRenderHandles>;

        template<typename TRenderHandles>
        using RenderPassBinding = helios::rendering::RenderPassBinding<TRenderHandles>;

    public:

        template<typename THandle, typename TRenderHandles>
        static void applyTo(
            Entity<THandle>& entity,
            const RenderPass<TRenderHandles>& renderPass,
            const Shader<TRenderHandles>& shader,
            const std::optional<Material<TRenderHandles>> material,
            const std::optional<Mesh<TRenderHandles>> mesh,
            const std::optional<typename TRenderHandles::TextureSetHandle> textureSetHandle,
            const std::optional<InstanceBufferLayout<TRenderHandles>> instanceBufferLayout
        ) noexcept {

            entity.template add<WorldTransformComponent>(1.0f);

            if (!material || !mesh) {
                assert(material && "Material must be provided when making an entity renderable.");
                assert(mesh && "Mesh must be provided when making an entity renderable.");
                std::terminate();
            }

            auto& cmp = entity.template add<RenderPrototypeComponent<TRenderHandles>>(
                RenderPassBinding<TRenderHandles>(renderPass.handle(), shader.handle()), material->handle(), mesh->handle()
            );

            if (textureSetHandle.has_value()) {
                cmp.setTextureSetHandle(textureSetHandle.value());
            }

            if (instanceBufferLayout) {
                cmp.setInstanceBufferLayoutHandle(instanceBufferLayout->handle());
            }
        }


    };

}