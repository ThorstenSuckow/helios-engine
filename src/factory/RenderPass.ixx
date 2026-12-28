module;


export module helios.engine.factory:RenderPass;

import helios.ecs.entity;

import helios.engine.rendering.viewport.components;
import helios.engine.rendering.texture.components;

import :RenderTarget;
import :Viewport;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class RenderPass {

        using Viewport = Viewport<TRenderHandles>;

        using RenderTarget = RenderTarget<TRenderHandles>;
        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;

        using RenderTargetBindingComponent = helios::rendering::RenderTargetBindingComponent<TRenderHandles>;

        using TextureBindingComponent = helios::rendering::TextureBindingComponent<TRenderHandles>;

        using ViewportBindingComponent = helios::rendering::ViewportBindingComponent<TRenderHandles>;

        using EntityManager = ecs::entity::EntityManager<RenderPassHandle>;
        using RenderPassEntity = ecs::entity::Entity<EntityManager>;

        RenderPassEntity renderPassEntity_;

        RenderTarget out_;

        Viewport viewport_;

    public:

        explicit RenderPass(RenderPassEntity renderPassEntity, Viewport viewport, RenderTarget out)
        : renderPassEntity_(renderPassEntity), viewport_(viewport), out_(out) {

            renderPassEntity_.template add<ViewportBindingComponent>(viewport.handle());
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

