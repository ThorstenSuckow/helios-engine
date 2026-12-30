module;

#include <span>
#include <vector>

export module helios.engine.factory:Scene;

import :PerspectiveCamera;
import :OrthographicCamera;

import :CameraFactory;

import helios.ecs.entity;
import helios.ecs.entity.EntityWorld;

import helios.engine.scene.components;

export namespace helios::engine::factory {


    template<typename TRenderHandles>
    class Scene {

        using SceneHandle = typename TRenderHandles::SceneHandle;
        using EntityManager = ecs::entity::EntityManager<SceneHandle>;
        using SceneEntity = ecs::entity::Entity<EntityManager>;

        using CameraHandle = typename TRenderHandles::CameraHandle;
        using CameraEntityManager = ecs::entity::EntityManager<CameraHandle>;
        using CameraEntity = ecs::entity::Entity<CameraEntityManager>;

        using SceneBindingComponent = engine::scene::components::SceneBindingComponent<TRenderHandles>;
        using SceneMemberComponent = engine::scene::components::SceneMemberComponent<TRenderHandles>;


        SceneEntity sceneEntity_;

        // lives as long as the EntityWorld; factories are created on demand
        helios::ecs::entity::EntityWorld& ecsWorld_;

        std::vector<PerspectiveCamera<TRenderHandles>> perspectiveCameras_;
        std::vector<OrthographicCamera<TRenderHandles>> orthographicCameras_;


    public:

        explicit Scene(helios::ecs::entity::EntityWorld& ecsWorld, SceneEntity sceneEntity)
        : sceneEntity_(sceneEntity), ecsWorld_(ecsWorld) {}


        PerspectiveCamera<TRenderHandles>& addPerspectiveCamera(const float fovYRadians, const float aspectRatio) {
            auto camera = CameraFactory<TRenderHandles>(ecsWorld_).createPerspectiveCamera(fovYRadians, aspectRatio);
            perspectiveCameras_.push_back(camera);
            camera.entity().template add<SceneBindingComponent>(sceneEntity_.handle());
            return perspectiveCameras_.back();
        }

        OrthographicCamera<TRenderHandles>& addOrthographicCamera() {
            auto camera = CameraFactory<TRenderHandles>(ecsWorld_).createOrthographicCamera();
            orthographicCameras_.push_back(camera);
            camera.entity().template add<SceneBindingComponent>(sceneEntity_.handle());
            return orthographicCameras_.back();
        }

        template<typename THandle>
        Scene& addEntity(ecs::entity::Entity<ecs::entity::EntityManager<THandle>>& entity) {
            entity.template getOrAdd<SceneMemberComponent>(sceneEntity_.handle());
            return *this;
        }

        SceneEntity entity() const noexcept {
            return sceneEntity_;
        }

        SceneHandle handle() const noexcept {
            return sceneEntity_.handle();
        }

        [[nodiscard]] std::span<const PerspectiveCamera<TRenderHandles>> perspectiveCameras() const noexcept {
            return perspectiveCameras_;
        }

        [[nodiscard]] std::span<const OrthographicCamera<TRenderHandles>> orthographicCameras() const noexcept {
            return orthographicCameras_;
        }

    };

}
