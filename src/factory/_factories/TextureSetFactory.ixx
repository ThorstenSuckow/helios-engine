module;

#include <utility>

export module helios.engine.factory:TextureSetFactory;

import helios.ecs;
import helios.engine.rendering.common.types;
import :TextureSet;
import :Texture;
import :RenderTarget;


export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class TextureSetFactory {
        using EcsWorld = helios::ecs::entity::EntityWorld;

        using TextureSetHandle = typename TRenderHandles::TextureSetHandle;
        using Texture = Texture<TRenderHandles>;
        using RenderTarget = RenderTarget<TRenderHandles>;


        using TextureSetEntity = ecs::entity::Entity<ecs::entity::EntityManager<TextureSetHandle>>;

        EcsWorld& ecsWorld_;



    public:

        explicit TextureSetFactory(EcsWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        template<typename ... TTextures>
        requires (std::same_as<TTextures, Texture> && ...)
        [[nodiscard]] TextureSet<TRenderHandles> createTextureSet(const TTextures& ...textures) {
            auto entity = ecsWorld_.add<TextureSetHandle>();
            entity.setActive(true);

            return TextureSet<TRenderHandles>(entity, textures...);
        }

        template<typename ... TRenderTargets>
        requires (std::same_as<TRenderTargets, RenderTarget> && ...)
        [[nodiscard]] TextureSet<TRenderHandles> createTextureSet(const TRenderTargets& ...renderTargets) {
            return createTextureSet(renderTargets.texture().value()...);
        }



    };


}