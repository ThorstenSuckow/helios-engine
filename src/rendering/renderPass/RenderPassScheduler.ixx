module;

#include <optional>
#include <deque>

export module helios.engine.rendering.renderPass:RenderPassScheduler;

import helios.ecs;

import :RenderPassSchedule;

export namespace helios::rendering {


    template<typename TRenderHandles>
      class RenderPassScheduler {

        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;

        using RenderPassSchedule = RenderPassSchedule<TRenderHandles>;

        std::vector<RenderPassSchedule> renderPassSchedules_{};

    public:

        RenderPassScheduler() = default;

        RenderPassScheduler(const RenderPassScheduler&) = default;
        RenderPassScheduler& operator=(const RenderPassScheduler&) = default;

        RenderPassScheduler(RenderPassScheduler&&) = delete;
        RenderPassScheduler& operator=(RenderPassScheduler&&) = delete;

        RenderPassSchedule& beginSchedule() {
            return renderPassSchedules_.emplace_back(*this);
        }


        [[nodiscard]] std::vector<RenderPassSchedule>& schedules() noexcept {
            return renderPassSchedules_;
        }

    };


}