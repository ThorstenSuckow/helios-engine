module;

export module helios.engine.factory:OrthographicCamera;

import helios.ecs;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class OrthographicCamera {

        using CameraHandle = typename TRenderHandles::CameraHandle;

        using EntityManager = ecs::entity::EntityManager<CameraHandle>;
        using CameraEntity = ecs::entity::Entity<EntityManager>;

        CameraEntity cameraEntity_;

    public:

        explicit OrthographicCamera(CameraEntity cameraEntity)
        : cameraEntity_(cameraEntity) {
        }

        CameraEntity entity() const noexcept {
            return cameraEntity_;
        }

        CameraHandle handle() const noexcept {
            return cameraEntity_.handle();
        }

    };

}

