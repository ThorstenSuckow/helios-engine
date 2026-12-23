module;

#include <vector>


export module helios.engine.rendering.renderPass:RenderPassSchedule;

import helios.engine.rendering.renderPass.types;

import helios.ecs;

export namespace helios::rendering {

    template<typename TRenderHandles>
    class RenderPassScheduler;

    template<typename TRenderHandles>
    class RenderPassSchedule {

        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;
        RenderPassScheduler<TRenderHandles>& owner_;

        std::vector<RenderPassHandle> renderPasses_;

    public:

        explicit RenderPassSchedule(
            RenderPassScheduler<TRenderHandles>& owner
        ) : owner_(owner) {}

        RenderPassSchedule& add(RenderPassHandle renderPassHandle) {
            renderPasses_.emplace_back(renderPassHandle);
            return *this;
        }

        RenderPassScheduler<TRenderHandles>& endSchedule() {

            return owner_;
        }

        [[nodiscard]] std::span<RenderPassHandle> renderPassHandles() {
            return renderPasses_;
        }

    };




}