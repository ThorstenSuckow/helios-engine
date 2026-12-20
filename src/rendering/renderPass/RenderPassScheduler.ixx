module;

#include <vector>
#include <optional>

export module helios.engine.rendering.renderPass:RenderPassScheduler;

import helios.ecs;

import :RenderPassSchedule;

export namespace helios::rendering {


    template<typename TRenderHandles>
      class RenderPassScheduler {

        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;

        using EntityWorld = ecs::entity::EntityWorld;

        using RenderPassSchedule = RenderPassSchedule<TRenderHandles>;

        EntityWorld& entityWorld_;


    public:

        explicit RenderPassScheduler(EntityWorld& entityWorld) : entityWorld_(entityWorld) {}

        RenderPassSchedule beginSchedule() {
            return RenderPassSchedule(*this, entityWorld_);
        }
    };


}