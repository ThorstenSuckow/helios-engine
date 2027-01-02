module;


#include <memory>
#include <cassert>
#include <exception>
#include <optional>

export module helios.engine.factory:ViewportBuilder;

import helios.ecs.entity.EntityWorld;

import helios.engine.scene;

import :Viewport;
import :CameraBuilder;
import :SceneBuilder;
import :PerspectiveCamera;
import :OrthographicCamera;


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

        using CameraHandle = typename TRenderHandles::CameraHandle;
        using CameraEntity = ecs::entity::Entity<ecs::entity::EntityManager<CameraHandle>>;

        using Viewport = Viewport<TRenderHandles>;

        using Scene = Scene<TRenderHandles>;
        using PerspectiveCamera = PerspectiveCamera<TRenderHandles>;
        using OrthographicCamera = OrthographicCamera<TRenderHandles>;

        using PerspectiveCameraQuery = helios::ecs::entity::query::Query<
           CameraHandle,
           helios::ecs::entity::ReadSet<
               helios::engine::scene::components::SceneBindingComponent<TRenderHandles>,
               helios::engine::scene::components::PerspectiveCameraComponent
           >,
           helios::ecs::entity::WriteSet<>,
           helios::ecs::entity::query::Filter<helios::ecs::entity::query::IsActive>
       >;

        using OrthographicCameraQuery = helios::ecs::entity::query::Query<
            CameraHandle,
            helios::ecs::entity::ReadSet<
                helios::engine::scene::components::SceneBindingComponent<TRenderHandles>,
                helios::rendering::OrthographicCameraComponent
            >,
            helios::ecs::entity::WriteSet<>,
            helios::ecs::entity::query::Filter<helios::ecs::entity::query::IsActive>
        >;

        EntityWorld& ecsWorld_;

        Viewport viewport_;

        [[nodiscard]] std::vector<PerspectiveCamera> perspectiveCameras(Scene scene) const noexcept {
            auto query = PerspectiveCameraQuery{&ecsWorld_.entityManager<CameraHandle>()};
            std::vector<PerspectiveCamera> perspectiveCameras;
            for (auto [cameraEntity, sceneBinding, perspective] : query) {
                if (sceneBinding.targetHandle() == scene.handle()) {
                    perspectiveCameras.emplace_back(cameraEntity.handle(), &ecsWorld_.entityManager<CameraHandle>());
                }
            }

            return perspectiveCameras;
        }

        [[nodiscard]] std::vector<OrthographicCamera> orthographicCameras(Scene scene) const noexcept {
            auto query = OrthographicCameraQuery{&ecsWorld_.entityManager<CameraHandle>()};
            std::vector<OrthographicCamera> orthographicCameras;
            for (auto [cameraEntity, sceneBinding, orthographic] : query) {
                if (sceneBinding.targetHandle() == scene.handle()) {
                    orthographicCameras.emplace_back(cameraEntity.handle(), &ecsWorld_.entityManager<CameraHandle>());
                }
            }

            return orthographicCameras;
        }


    public:

        ViewportBuilder(const ViewportBuilder&) = delete;
        ViewportBuilder& operator=(const ViewportBuilder&) = delete;
        ViewportBuilder(ViewportBuilder&&) = default;
        ViewportBuilder& operator=(ViewportBuilder&&) = default;

        explicit ViewportBuilder(EntityWorld& ecsWorld, Viewport* viewport = nullptr)
        : ecsWorld_(ecsWorld),
          viewport_(Viewport::init(ecsWorld_.add<ViewportHandle>())) {
            if (viewport) {
                *viewport = viewport_;
            }
        }


        ViewportBuilder&& forScene(Scene<TRenderHandles>& scene) && {
            if (!scene) {
                scene = SceneBuilder<TRenderHandles>(ecsWorld_).done();
            }
            return std::move(*this).render(scene);
        }

        ViewportBuilder&& render(Scene<TRenderHandles>& scene) && {

            if (viewport_.scene()) {
                assert(false && "Viewport already has a scene.");
                std::terminate();
            }

            viewport_.setScene(scene);

            return std::move(*this);
        }

        [[nodiscard]] Viewport done() {
            return std::move(viewport_);
        }

        ViewportBuilder&& withRect(const helios::math::vec4f rect) && {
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
            return CameraBuilder<OrthographicCamera, TRenderHandles>(ecsWorld_);
        }

        CameraBuilder<PerspectiveCamera, TRenderHandles>&& withPerspectiveCamera(
            const float fovY, const float aspectRatio
        ) && {
            return CameraBuilder<PerspectiveCamera, TRenderHandles>(ecsWorld_).withPerspective(fovY, aspectRatio);
        }

        template<typename TCamera>
        ViewportBuilder&& with(TCamera& camera) && {

            assert(camera && "Camera does not represent a valid entity.");

            using SceneBindingComponent = helios::engine::scene::components::SceneBindingComponent<TRenderHandles>;
            using CameraBindingComponent = helios::engine::scene::components::CameraBindingComponent<TRenderHandles>;

            auto viewportEntity = viewport_.entity();

            auto* viewportToSceneCmp = viewportEntity.template get<SceneBindingComponent>();
            if (!viewportToSceneCmp) {
                assert(false && "No scene specified for viewport.");
                std::terminate();
            }

            auto& cameraBinding = viewportEntity.template getOrAdd<CameraBindingComponent>();
            cameraBinding.setTargetHandle(camera.handle());
            return std::move(*this);
        }


    };

}