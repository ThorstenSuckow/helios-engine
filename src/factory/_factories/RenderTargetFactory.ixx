module;


#include <cstdint>

export module helios.engine.factory:RenderTargetFactory;

import helios.ecs.entity.EntityWorld;
import :RenderTarget;
#include <cstdint>

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class RenderTargetFactory {

        using EntityWorld = helios::ecs::entity::EntityWorld;

        EntityWorld& ecsWorld_;
    public:

        RenderTargetFactory(const RenderTargetFactory&) = delete;
        RenderTargetFactory& operator=(const RenderTargetFactory&) = delete;
        RenderTargetFactory(RenderTargetFactory&&) = delete;
        RenderTargetFactory& operator=(RenderTargetFactory&&) = delete;

        explicit RenderTargetFactory (EntityWorld& ecsWorld) : ecsWorld_(ecsWorld) {}


        RenderTarget<TRenderHandles> createRenderTarget(std::uint32_t width, std::uint32_t height, const bool isWindowRenderTarget = false) {
            auto entity = ecsWorld_.add<typename TRenderHandles::RenderTargetHandle>();
            entity.setActive(true);

            return RenderTarget<TRenderHandles>(ecsWorld_, entity, width, height, isWindowRenderTarget);
        }

    };

}
