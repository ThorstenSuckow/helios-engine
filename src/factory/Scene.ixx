module;

#include <span>
#include <vector>

export module helios.engine.factory:Scene;

import :PerspectiveCamera;
import :OrthographicCamera;

import :CameraBuilder;

import helios.ecs;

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

        using PerspectiveCamera = PerspectiveCamera<TRenderHandles>;
        using OrthographicCamera = OrthographicCamera<TRenderHandles>;

        using SceneBindingComponent = engine::scene::components::SceneBindingComponent<TRenderHandles>;
        using SceneMemberComponent = engine::scene::components::SceneMemberComponent<TRenderHandles>;

        SceneEntity entity_;
        SceneHandle handle_;

        CameraEntityManager* cameraEntityManager_;

    public:

        static Scene init(SceneEntity sceneEntity) {
            sceneEntity.setActive(true);
            return Scene(sceneEntity);
        }

        Scene () : Scene(SceneEntity{}) {}

        explicit Scene(SceneEntity sceneEntity)
        : entity_(sceneEntity), handle_(sceneEntity.handle()){}


        Scene& addPerspectiveCamera(PerspectiveCamera perspectiveCamera) {
            perspectiveCamera.setScene(*this);
            return *this;
        }

        Scene& addOrthographicCamera(OrthographicCamera orthographicCamera) {
            orthographicCamera.inScene(*this);
            return *this;
        }

        template<typename THandle>
        Scene& addEntity(ecs::entity::Entity<ecs::entity::EntityManager<THandle>>& entity) {
            entity.template getOrAdd<SceneMemberComponent>(handle_);
            return *this;
        }

        [[nodiscard]] SceneEntity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] SceneHandle handle() const noexcept {
            return handle_;
        }

        [[nodiscard]] explicit operator bool() const noexcept {
            return handle_.isValid();
        }

    };

}
