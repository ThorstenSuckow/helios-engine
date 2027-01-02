module;

#include <memory>

export module helios.engine.factory:CameraBuilder;

import helios.ecs.entity.EntityWorld;
import :PerspectiveCamera;
import :OrthographicCamera;

export namespace helios::engine::factory {


    template<typename TCameraType, typename TRenderHandles>
    class CameraBuilder {

        using EntityWorld = helios::ecs::entity::EntityWorld;

        using CameraHandle = typename TRenderHandles::CameraHandle;
        using CameraEntity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<CameraHandle>>;

        using PerspectiveCameraComponent = helios::engine::scene::components::PerspectiveCameraComponent;
        using OrthographicCameraComponent = helios::rendering::OrthographicCameraComponent;

        EntityWorld& ecsWorld_;

        TCameraType camera_;

    public:

        CameraBuilder(const CameraBuilder&) = delete;
        CameraBuilder& operator=(const CameraBuilder&) = delete;
        CameraBuilder(CameraBuilder&&) = default;
        CameraBuilder& operator=(CameraBuilder&&) = default;

        explicit CameraBuilder (EntityWorld& ecsWorld)
        : ecsWorld_(ecsWorld), camera_(TCameraType::init(ecsWorld_.add<CameraHandle>())) {}

        CameraBuilder&& withPerspective(const float fovYRadians, const float aspectRatio) &&
            requires std::is_same_v<TCameraType, PerspectiveCamera<TRenderHandles>> {
            camera_.setFovY(fovYRadians);
            camera_.setAspectRatio(aspectRatio);
            return std::move(*this);
        }

        template<typename TSpace>
        CameraBuilder&& at(helios::math::vec3f position) && {
            return std::move(*this).template moveTo<TSpace>(position);
        }

        template<typename TSpace>
        CameraBuilder&& moveTo(helios::math::vec3f position) && {
            camera_.template setPosition<TSpace>(position);
            return std::move(*this);
        }


        TCameraType done () {
            return camera_;
        }

    };

}

