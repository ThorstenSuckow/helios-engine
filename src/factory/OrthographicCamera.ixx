module;

export module helios.engine.factory:OrthographicCamera;

import helios.ecs;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class OrthographicCamera {

        using CameraHandle = typename TRenderHandles::CameraHandle;

        using EntityManager = ecs::entity::EntityManager<CameraHandle>;
        using CameraEntity = ecs::entity::Entity<EntityManager>;
        using EntityWorld = ecs::entity::EntityWorld;

        CameraHandle handle_;

        EntityWorld* ecsWorld_;

    public:

        explicit OrthographicCamera(EntityWorld& ecsWorld, CameraHandle handle)
        : ecsWorld_(&ecsWorld), handle_(handle) {
        }

        [[nodiscard]] CameraEntity entity() const noexcept {
            auto camera = ecsWorld_->find(handle_);

            assert(camera && "Camera entity not found in EntityWorld.");

            return camera.value();
        }

        [[nodiscard]] CameraHandle handle() const noexcept {
            return handle_;
        }

        [[nodiscard]] explicit operator bool() const noexcept {
            return handle_.isValid();
        }

    };

}

