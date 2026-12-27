module;

#include <vector>

export module helios.engine.factory:TextureSet;

import helios.ecs.entity;

import helios.engine.rendering.texture;

import :Texture;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class TextureSet {

        using TextureBindingsComponent = helios::rendering::TextureBindingsComponent<TRenderHandles>;
        using TextureSetHandle = typename TRenderHandles::TextureSetHandle;
        using TextureHandle = typename TRenderHandles::TextureHandle;

        using EntityManager = ecs::entity::EntityManager<TextureSetHandle>;
        using TextureSetEntity = ecs::entity::Entity<EntityManager>;

        using Texture = Texture<TRenderHandles>;



        TextureSetEntity entity_;

        std::vector<Texture> textures_;

        std::size_t textureCount_;

    public:

        template<typename... TTextures>
        explicit TextureSet(TextureSetEntity textureSetEntity, TTextures&&... textures)
        : entity_(textureSetEntity) {


            textureCount_ = sizeof...(TTextures);
            textures_.reserve(textureCount_);


            (textures_.emplace_back(std::forward<TTextures>(textures)), ...);

            entity_.template add<TextureBindingsComponent>(
                std::vector<TextureHandle>{textures.handle()...}
            );
        }


        [[nodiscard]] TextureSetEntity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] TextureSetHandle handle() const noexcept {
            return entity_.handle();
        }

        [[nodiscard]] std::size_t textureCount() const noexcept {
            return textureCount_;
        }

    };

}
