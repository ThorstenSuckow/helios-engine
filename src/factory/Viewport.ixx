module;

#include <stdexcept>
#include <optional>
#include <cassert>
#include <exception>

export module helios.engine.factory:Viewport;


import :Scene;
import :PerspectiveCamera;
import :OrthographicCamera;
import :CameraFactory;

import helios.ecs.entity;
import helios.engine.rendering.common.components;
import helios.engine.rendering.common.types;
import helios.engine.core.components;
import helios.engine.spatial.components;
import helios.math;
import helios.core.log;

#define HELIOS_LOG_SCOPE "helios::engine::factory::Viewport"
export namespace helios::engine::factory {

    /**
     * @brief Configuration handle for a viewport entity.
     *
     */
    template<typename TRenderHandles>
    class Viewport {


        static inline const helios::core::log::Logger& logger_ = helios::core::log::LogManager::loggerForScope(
            HELIOS_LOG_SCOPE
        );

        using ViewportHandle = typename TRenderHandles::ViewportHandle;
        using EntityWorld = helios::ecs::entity::EntityWorld;
        using ViewportEntity = ecs::entity::Entity<ecs::entity::EntityManager<ViewportHandle>>;


        ViewportHandle handle_;

        EntityWorld* ecsWorld_;

    public:
        explicit Viewport(EntityWorld& ecsWorld, ViewportHandle viewportHandle)
        : handle_(viewportHandle), ecsWorld_(&ecsWorld) {
        }

    public:

        [[nodiscard]] Scene<TRenderHandles> scene() const noexcept {

            using SceneBindingComponent = helios::engine::scene::components::SceneBindingComponent<TRenderHandles>;
            using SceneHandle = typename TRenderHandles::SceneHandle;

            auto* sbc = entity().template get<SceneBindingComponent>();
            if (!sbc) {
                return Scene<TRenderHandles>(ecsWorld_, SceneHandle{});
            }

            return Scene<TRenderHandles>(ecsWorld_, sbc->targetHandle());
        }

        Viewport& setScene(Scene<TRenderHandles>& scene) {

            using SceneBindingComponent = helios::engine::scene::components::SceneBindingComponent<TRenderHandles>;

            entity().template getOrAdd<SceneBindingComponent>(scene->handle());
            return *this;
        }

        Viewport& setRect(helios::math::vec4f rect) noexcept {

            using RectComponent = helios::engine::spatial::components::RectComponent;

            auto& rectComp = entity().template getOrAdd<RectComponent>();
            entity().track(&rectComp)->setValue(rect);

            return *this;
        }

        [[nodiscard]] const rendering::common::types::ClearFlags* clearFlags() const noexcept {
            using ClearComponent = helios::engine::rendering::common::components::ClearComponent;
            using ClearFlags = helios::engine::rendering::common::types::ClearFlags;

            auto* cbc = entity().template get<ClearComponent>();

            return cbc ? &cbc->flags : nullptr;
        }

        [[nodiscard]] const helios::math::vec4f* backgroundColor() const noexcept {
            using ColorComponent = helios::engine::core::components::ColorComponent;
            using Colors = helios::rendering::Colors;

            auto* cc = entity().template get<ColorComponent>();

            return cc ? &cc->value() : nullptr;
        }

        Viewport& setClearFlags(helios::engine::rendering::common::types::ClearFlags flags) noexcept {

            using ClearComponent = helios::engine::rendering::common::components::ClearComponent;
            using ClearFlags = helios::engine::rendering::common::types::ClearFlags;

            auto viewport = entity();

            auto& clearComp = viewport.template getOrAdd<ClearComponent>();
            viewport.track(&clearComp)->flags = flags;

            return *this;
        }

        Viewport& setBackgroundColor(helios::math::vec4f color) noexcept {
            using ColorComponent = helios::engine::core::components::ColorComponent;

            auto viewport = entity();
            auto& colorComp = viewport.template getOrAdd<ColorComponent>();
            viewport.track(&colorComp)->setValue(color);

            return *this;
        }

        [[nodiscard]] ViewportEntity entity() const noexcept {
            auto viewport = ecsWorld_->find(handle_);

            assert(viewport && "Viewport entity not found in EntityWorld.");

            return viewport.value();
        }

        [[nodiscard]] ViewportHandle handle() const noexcept {
            return handle_;
        }

        [[nodiscard]] explicit operator bool() const noexcept {
            return handle_.isValid();
        }

    };

}