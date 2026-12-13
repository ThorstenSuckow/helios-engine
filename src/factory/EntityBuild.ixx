module;

#include <vector>
#include <optional>
#include <cassert>

export module helios.engine.factory:EntityBuild;

import helios.ecs.entity;
import helios.core.common.types;
import helios.engine.rendering.mesh;
import helios.engine.rendering.common;

import :Mesh;
import :MeshFactory;
import :Material;
import :MaterialFactory;

export namespace helios::engine::factory {

    template<typename THandle, typename TRenderHandles>
    class EntityBuild {

        using MaterialData = helios::engine::rendering::common::types::MaterialData;

        using EntityWorld = helios::ecs::entity::EntityWorld;
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        using MeshHandle = typename TRenderHandles::MeshHandle;

        std::optional<Mesh<TRenderHandles>> mesh_;
        std::optional<Material<TRenderHandles>> material_;

        EntityWorld& ecsWorld_;

        Entity entity_;

        MeshFactory<TRenderHandles>& meshFactory_;
        MaterialFactory<TRenderHandles>& materialFactory_;

    public:

        EntityBuild(const EntityBuild&) = delete;
        EntityBuild& operator=(const EntityBuild&) = delete;
        EntityBuild(EntityBuild&&) = default;
        EntityBuild& operator=(EntityBuild&&) = default;

        explicit EntityBuild (
            EntityWorld& ecsWorld,
            MeshFactory<TRenderHandles>& meshFactory,
            MaterialFactory<TRenderHandles>& materialFactory
        ) :
        ecsWorld_(ecsWorld),
        meshFactory_(meshFactory),
        materialFactory_(materialFactory),
        entity_(ecsWorld.add<THandle>()) {
            entity_.setActive(true);
        }

        template<typename TMesh>
        EntityBuild&& withMesh() && {
            mesh_ = meshFactory_.template createMesh<TMesh>();
            return std::move(*this);
        }

        [[nodiscard]] EntityBuild&& withMaterial(MaterialData material) noexcept {
            material_ = materialFactory_.createMaterial(material);
            return std::move(*this);
        }

        [[nodiscard]] Entity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] Mesh<TRenderHandles>& mesh() noexcept {
            assert(mesh_ && "Mesh not set. Call withMesh(...) before accessing mesh().");
            return *mesh_;
        }

        [[nodiscard]] Material<TRenderHandles>& material() noexcept {
            assert(material_ && "Material not set. Call withMaterial(...) before accessing material().");
            return *material_;
        }

    };

}