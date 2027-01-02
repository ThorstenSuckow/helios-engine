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
    class Scene;


    template<typename TRenderHandles>
    class PerspectiveCamera {

        using CameraHandle = typename TRenderHandles::CameraHandle;

        using EntityManager = ecs::entity::EntityManager<CameraHandle>;
        using CameraEntity = ecs::entity::Entity<EntityManager>;

        using SceneBindingComponent = helios::engine::scene::components::SceneBindingComponent<TRenderHandles>;

        using EntityWorld = ecs::entity::EntityWorld;

        using Scene = Scene<TRenderHandles>;

        CameraHandle handle_;
        CameraEntity entity_;

    public:

        static PerspectiveCamera init(CameraEntity entity) {
            entity.template add<helios::engine::scene::components::ProjectionMatrixComponent>();
            entity.template add<helios::engine::scene::components::ViewMatrixComponent>();
            entity.template add<helios::engine::spatial::components::YawPitchRollComponent>();
            entity.template add<helios::engine::spatial::components::Rotation3DComponent<helios::engine::core::types::Local>>();
            entity.template add<helios::engine::spatial::components::TransformComponent<helios::engine::core::types::World>>(1.0F);
            entity.template add<helios::engine::scene::components::PerspectiveCameraComponent>();

            return PerspectiveCamera(entity);
        }

        explicit PerspectiveCamera(CameraEntity cameraEntity)
        : entity_(cameraEntity), handle_(cameraEntity.handle()) {
        }

        template<typename TType>
        PerspectiveCamera& setPosition(helios::math::vec3f position) {
            auto& posComp = entity_.template getOrAdd<helios::engine::spatial::components::Position3DComponent<TType>>();
            entity_.track(&posComp)->setValue(position);
            return *this;
        }

        PerspectiveCamera& setScene(Scene scene) {
            auto& sceneBinding = entity_.template getOrAdd<SceneBindingComponent>();
            entity_.track(&sceneBinding)->setTargetHandle(scene.handle());
            return *this;
        }


        PerspectiveCamera& setFovY(float fovYRadians) {
            auto& comp = entity_.template getOrAdd<helios::engine::scene::components::PerspectiveCameraComponent>();
            entity_.track(&comp)->setFovY(fovYRadians);
            return *this;
        }

        PerspectiveCamera& setAspectRatio(float aspectRatio) {
            auto& comp = entity_.template getOrAdd<helios::engine::scene::components::PerspectiveCameraComponent>();
            entity_.track(&comp)->setAspectRatio(aspectRatio);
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

