module;


export module helios.engine.factory:RenderPass;

import helios.ecs.entity;


import helios.engine.rendering.texture.components;

import :RenderTarget;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class RenderPass {

        using RenderTarget = RenderTarget<TRenderHandles>;
        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;

        using RenderTargetBindingComponent = helios::rendering::RenderTargetBindingComponent<TRenderHandles>;

        using TextureBindingComponent = helios::rendering::TextureBindingComponent<TRenderHandles>;

        using EntityManager = ecs::entity::EntityManager<RenderPassHandle>;
        using RenderPassEntity = ecs::entity::Entity<EntityManager>;

        RenderPassEntity renderPassEntity_;

        RenderTarget out_;


    public:

        explicit RenderPass(RenderPassEntity renderPassEntity, RenderTarget out)
        : renderPassEntity_(renderPassEntity), out_(out) {

            renderPassEntity_.template add<RenderTargetBindingComponent>(out_.handle());
        }


        RenderPassEntity entity() const noexcept {
            return renderPassEntity_;
        }

        RenderPassHandle handle() const noexcept {
            return renderPassEntity_.handle();
        }

        [[nodiscard]] RenderTarget out() const noexcept {
            return out_;
        }


    };

}

