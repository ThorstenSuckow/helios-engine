/**
 * @file SceneRenderSystem.ixx
 * @brief Emits scene render commands from per-frame visibility snapshots.
 */
module;

#include <concepts>
#include <cassert>
#include <optional>
#include <span>
#include <vector>

#include "helios-engine-config.h"

export module helios.engine.scene.systems.SceneRenderSystem;

import helios.engine.scene.SceneMemberVisibilityRegistry;
import helios.engine.scene.types;
import helios.engine.scene.components;
import helios.engine.scene.concepts.IsFrustumCullerLike;

import helios.engine.rendering.common.components;
import helios.engine.rendering.common.commands;
import helios.engine.rendering.common.types;

import helios.engine.rendering.common.types;

import helios.engine.rendering.common.components.RenderTargetBindingComponent;

import helios.engine.spatial.components;

import helios.engine.runtime.gameloop.types;

import helios.ecs.command.types;
import helios.ecs;


import helios.ecs.component;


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
     * @brief System that dispatches render commands from visibility results.
     *
     * @details This system consumes the frame-local `SceneMemberVisibilityRegistry`
     * produced earlier by `SceneMemberVisibilitySystem`. It emits scene-level
     * render commands and member-level commands for both instanced and
     * non-instanced submission paths.
     *
     * @tparam TMemberHandle Scene member handle type.
     */
    template<
        typename TMemberHandle,
        typename TRenderHandles
    >
    class SceneRenderSystem {

        using SceneMemberVisibilityRegistry = SceneMemberVisibilityRegistry<TMemberHandle,  TRenderHandles>;
        using SceneMemberVisibilityContext = SceneMemberVisibilityContext<TMemberHandle, TRenderHandles>;
        using RenderSceneMemberCommand = RenderSceneMemberCommand<TMemberHandle, TRenderHandles>;
        using SceneMemberRenderContext = SceneMemberRenderContext<TMemberHandle, TRenderHandles>;
        using RenderSceneCommand = RenderSceneCommand<TMemberHandle, TRenderHandles>;
        using RenderPrototypeComponent = RenderPrototypeComponent<TRenderHandles>;

        using InstanceBufferLayoutHandle = typename TRenderHandles::InstanceBufferLayoutHandle;


        using CommandBuffer = ecs::command::TypedCommandBuffer<
            RenderSceneCommand,
            RenderSceneMemberCommand
        >;

        using Query = ecs::entity::query::Query<
            TMemberHandle,
            ecs::entity::ReadSet<RenderPrototypeComponent>,
            ecs::entity::WriteSet<>,
            ecs::entity::query::Filter<ecs::entity::query::IsActive>
        >;

        static inline auto& logger_ = helios::core::log::LogManager::loggerForScope(HELIOS_LOG_SCOPE);



        /**
         * @brief Dispatches render commands.
         *
         * Iterates visible non-instanced member contexts and emits one `RenderSceneMemberCommand` per member.
         *
         * @param visibilityContexts Visible non-instanced members grouped by viewport.
         * @param cmdBuffer Command buffer receiving render commands.
         */
        void dispatchRenderCommands(
            Query& query,
            std::span<const std::vector<SceneMemberVisibilityContext>> visibilityContexts,
            CommandBuffer& cmdBuffer)   {


            for (const auto& viewportContexts : visibilityContexts) {

                for (const auto& memberContext : viewportContexts) {
                    const auto sceneHandle = memberContext.sceneHandle;
                    const auto renderTargetHandle = memberContext.renderTargetHandle;
                    const auto viewportHandle = memberContext.viewportHandle;

                    auto queryResult = query.get(memberContext.memberHandle);
                    assert(queryResult && "Unexpected missing entity");

                    auto [_, renderPrototype] = *queryResult;

                    cmdBuffer.template add<RenderSceneMemberCommand>(SceneMemberRenderContext{
                        memberContext.memberHandle,
                        renderTargetHandle,
                        viewportHandle,
                        sceneHandle,
                        renderPrototype->meshHandle(),
                        renderPrototype->textureHandle(),
                        renderPrototype->materialHandle(),
                        renderPrototype->shaderHandle(),
                        renderPrototype->instanceBufferLayoutHandle(),
                        std::move(memberContext.drawData)
                    });
                }
            }
        }



    public:


        SceneRenderSystem() = default;

        /**
         * @brief Dispatches render commands from the current visibility snapshot.
         *
         * Emits one `RenderSceneCommand` per scene/render-target/viewport context,
         * then emits member commands for instanced and non-instanced visible
         * members stored in `SceneMemberVisibilityRegistry`.
         *
         * @param cmdBuffer Command buffer receiving extracted render commands.
         */
        void update(
            Query query,
            CommandBuffer& cmdBuffer,
            const SceneMemberVisibilityRegistry& visibilityRegistry) noexcept {

            for (auto sceneRenderContexts = visibilityRegistry.sceneRenderContexts();
                auto& sceneRenderContext : sceneRenderContexts) {
                cmdBuffer.template add<RenderSceneCommand>(
                    sceneRenderContext
                );
            }

            const auto members = visibilityRegistry.visibleMembers();

            dispatchRenderCommands(query, members, cmdBuffer);
        }

    };

}