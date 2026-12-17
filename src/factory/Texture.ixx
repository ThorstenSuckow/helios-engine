module;


export module helios.engine.factory:Texture;

import helios.ecs.entity;
import helios.engine.rendering.common.types;
import helios.engine.core.components;

import helios.engine.rendering.texture.components;

import :RenderTarget;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class Texture {

        using ColorComponent = helios::engine::core::components::ColorComponent;

        using TextureHandle = typename TRenderHandles::TextureHandle;
        using EntityManager = ecs::entity::EntityManager<TextureHandle>;
        using TextureEntity = ecs::entity::Entity<EntityManager>;

        using TextureFromRenderTargetComponent = typename helios::rendering::TextureFromRenderTargetComponent<TRenderHandles>;


        TextureEntity entity_;

    public:

        explicit Texture(TextureEntity textureEntity)
        : entity_(textureEntity) {}



        [[nodiscard]] TextureEntity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] TextureHandle handle() const noexcept {
            return entity_.handle();
        }


        void from(RenderTarget<TRenderHandles>& renderTarget) noexcept {
            auto& cmp = entity_.template getOrAdd<TextureFromRenderTargetComponent>();
            cmp.setTargetHandle(renderTarget.handle());
        }

    };

}
