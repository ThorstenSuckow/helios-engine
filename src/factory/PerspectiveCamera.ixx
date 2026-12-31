module;

export module helios.engine.factory:PerspectiveCamera;

import helios.ecs.entity;
import helios.engine.rendering.common.components;
import helios.engine.core.components;
import helios.engine.core.types;
import helios.engine.spatial.components;
import helios.engine.scene.components;
import helios.math;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class PerspectiveCamera {

        using CameraHandle = typename TRenderHandles::CameraHandle;

        using EntityManager = ecs::entity::EntityManager<CameraHandle>;
        using CameraEntity = ecs::entity::Entity<EntityManager>;

        using EntityWorld = ecs::entity::EntityWorld;

        EntityWorld *ecsWorld_;

        CameraHandle handle_;

    public:

        explicit PerspectiveCamera(EntityWorld& entityWorld_, CameraHandle cameraHandle)
        : ecsWorld_(&entityWorld_), handle_(cameraHandle) {

            auto cameraEntity = entity();

            cameraEntity.template add<helios::engine::scene::components::ProjectionMatrixComponent>();
            cameraEntity.template add<helios::engine::scene::components::ViewMatrixComponent>();
            cameraEntity.template add<helios::engine::spatial::components::YawPitchRollComponent>();
            cameraEntity.template add<helios::engine::spatial::components::Rotation3DComponent<helios::engine::core::types::Local>>();
            cameraEntity.template add<helios::engine::spatial::components::TransformComponent<helios::engine::core::types::World>>(1.0F);
        }

        template<typename TType>
        PerspectiveCamera& setPosition(helios::math::vec3f position) {
            auto cameraEntity = entity();
            auto& posComp = cameraEntity.template getOrAdd<helios::engine::spatial::components::Position3DComponent<TType>>();
            cameraEntity.track(&posComp)->setValue(position);
            return *this;
        }

        PerspectiveCamera& setFovY(float fovYRadians) {
            auto cameraEntity = entity();
            auto& comp = cameraEntity.template getOrAdd<helios::engine::scene::components::PerspectiveCameraComponent>();
            cameraEntity.track(&comp)->setFovY(fovYRadians);
            return *this;
        }

        PerspectiveCamera& setAspectRatio(float aspectRatio) {
            auto cameraEntity = entity();
            auto& comp = cameraEntity.template getOrAdd<helios::engine::scene::components::PerspectiveCameraComponent>();
            cameraEntity.track(&comp)->setAspectRatio(aspectRatio);
            return *this;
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

