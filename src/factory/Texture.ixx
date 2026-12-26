module;


#include <optional>
#include <exception>
#include <cassert>

export module helios.engine.factory:Texture;

import helios.ecs.entity;
import helios.engine.rendering.common.types;
import helios.engine.core.components;

import helios.engine.rendering.texture.components;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class Texture {

        using ColorComponent = helios::engine::core::components::ColorComponent;

        using TextureHandle = typename TRenderHandles::TextureHandle;
        using EntityManager = ecs::entity::EntityManager<TextureHandle>;
        using TextureEntity = ecs::entity::Entity<EntityManager>;


        std::optional<TextureEntity> entity_;

    public:

        Texture() = default;

        explicit Texture(TextureEntity textureEntity)
        : entity_(textureEntity) {}


        [[nodiscard]] TextureEntity entity() const noexcept {
            if (!entity_) {
                assert(false && "Texture entity is not initialized.");
                std::terminate();
            }
            return entity_.value();
        }

        [[nodiscard]] TextureHandle handle() const noexcept {
            if (!entity_) {
                assert(false && "Texture entity is not initialized.");
                std::terminate();
            }
            return entity_.value().handle();
        }


    };

}
