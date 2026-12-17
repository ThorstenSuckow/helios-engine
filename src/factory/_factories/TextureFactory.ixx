module;

#include <vector>

export module helios.engine.factory:TextureFactory;

import helios.ecs;
import helios.engine.rendering.common.types;
import :Texture;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class TextureFactory {

        using EcsWorld = helios::ecs::entity::EntityWorld;

        using TextureHandle = typename TRenderHandles::TextureHandle;

        using TextureEntity = ecs::entity::Entity<ecs::entity::EntityManager<TextureHandle>>;

        EcsWorld& ecsWorld_;



    public:

        explicit TextureFactory(EcsWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        [[nodiscard]] Texture<TRenderHandles> createTexture() {
            auto entity = ecsWorld_.add<TextureHandle>();
            entity.setActive(true);
            return Texture<TRenderHandles>(entity);
        }



    };


}