module;

#include <cstdint>

export module helios.engine.factory:RenderTarget;

import helios.ecs.entity;

import helios.engine.rendering.common.components;
import helios.engine.spatial.components;
import helios.engine.core.components;
import helios.engine.rendering.common.types;

import :ViewportFactory;

export namespace helios::engine::factory {


    template<typename TRenderHandles>
    class RenderTarget {

        using RenderTargetHandle = typename TRenderHandles::RenderTargetHandle;
        using EntityManager = ecs::entity::EntityManager<RenderTargetHandle>;
        using RenderTargetEntity = ecs::entity::Entity<EntityManager>;

        using Size2DComponent = helios::engine::spatial::components::Size2DComponent;
        using ClearComponent = helios::engine::rendering::common::components::ClearComponent;
        using ColorComponent = helios::engine::core::components::ColorComponent;
        using ClearFlags = helios::engine::rendering::common::types::ClearFlags;
        using Colors = helios::engine::rendering::common::types::Colors;
        RenderTargetEntity entity_;

        using Viewport = Viewport<TRenderHandles>;

        ecs::entity::EntityWorld& ecsWorld_;


    public:

        explicit RenderTarget(
            ecs::entity::EntityWorld& ecsWorld,
            RenderTargetEntity renderTargetEntity,
            const std::uint32_t width,
            const std::uint32_t height,
            const bool isWindowRenderTarget
        ) :
          ecsWorld_(ecsWorld),
          entity_(renderTargetEntity) {

            entity_.template add<Size2DComponent>(
                helios::math::vec2f{static_cast<float>(width), static_cast<float>(height)});
            entity_.template add<ClearComponent>(ClearFlags::Color);
            entity_.template add<ColorComponent>(Colors::Black);
            entity_.template add<RequestRenderTargetIdComponent>(isWindowRenderTarget);
        }

        /**
         * @brief Creates a viewport covering `rect` of this render target.
         *
         * @details Creation is delegated to ViewportFactory, which keeps the
         * invariants (active entity, render target binding) in one place.
         */
        Viewport addViewport(const helios::math::vec4f rect) {
            auto viewport = ViewportFactory(ecsWorld_).createViewport<TRenderHandles>(
                rect, entity_);
            return viewport;
        }

        RenderTargetEntity entity() const noexcept {
            return entity_;
        }

        RenderTargetHandle handle() const noexcept {
            return entity_.handle();
        }

    };

}