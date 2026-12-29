module;

#include <cstdint>
#include <optional>
#include <cassert>
#include <exception>

export module helios.engine.factory:RenderTarget;

import helios.ecs.entity;

import helios.math;

import helios.engine.rendering.renderTarget.components;
import helios.engine.rendering.common.components;
import helios.engine.spatial.components;
import helios.engine.core.components;
import helios.engine.rendering.common.types;
import helios.engine.rendering.texture.components;

import :TextureFactory;
import :Texture;

export namespace helios::engine::factory {


    template<typename TRenderHandles>
    class RenderTarget {

        using RenderTargetHandle = typename TRenderHandles::RenderTargetHandle;
        using EntityManager = ecs::entity::EntityManager<RenderTargetHandle>;
        using RenderTargetEntity = ecs::entity::Entity<EntityManager>;

        using Size2DComponent = helios::engine::spatial::components::Size2DComponent;
        using ClearFlags = helios::engine::rendering::common::types::ClearFlags;
        using TextureBindingComponent = helios::rendering::TextureBindingComponent<TRenderHandles>;
        using Colors = helios::rendering::Colors;
        using RequestRenderTargetIdComponent = helios::rendering::RequestRenderTargetIdComponent;
        using RenderTargetBindingComponent = helios::rendering::RenderTargetBindingComponent<TRenderHandles>;

        RenderTargetEntity entity_;

        using Texture = Texture<TRenderHandles>;


        ecs::entity::EntityWorld& ecsWorld_;

        bool isWindowRenderTarget_ = false;

        std::optional<RenderTargetHandle> renderTargetHandle_;

        std::optional<Texture> texture_;

        float initialWidth_ = 0.0f;
        float initialHeight_ = 0.0f;

    public:

        explicit RenderTarget(
            ecs::entity::EntityWorld& ecsWorld,
            RenderTargetEntity renderTargetEntity,
            const std::uint32_t width,
            const std::uint32_t height,
            const bool isWindowRenderTarget
        ) :
            ecsWorld_(ecsWorld),
            entity_(renderTargetEntity),
            isWindowRenderTarget_(isWindowRenderTarget),
            initialWidth_(static_cast<float>(width)),
            initialHeight_(static_cast<float>(height)) {

            if (!isWindowRenderTarget) {
                texture_ = TextureFactory<TRenderHandles>(ecsWorld_).createTexture();
                texture_->entity().template add<RenderTargetBindingComponent>(entity_.handle());
                entity_.template add<TextureBindingComponent>(texture_->handle());
            }

            entity_.template add<Size2DComponent>(
                helios::math::vec2f{static_cast<float>(width), static_cast<float>(height)});
            entity_.template add<RequestRenderTargetIdComponent>(isWindowRenderTarget);
        }


        RenderTargetEntity entity() const noexcept {
            return entity_;
        }

        RenderTargetHandle handle() const noexcept {
            return entity_.handle();
        }

        RenderTarget& scale(float x, float y) noexcept {

            entity_.template getOrAdd<Size2DComponent>().setValue(
                {initialWidth_ * x, initialHeight_ * y}
            );
            return *this;
        }

        [[nodiscard]] std::optional<Texture> texture() const noexcept {
            return texture_;
        }

        [[nodiscard]] bool isWindowRenderTarget() const noexcept {
            return isWindowRenderTarget_;
        }
    };

}