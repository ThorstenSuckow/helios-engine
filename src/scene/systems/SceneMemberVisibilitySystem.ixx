/**
 * @file SceneMemberVisibilitySystem.ixx
 * @brief Builds per-frame scene-member visibility data per viewport.
 */
module;

#include <concepts>
#include <cassert>
#include <optional>
#include <tuple>
#include <vector>

#include "helios-engine-config.h"

export module helios.engine.scene.systems.SceneMemberVisibilitySystem;

import helios.engine.scene.SceneMemberVisibilityRegistry;
import helios.engine.scene.NullCullingStrategy;
import helios.engine.scene.types;
import helios.engine.scene.components;
import helios.engine.scene.concepts.IsFrustumCullerLike;

import helios.engine.rendering.common.components;
import helios.engine.rendering.common.commands;
import helios.engine.rendering.common.types;

import helios.engine.rendering.renderTarget.components;

import helios.engine.spatial.components;

import helios.engine.runtime.gameloop.types;
import helios.ecs.entity.EntityWorld;
import helios.ecs.entity.QueryAccessSet;
import helios.ecs.entity.query.Query;
import helios.ecs.entity.EntityManager;


import helios.ecs;

import helios.core.log;

import helios.math;
import helios.engine.core.types;

using namespace helios::engine::core::types;
using namespace helios::engine::scene;
using namespace helios::engine::scene::types;
using namespace helios::engine::scene::concepts;
using namespace helios::engine::scene::components;
using namespace helios::ecs::components;
using namespace helios::engine::rendering::common::components;
using namespace helios::engine::rendering::common::components;
using namespace helios::engine::scene::types;
using namespace helios::ecs::common::concepts;
using namespace helios::engine::spatial::components;
using namespace helios::engine::rendering::common::commands;
using namespace helios::engine::rendering::common::types;
using namespace helios::engine::rendering::common::components;
using namespace helios::ecs;


#define HELIOS_LOG_SCOPE "helios::engine::scene::systems::SceneRenderSystem"
export namespace helios::engine::scene::systems {


    /**
     * @brief Computes visibility for scene members and stores the frame snapshot.
     *
     * This system is responsible for filling `SceneMemberVisibilityRegistry`
     * once per frame. The resulting visible/culled member lists are consumed by
     * subsequent rendering steps (for example by scene render submission).
     *
     * @tparam TMemberHandle Scene member handle type.
     * @tparam TSubmissionMode Submission mode (`Instanced` oder `NonInstanced`).
     * @tparam TCullingStrategy Strategy used to decide member visibility.
     */
    template<
        typename TMemberHandle,
        typename TCullingStrategy,
        typename TRenderHandles
    >
    requires IsFrustumCullerLike<TCullingStrategy, typename TCullingStrategy::MemberHandle_type> &&
             std::same_as<typename TCullingStrategy::MemberHandle_type, TMemberHandle>
    class SceneMemberVisibilitySystem {

        using EntityWorld = ecs::entity::EntityWorld;

        template<typename THandle, typename TRead, typename TWrite, typename TFilter = ecs::entity::query::Filter<ecs::entity::query::AnyDirty<>>>
        using Query = ecs::entity::query::Query<THandle, TRead, TWrite, TFilter>;

        template<typename ... TReads>
        using Read = ecs::entity::ReadSet<TReads...>;

        template<typename ... TWrites>
        using Write = ecs::entity::WriteSet<TWrites...>;

        using SceneMemberVisibilityRegistry = SceneMemberVisibilityRegistry<TMemberHandle, TRenderHandles>;
        using SceneMemberVisibilityContext = SceneMemberVisibilityContext<TMemberHandle, TRenderHandles>;

        using SceneHandle = typename TRenderHandles::SceneHandle;
        using CameraHandle = typename TRenderHandles::CameraHandle;
        using ViewportHandle = typename TRenderHandles::ViewportHandle;
        using RenderTargetHandle = typename TRenderHandles::RenderTargetHandle;
        using ViewportEntity = ecs::entity::Entity<entity::EntityManager<ViewportHandle>>;

        using RenderTargetBindingComponent = helios::rendering::RenderTargetBindingComponent<TRenderHandles>;

        using ViewportQuery = Query<
            ViewportHandle,
            Read<RenderTargetBindingComponent,
                SceneBindingComponent<TRenderHandles>,
                CameraBindingComponent<TRenderHandles>
            >,
            Write<>,
            ecs::entity::query::Filter<ecs::entity::query::IsActive>
        >;

        using PerspectiveCameraQuery = Query<
            CameraHandle,
            Read<
                ProjectionMatrixComponent,
                ViewMatrixComponent,
                PerspectiveCameraComponent
            >,
            Write<>,
            ecs::entity::query::Filter<ecs::entity::query::IsActive>
        >;

        using OrthographicCameraQuery = Query<
            CameraHandle,
            Read<
                helios::rendering::OrthographicCameraComponent
            >,
            Write<>,
            ecs::entity::query::Filter<ecs::entity::query::IsActive>
        >;

        using MemberQuery = Query<
            TMemberHandle,
            Read<SceneMemberComponent<TRenderHandles>,
                RenderPrototypeComponent<TRenderHandles>,
                TransformComponent<World>,
                BoundsComponent<World>
            >,
            Write<>,
            ecs::entity::query::Filter<ecs::entity::query::IsActive>
        >;

        /**
         * @brief Culling strategy used to decide member visibility per viewport.
         */
        TCullingStrategy cullingStrategy_;

        static inline auto& logger_ = helios::core::log::LogManager::loggerForScope(HELIOS_LOG_SCOPE);


        /**
         * @brief Evaluates all members for one submission mode and one viewport.
         *
         * Appends each member to the visibility registry as either visible or culled.
         *
         * @param ecsWorld ECS world.
         * @param cullingContext Reusable culling context used per member.
         * @param sceneHandle Scene currently bound to the viewport.
         * @param renderTargetBindingComponent Render target bound to the viewport.
         * @param viewportEntity Viewport entity being processed.
         */
          void processMembers(
            MemberQuery& memberQuery,
            CullingContext<TMemberHandle>* cullingContext,
            const SceneHandle sceneHandle,
            const RenderTargetBindingComponent& renderTargetBindingComponent,
            const ViewportHandle viewportHandle,
            SceneMemberVisibilityRegistry& visibilityRegistry
        ) {

            for (auto [
                memberEntity,
                smc,
                rpc,
                transformWorld,
                boundsWorld
                ] : memberQuery) {

                if (cullingContext) {
                    cullingContext->bounds = boundsWorld->value();
                    cullingContext->handle = memberEntity.handle();
                }

                auto memberContext = SceneMemberVisibilityContext{
                    memberEntity.handle(),
                    renderTargetBindingComponent.targetHandle(),
                    viewportHandle,
                    sceneHandle,
                   { transformWorld->value()}
                };


                if constexpr (std::same_as<TCullingStrategy, NullCullingStrategy<TMemberHandle>>) {
                    if (smc->targetHandle() == sceneHandle) {
                        visibilityRegistry.addVisibleMember(viewportHandle, std::move(memberContext));
                    } else {
                        visibilityRegistry.addCulledMember(viewportHandle, std::move(memberContext));
                    }
                } else {
                    if ((!cullingContext || cullingStrategy_.shouldRender(*cullingContext)) && smc->targetHandle() == sceneHandle) {
                        visibilityRegistry.addVisibleMember(viewportHandle, std::move(memberContext));
                    } else {
                        visibilityRegistry.addCulledMember(viewportHandle, std::move(memberContext));
                    }
                }
            }
        }



    public:



        /**
         * @brief Creates the visibility system with strategy and output registry.
         * @param cullingStrategy Culling strategy instance.
         * @param visibilityRegistry Registry receiving per-frame visibility results.
         */
        explicit SceneMemberVisibilitySystem(TCullingStrategy cullingStrategy)
        : cullingStrategy_(std::move(cullingStrategy)) {
        }


        /**
         * @brief Rebuilds the visibility registry for the current frame.
         *
         * The registry is cleared first, then all active viewport bindings are
         * traversed. For each viewport, members are tested and classified into
         * visible/culled buckets per submission mode.
         *
         * @param ecsWorld ECS world.
         * @param viewportQuery Query over active viewport bindings.
         * @param memberQuery Query over active scene members for the current submission mode.
         */
        SceneMemberVisibilityRegistry update(
            PerspectiveCameraQuery perspectiveCameraQuery,
            OrthographicCameraQuery orthographicCameraQuery,
            ViewportQuery viewportQuery,
            MemberQuery memberQuery
        ) noexcept {

            auto visibilityRegistry = SceneMemberVisibilityRegistry{};

            for (auto [viewportEntity, renderTargetBindingComponent, sbc, cbc] : viewportQuery) {
                const auto sceneHandle  = sbc->targetHandle();
                const auto cameraHandle = cbc->targetHandle();

                const auto perspectiveCameraResult = perspectiveCameraQuery.get(cameraHandle);
                const auto orthographicCameraResult = orthographicCameraQuery.get(cameraHandle);


                if (!perspectiveCameraResult && !orthographicCameraResult) {
                    assert(false && "Camera not found");
                    logger_.error("Camera not found");
                    continue;
                }

                if (perspectiveCameraResult) {
                    auto [cameraEntity, pmc, lac, pcc] = *perspectiveCameraResult;

                    auto frustumPlanes = helios::math::frustumPlanes(
                        pcc->fovY(), pcc->aspectRatio(), pcc->zNear(), pcc->zFar(), lac->value()
                    );

                    /**
                     * @todo  Frustum culling only if camera changed amd if objects are stationary?
                     */
                    auto cullingContext = CullingContext<TMemberHandle>{frustumPlanes, pmc->value(), lac->value()};

                    processMembers(
                        memberQuery, &cullingContext, sceneHandle, *renderTargetBindingComponent, viewportEntity.handle(), visibilityRegistry);


                } else if (orthographicCameraResult) {
                    /**
                     * @todo Properly implement orthographic culling for objects outside the viewing box.
                     */
                    processMembers(
                       memberQuery, nullptr, sceneHandle, *renderTargetBindingComponent, viewportEntity.handle(), visibilityRegistry
                    );
                }
            }

            return visibilityRegistry;
        }


    };

}