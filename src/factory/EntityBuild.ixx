module;

#include <vector>
#include <optional>
#include <cassert>

export module helios.engine.factory:EntityBuild;

import helios.ecs.entity;
import helios.core.common.types;
import helios.engine.rendering.mesh;
import :Mesh;
import :MeshFactory;

export namespace helios::engine::factory {

    template<typename THandle, typename TRenderHandles>
    class EntityBuild {



        using EntityWorld = helios::ecs::entity::EntityWorld;
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        using MeshHandle = typename TRenderHandles::MeshHandle;

        std::optional<Mesh<TRenderHandles>> mesh_;

        EntityWorld& ecsWorld_;

        Entity entity_;

        MeshFactory<TRenderHandles>& meshFactory_;

    public:

        EntityBuild(const EntityBuild&) = delete;
        EntityBuild& operator=(const EntityBuild&) = delete;
        EntityBuild(EntityBuild&&) = default;
        EntityBuild& operator=(EntityBuild&&) = default;

        explicit EntityBuild (EntityWorld& ecsWorld, MeshFactory<TRenderHandles>& meshFactory) :
        ecsWorld_(ecsWorld),
        meshFactory_(meshFactory),
        entity_(ecsWorld.add<THandle>()) {
            entity_.setActive(true);
        }

        template<typename TMesh>
        EntityBuild&& withMesh() && {
            mesh_ = meshFactory_.template createMesh<TMesh>();
            return std::move(*this);
        }

        [[nodiscard]] Entity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] Mesh<TRenderHandles>& mesh() noexcept {
            assert(mesh_ && "Mesh not set. Call withMesh(...) before accessing mesh().");
            return *mesh_;
        }

    };

}