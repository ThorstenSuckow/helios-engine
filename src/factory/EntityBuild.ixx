module;

#include <vector>
#include <optional>
#include <cassert>

export module helios.engine.factory:EntityBuild;

import helios.ecs.entity;
import helios.core.common.types;
import helios.engine.rendering.mesh;
import helios.engine.rendering.common;

import helios.engine.rendering.vertexInput.types;


import helios.engine.core;
import helios.engine.spatial;

import :Shader;
import :ShaderFactory;

import :Mesh;
import :MeshFactory;
import :Material;
import :MaterialFactory;

import :MotionBehavior;
import :BoundsProperty;

import :Scene;

import :Renderable;

import :PositionProperty;
import :VelocityProperty;

import :InstanceBufferLayout;
import :InstanceBufferLayoutFactory;

export namespace helios::engine::factory {

    template<typename THandle, typename TRenderHandles>
    class EntityBuild {

        using MaterialData = helios::engine::rendering::common::types::MaterialData;

        using MaterialEntity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<typename TRenderHandles::MaterialHandle>>;

        using EntityWorld = helios::ecs::entity::EntityWorld;
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        using MeshHandle = typename TRenderHandles::MeshHandle;

        std::optional<Shader<TRenderHandles>> shader_;
        std::optional<Material<TRenderHandles>> material_;
        std::optional<Mesh<TRenderHandles>> mesh_;
        std::optional<InstanceBufferLayout<TRenderHandles>> instanceBufferLayout_;

        EntityWorld& ecsWorld_;

        Entity entity_;

        ShaderFactory<TRenderHandles>& shaderFactory_;
        MeshFactory<TRenderHandles>& meshFactory_;
        MaterialFactory<TRenderHandles>& materialFactory_;
        InstanceBufferLayoutFactory<TRenderHandles>& instanceBufferLayoutFactory_;
    public:

        EntityBuild(const EntityBuild&) = delete;
        EntityBuild& operator=(const EntityBuild&) = delete;
        EntityBuild(EntityBuild&&) = default;
        EntityBuild& operator=(EntityBuild&&) = default;

        explicit EntityBuild (
            EntityWorld& ecsWorld,
            ShaderFactory<TRenderHandles>& shaderFactory,
            MaterialFactory<TRenderHandles>& materialFactory,
            MeshFactory<TRenderHandles>& meshFactory,
            InstanceBufferLayoutFactory<TRenderHandles>& instanceBufferLayoutFactory
        ) :
        ecsWorld_(ecsWorld),
        shaderFactory_(shaderFactory),
        meshFactory_(meshFactory),
        materialFactory_(materialFactory),
        instanceBufferLayoutFactory_(instanceBufferLayoutFactory),
        entity_(ecsWorld.add<THandle>()) {
            entity_.setActive(true);
        }

        template<typename TMesh>
        EntityBuild&& withMesh() && {
            mesh_ = meshFactory_.template createMesh<TMesh>();
            (void)std::move(*this).template withBounds<TMesh>();
            return std::move(*this);
        }

        template<typename TMesh>
        requires requires { TMesh::boundsData(); }
        [[nodiscard]] EntityBuild&& withBounds() && {
            BoundsProperty::applyTo(entity_, TMesh::boundsData());
            return std::move(*this);
        }

        [[nodiscard]] EntityBuild&& withMaterial(MaterialEntity materialEntity) noexcept {

            material_ = materialFactory_.createMaterial(materialEntity);
            return std::move(*this);
        }

        [[nodiscard]] EntityBuild&& withMaterial(MaterialData material) noexcept {
            material_ = materialFactory_.createMaterial(material);
            return std::move(*this);
        }

        [[nodiscard]] EntityBuild&& withMotion() noexcept {
            MotionBehavior::applyTo(entity_);
            return std::move(*this);
        }

        template<typename TSpace>
        [[nodiscard]] EntityBuild&& setPosition(helios::math::vec3f position) noexcept {
            PositionProperty::applyTo<THandle, TSpace>(entity_, position);
            return std::move(*this);
        }

        template<typename TVelocitySpace>
        [[nodiscard]] EntityBuild&& setVelocity(helios::math::vec3f velocity) noexcept {
            VelocityProperty::applyTo<THandle, TVelocitySpace>(entity_, velocity);
            return std::move(*this);
        }

        template<typename TInstancedData>
        [[nodiscard]] EntityBuild&& withInstanceBufferLayout() && {
            instanceBufferLayout_ = instanceBufferLayoutFactory_.template createInstanceBufferLayout<TInstancedData>();
            return std::move(*this);
        }



        [[nodiscard]] EntityBuild&& inScene(Scene<TRenderHandles>& scene) {
            scene.addEntity(entity_);
            return std::move(*this);
        }

        [[nodiscard]] Entity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] EntityBuild&& makeRenderable(const bool instanced = false) noexcept {
            auto shader = shader_ ? *shader_ : shaderFactory_.defaultShader(instanced);

            if (instanced && !instanceBufferLayout_) {
                (void)std::move(*this).template withInstanceBufferLayout<rendering::common::types::DrawData>();
            }

            Renderable::applyTo(entity_, shader, *material_, *mesh_, instanceBufferLayout_);
            return std::move(*this);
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