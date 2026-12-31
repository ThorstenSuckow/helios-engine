module;


#include <memory>
#include <cassert>
#include <exception>
#include <optional>

export module helios.engine.factory:ViewportBuilder;

import helios.ecs.entity.EntityWorld;

import helios.engine.scene;

import :Viewport;
import :CameraFactory;


#define HELIOS_LOG_SCOPE "helios::engine::factory::ViewportBuilder"
export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class ViewportBuilder {

        static inline const helios::core::log::Logger& logger_ = helios::core::log::LogManager::loggerForScope(
            HELIOS_LOG_SCOPE
        );

        using EntityWorld = helios::ecs::entity::EntityWorld;

        using ViewportHandle = typename TRenderHandles::ViewportHandle;
        using ViewportEntity = ecs::entity::Entity<ecs::entity::EntityManager<ViewportHandle>>;

        using Viewport = Viewport<TRenderHandles>;

        EntityWorld& ecsWorld_;

        Viewport viewport_;

    public:

        ViewportBuilder(const ViewportBuilder&) = delete;
        ViewportBuilder& operator=(const ViewportBuilder&) = delete;
        ViewportBuilder(ViewportBuilder&&) = default;
        ViewportBuilder& operator=(ViewportBuilder&&) = default;

        explicit ViewportBuilder (EntityWorld& ecsWorld)
        : ecsWorld_(ecsWorld),
          viewport_(ecsWorld, ecsWorld_.add<ViewportHandle>().handle()) {}



        ViewportBuilder&& render(Scene<TRenderHandles>& scene) && {

            using PerspectiveCamera = PerspectiveCamera<TRenderHandles>;
            using OrthographicCamera = OrthographicCamera<TRenderHandles>;

            if (viewport_.scene()) {
                assert(false && "Viewport already has a scene. Call render(scene) only once per viewport.");
                std::terminate();
            }

            viewport_.setScene(scene);


            auto perspectiveCameras = scene.perspectiveCameras();
            auto orthographicCameras = scene.orthographicCameras();

            if (perspectiveCameras.size() == 1 && orthographicCameras.size() == 0) {
                logger_.info("Automatically choosing perspective camera for Viewport");
                return std::move(*this).with(PerspectiveCamera(ecsWorld_, perspectiveCameras[0]));
            } else if (orthographicCameras.size() == 1 && perspectiveCameras.size() == 0) {
                logger_.info("Automatically choosing orthographic camera for Viewport");
                return std::move(*this).with(OrthographicCamera(ecsWorld_, orthographicCameras[0]));
            } else if (perspectiveCameras.size() >= 1 || orthographicCameras.size() >= 1) {
                logger_.warn("Scene has multiple cameras. Viewport will not automatically bind a camera.");
            }

            return std::move(*this);
        }

        [[nodiscard]] Viewport done() {

            viewport_.entity().setActive(true);

            return std::move(viewport_);
        }

        ViewportBuilder&& setRect(const helios::math::vec4f rect) && {
            viewport_.setRect(rect);
            return std::move(*this);
        }

        ViewportBuilder&& with(PerspectiveCamera<TRenderHandles> camera) && {
            return std::move(*this).template with<PerspectiveCamera<TRenderHandles>>(camera);
        }

        ViewportBuilder&& with(OrthographicCamera<TRenderHandles> camera) && {
            return std::move(*this).template with<OrthographicCamera<TRenderHandles>>(camera);
        }

        ViewportBuilder&& withOrthographicCamera() && {
            auto camera = viewport_.scene().addOrthographicCamera();
            with(camera);
            return std::move(*this);
        }

        template<typename TCamera>
        ViewportBuilder&& with(TCamera& camera) && {

            using SceneBindingComponent = helios::engine::scene::components::SceneBindingComponent<TRenderHandles>;
            using CameraBindingComponent = helios::engine::scene::components::CameraBindingComponent<TRenderHandles>;

            auto viewportEntity = viewport_.entity();

            auto* viewportToSceneCmp = viewportEntity.template get<SceneBindingComponent>();
            if (!viewportToSceneCmp) {
                assert(false && "No scene specified for viewport. Call render(scene) before adding a camera.");
                std::terminate();
            }
            auto sceneHandle = viewportToSceneCmp->targetHandle();

            auto* cameraToSceneCmp = camera.entity().template get<SceneBindingComponent>();
            if (!cameraToSceneCmp) {
                camera.entity().template add<SceneBindingComponent>(sceneHandle);
            } else if (cameraToSceneCmp && cameraToSceneCmp->targetHandle() != sceneHandle) {
                assert(false && "Camera is already bound to a different scene.");
                std::terminate();
            }

            auto& cameraBinding = viewportEntity.template getOrAdd<CameraBindingComponent>();
            cameraBinding.setTargetHandle(camera.handle());
            return std::move(*this);
        }


    };

}