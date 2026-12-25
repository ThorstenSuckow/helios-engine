module;

#include <cstdint>
#include <array>
#include <cassert>

export module helios.engine.factory:TextureSet;

import helios.ecs.entity;

import :Texture;

export namespace helios::engine::factory {

    template<typename TRenderHandles, std::uint8_t TTextureSetSize = 1>
    class TextureSet {

        using TextureSetHandle = typename TRenderHandles::TextureSetHandle;
        using EntityManager = ecs::entity::EntityManager<TextureSetHandle>;
        using TextureSetEntity = ecs::entity::Entity<EntityManager>;

        using Texture = Texture<TRenderHandles>;

        TextureSetEntity entity_;

        std::array<TextureSetEntity, TTextureSetSize> textures_;
        std::uint8_t textureCount_ = 0;

    public:

        explicit TextureSet(TextureSetEntity textureSetEntity)
        : entity_(textureSetEntity) {}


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

            textures_[textureCount_++] = std::move(texture);
            return *this;
        }


    };

}
