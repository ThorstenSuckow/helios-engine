module;

#include <optional>

export module helios.engine.factory:RenderPassFactory;

import helios.ecs.entity.EntityWorld;
import :RenderPass;

import :TextureFactory;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class RenderPassFactory {

        using EntityWorld = helios::ecs::entity::EntityWorld;

        using RenderPassEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::RenderPassHandle>>;

        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;

        using RenderPass = RenderPass<TRenderHandles>;
        using Texture = Texture<TRenderHandles>;

        EntityWorld& ecsWorld_;
    public:

        RenderPassFactory(const RenderPassFactory&) = delete;
        RenderPassFactory& operator=(const RenderPassFactory&) = delete;
        RenderPassFactory(RenderPassFactory&&) = delete;
        RenderPassFactory& operator=(RenderPassFactory&&) = delete;

        explicit RenderPassFactory (EntityWorld& ecsWorld)
        : ecsWorld_(ecsWorld) {}


        RenderPass createRenderPass(std::optional<Texture> in, Texture& out) {
            auto entity = ecsWorld_.add<RenderPassHandle>();
            entity.setActive(true);

            return RenderPass(entity, in, out);
        }


    };

}

