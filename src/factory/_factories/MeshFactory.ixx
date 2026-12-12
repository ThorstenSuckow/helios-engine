module;

#include <vector>
#include <optional>

export module helios.engine.factory:MeshFactory;

import helios.core.common.types;
import helios.ecs.entity.EntityWorld;
import helios.ecs.entity;
import helios.engine.rendering.mesh;

import :Mesh;


export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class MeshFactory {

        struct MeshTypeIdDomain{};
        using MeshTypeId = helios::core::common::types::TypeId<MeshTypeIdDomain>;


        using MeshData = rendering::mesh::types::MeshData;

        using EntityWorld = helios::ecs::entity::EntityWorld;

        using MeshEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::MeshHandle>>;

        using MeshHandle = typename TRenderHandles::MeshHandle;

        EntityWorld& ecsWorld_;

        std::vector<std::optional<helios::engine::factory::Mesh<TRenderHandles>>> meshStorage_;


        template<typename TMesh>
        helios::engine::factory::Mesh<TRenderHandles> getOrAddMesh() {
            auto typeId = MeshTypeId::template id<TMesh>().value();
            if (meshStorage_.size() <= typeId) {
                meshStorage_.resize(typeId + 1);
            }
            if (!meshStorage_[typeId]) {
                auto entity = ecsWorld_.add<MeshHandle>();
                entity.setActive(true);
                meshStorage_[typeId].emplace(entity, TMesh::meshData());
            }

            return *meshStorage_[typeId];
        }
    public:

        MeshFactory(const MeshFactory&) = delete;
        MeshFactory& operator=(const MeshFactory&) = delete;
        MeshFactory(MeshFactory&&) = delete;
        MeshFactory& operator=(MeshFactory&&) = delete;

        explicit MeshFactory (EntityWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        template<typename TMesh>
        Mesh<TRenderHandles> createMesh() {
            return getOrAddMesh<TMesh>();
        }


    };

}

