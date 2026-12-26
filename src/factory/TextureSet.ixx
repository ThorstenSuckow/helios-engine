module;

#include <array>
#include <cassert>

export module helios.engine.factory:TextureSet;

import helios.ecs.entity;

import helios.engine.rendering.texture;

import :Texture;

export namespace helios::engine::factory {

    template<typename TRenderHandles, std::size_t TTextureSetSize>
    class TextureSet {

        using TextureSetBindingComponent = helios::rendering::TextureSetBindingComponent<TRenderHandles, TTextureSetSize>;
        using TextureSetHandle = typename TRenderHandles::TextureSetHandle;
        using EntityManager = ecs::entity::EntityManager<TextureSetHandle>;
        using TextureSetEntity = ecs::entity::Entity<EntityManager>;

        using Texture = Texture<TRenderHandles>;

        TextureSetEntity entity_;

        std::array<Texture, TTextureSetSize> textures_;
        std::size_t textureCount_ = 0;

    public:

        explicit TextureSet(TextureSetEntity textureSetEntity)
        : entity_(textureSetEntity) {

            entity_.template add<TextureSetBindingComponent>();

        }


        [[nodiscard]] TextureSetEntity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] TextureSetHandle handle() const noexcept {
            return entity_.handle();
        }



        TextureSet& add(Texture&& texture) {
            if (textureCount_ >= TTextureSetSize) {
                assert(false && "Cannot add more textures than the maximum allowed.");
                return *this;
            }

            assert(entity_.template get<TextureSetBindingComponent>() && "TextureSetBindingComponent must exist");

            entity_.template get<TextureSetBindingComponent>()->targetHandles[textureCount_] = texture.handle();
            textures_[textureCount_++] = std::move(texture);
            return *this;
        }

        TextureSet& add(Texture& texture) {
            if (textureCount_ >= TTextureSetSize) {
                assert(false && "Cannot add more textures than the maximum allowed.");
                return *this;
            }
            entity_.template get<TextureSetBindingComponent>().targetHandles[textureCount_] = texture.handle();
            textures_[textureCount_++] = texture;
            return *this;
        }


    };

}
