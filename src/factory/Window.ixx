module;

#include <cstdint>
#include <string>

export module helios.engine.factory:Window;

import helios.ecs.entity;
import helios.ecs.entity.EntityWorld;
import helios.engine.platform.window.components.WindowCreateRequestComponent;
import helios.engine.platform.window.types.WindowConfig;
import helios.engine.rendering.common.components;
import helios.math;

import :RenderTarget;
import :Viewport;
import :ViewportFactory;
import :RenderTargetFactory;

export namespace helios::engine::factory {


    template<typename TWindowHandle, typename TRenderHandles>
    class Window {

        using WindowCreateRequestComponent = helios::engine::platform::window::components::WindowCreateRequestComponent;
        using WindowConfig = helios::engine::platform::window::types::WindowConfig;
        using EntityManager = ecs::entity::EntityManager<TWindowHandle>;
        using WindowEntity = ecs::entity::Entity<EntityManager>;

        using RenderTargetEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::RenderTargetHandle>>;

        using RenderTargetBindingComponent = helios::engine::rendering::common::components::RenderTargetBindingComponent<TRenderHandles>;

        using RenderTargetFactory = RenderTargetFactory<TRenderHandles>;
        using RenderTarget = RenderTarget<TRenderHandles>;
        using Viewport = Viewport<TRenderHandles>;

        // lives as long as the EntityWorld; factories are created on demand
        ecs::entity::EntityWorld& ecsWorld_;

        WindowEntity windowEntity_;

        RenderTarget renderTarget_;

    public:

        explicit Window(
            ecs::entity::EntityWorld& ecsWorld,
            WindowEntity windowEntity,
            const std::string& title,
            const std::uint32_t width,
            const std::uint32_t height
        ) : ecsWorld_(ecsWorld),
            windowEntity_(windowEntity),
            renderTarget_(
                RenderTargetFactory(ecsWorld_)
                    .createRenderTarget(width, height, true)
            ) {

            windowEntity_.template add<
                WindowCreateRequestComponent
            >(WindowConfig{
                .title = title,
                .size = {static_cast<float>(width), static_cast<float>(height)},
                .aspectRatioNumer = 0,
                .aspectRatioDenom = 0,
                .vsyncEnabled = false
            });

            windowEntity_.template add<RenderTargetBindingComponent>(renderTarget_.handle());
        }

        Window& enforceAspectRatio(const float num, const float den) noexcept {
            auto& windowConfig = windowEntity_.track(
                windowEntity_.template get<WindowCreateRequestComponent>())->windowConfig;
            windowConfig.aspectRatioNumer = num;
            windowConfig.aspectRatioDenom = den;
            return *this;
        }

        Window& enableVSync(const bool enabled) noexcept {
            auto& windowConfig = windowEntity_.track(
                windowEntity_.template get<WindowCreateRequestComponent>())->windowConfig;
            windowConfig.vsyncEnabled = enabled;
            return *this;
        }

        /**
         * @brief Creates a viewport covering `rect` of this window's render target.
         *
         * @details Creation is delegated to ViewportFactory, which keeps the
         * invariants (active entity, render target binding) in one place.
         */
        Viewport addViewport(const helios::math::vec4f rect) {
            return renderTarget_.addViewport(rect);
        }

        RenderTarget renderTarget() const noexcept {
            return renderTarget_;
        }

        WindowEntity entity() const noexcept {
            return windowEntity_;
        }

        TWindowHandle handle() const noexcept {
            return windowEntity_.handle();
        }

    };

}