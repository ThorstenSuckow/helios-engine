module;

export module helios.engine.factory:OrthographicCamera;

import helios.ecs;
import helios.engine.scene;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class Scene;

    template<typename TRenderHandles>
    class OrthographicCamera {

        using CameraHandle = typename TRenderHandles::CameraHandle;

        using SceneBindingComponent = helios::engine::scene::components::SceneBindingComponent<TRenderHandles>;

        using EntityManager = ecs::entity::EntityManager<CameraHandle>;
        using CameraEntity = ecs::entity::Entity<EntityManager>;
        using EntityWorld = ecs::entity::EntityWorld;

        using Scene = Scene<TRenderHandles>;

        CameraHandle handle_;

        CameraEntity entity_;

    public:

        explicit OrthographicCamera(CameraEntity entity)
        : entity_(entity), handle_(entity.handle()) {
        }

        OrthographicCamera& setScene(Scene scene) {
            auto& sceneBinding = entity_.template getOrAdd<SceneBindingComponent>();
            entity_.track(&sceneBinding)->setTargetHandle(scene.handle());
            return *this;
        }


        [[nodiscard]] CameraEntity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] CameraHandle handle() const noexcept {
            return handle_;
        }

        [[nodiscard]] explicit operator bool() const noexcept {
            return handle_.isValid();
        }

    };

}

