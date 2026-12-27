module;

#include <utility>

export module helios.engine.factory:TextureSetFactory;

import helios.ecs;
import helios.engine.rendering.common.types;
import :TextureSet;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class TextureSetFactory {
        using EcsWorld = helios::ecs::entity::EntityWorld;

        using TextureSetHandle = typename TRenderHandles::TextureSetHandle;

        using TextureSetEntity = ecs::entity::Entity<ecs::entity::EntityManager<TextureSetHandle>>;

        EcsWorld& ecsWorld_;



    public:

        explicit TextureSetFactory(EcsWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        template<typename ... TTextures>
        [[nodiscard]] TextureSet<TRenderHandles> createTextureSet(TTextures&& ...textures) {

            auto entity = ecsWorld_.add<TextureSetHandle>();
            entity.setActive(true);
            return TextureSet<TRenderHandles>(entity, std::forward<TTextures>(textures)...);

        }



    };


}