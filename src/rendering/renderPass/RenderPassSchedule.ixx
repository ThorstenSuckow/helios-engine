module;

#include <vector>
#include <optional>

export module helios.engine.rendering.renderPass:RenderPassSchedule;

import helios.ecs;

import helios.engine.rendering.renderPass.types;

export namespace helios::rendering {

    template<typename TRenderHandles>
    class RenderPassScheduler;

    template<typename TRenderHandles>
    class RenderPassSchedule {


        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;
        using TextureHandle = TRenderHandles::TextureHandle;

        using EntityWorld = ecs::entity::EntityWorld;

        EntityWorld& entityWorld_;

        RenderPassScheduler<TRenderHandles>& owner_;

        std::vector<RenderPass<TRenderHandles>> renderPasses_;

    public:

        explicit RenderPassSchedule(
            RenderPassScheduler<TRenderHandles>& owner,
            EntityWorld& entityWorld
        ) : owner_(owner), entityWorld_(entityWorld) {}

        RenderPassSchedule add(RenderPass<TRenderHandles>&& renderPass) {

            renderPasses_.emplace_back(std::move(renderPass));

            auto& addedPass = renderPasses_.back();

            auto renderPassEntity = entityWorld_.add<RenderPassHandle>();
            *addedPass.handle = renderPassEntity.handle();

            if (renderPass.in) {
                auto inEntity = entityWorld_.add<TextureHandle>();
                *addedPass.in =  inEntity.handle();
            }
            if (renderPass.out) {
                auto outEntity = entityWorld_.add<TextureHandle>();
                *addedPass.out = outEntity.handle();
            }

            return *this;
        }

        RenderPassScheduler<TRenderHandles>& endSchedule() {
            return owner_;
        }


    };




}