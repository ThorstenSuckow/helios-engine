module;

#include <optional>

export module helios.engine.factory:RenderPass;

import helios.ecs.entity;


import helios.engine.rendering.texture.components;

import :Texture;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class RenderPass {

        using Texture = Texture<TRenderHandles>;
        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;

        using EntityManager = ecs::entity::EntityManager<RenderPassHandle>;
        using RenderPassEntity = ecs::entity::Entity<EntityManager>;

        using InTextureBindingComponent = typename helios::rendering::InTextureBindingComponent<TRenderHandles>;
        using OutTextureBindingComponent = typename helios::rendering::OutTextureBindingComponent<TRenderHandles>;

        RenderPassEntity renderPassEntity_;

        Texture out_;
        std::optional<Texture> in_;


    public:

        explicit RenderPass(RenderPassEntity renderPassEntity, std::optional<Texture> in, Texture out)
        : renderPassEntity_(renderPassEntity), out_(out), in_(in) {

            if (in) {
                renderPassEntity_.template add<InTextureBindingComponent>(in.value().handle());
            }

            renderPassEntity_.template add<OutTextureBindingComponent>(out_.handle());

        }


        RenderPassEntity entity() const noexcept {
            return renderPassEntity_;
        }

        RenderPassHandle handle() const noexcept {
            return renderPassEntity_.handle();
        }

        [[nodiscard]] Texture out() const noexcept {
            return out_;
        }

        [[nodiscard]] std::optional<Texture> in() const noexcept {
            return in_;
        }

    };

}

