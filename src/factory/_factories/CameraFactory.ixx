
export module helios.engine.factory:CameraFactory;

import helios.ecs.entity.EntityWorld;
import :PerspectiveCamera;
import :OrthographicCamera;
import helios.engine.scene.components;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class CameraFactory {

        using EntityWorld = helios::ecs::entity::EntityWorld;

        using RenderTargetEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::RenderTargetHandle>>;

        using CameraHandle = typename TRenderHandles::CameraHandle;

        using PerspectiveCameraComponent = helios::engine::scene::components::PerspectiveCameraComponent;
        using OrthographicCameraComponent = helios::rendering::OrthographicCameraComponent;

        EntityWorld& ecsWorld_;
    public:

        CameraFactory(const CameraFactory&) = delete;
        CameraFactory& operator=(const CameraFactory&) = delete;
        CameraFactory(CameraFactory&&) = delete;
        CameraFactory& operator=(CameraFactory&&) = delete;

        explicit CameraFactory (EntityWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        PerspectiveCamera<TRenderHandles> createPerspectiveCamera(const float fovYRadians, const float aspectRatio) {
            auto entity = ecsWorld_.add<CameraHandle>();
            entity.template add<PerspectiveCameraComponent>(fovYRadians, aspectRatio);
            entity.setActive(true);

            return PerspectiveCamera<TRenderHandles>(entity);
        }

        OrthographicCamera<TRenderHandles> createOrthographicCamera() {
            auto entity = ecsWorld_.add<CameraHandle>();
            entity.template add<OrthographicCameraComponent>();
            entity.setActive(true);

            return OrthographicCamera<TRenderHandles>(entity);
        }


    };

}

