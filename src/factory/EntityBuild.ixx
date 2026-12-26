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


import :TextureSet;
import :TextureFactory;

import :MotionBehavior;
import :BoundsProperty;

import :Scene;

import :Renderable;
import :RenderTarget;

import :PositionProperty;
import :VelocityProperty;

import :InstanceBufferLayout;
import :InstanceBufferLayoutFactory;

import :RenderPass;

export namespace helios::engine::factory {

    template<typename THandle, typename TRenderHandles>
    class EntityBuild {

        using MaterialData = helios::engine::rendering::common::types::MaterialData;

        using MaterialEntity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<typename TRenderHandles::MaterialHandle>>;

        using EntityWorld = helios::ecs::entity::EntityWorld;
        using Entity = helios::ecs::entity::Entity<helios::ecs::entity::EntityManager<THandle>>;

        using RenderTarget = RenderTarget<TRenderHandles>;

        using MeshHandle = typename TRenderHandles::MeshHandle;

        using RenderPass = RenderPass<TRenderHandles>;

        template<std::size_t TTextureCount>
        using TextureSet = TextureSet<TRenderHandles, TTextureCount>;

        using TextureSetHandle = typename TRenderHandles::TextureSetHandle;

        std::optional<Shader<TRenderHandles>> shader_ = std::nullopt;
        std::optional<Material<TRenderHandles>> material_ = std::nullopt;
        std::optional<TextureSetHandle> textureSetHandle_ = std::nullopt;
        std::optional<Mesh<TRenderHandles>> mesh_ = std::nullopt;
        std::optional<InstanceBufferLayout<TRenderHandles>> instanceBufferLayout_ = std::nullopt;

        EntityWorld& ecsWorld_;

        Entity entity_;

        ShaderFactory<TRenderHandles>& shaderFactory_;
        MeshFactory<TRenderHandles>& meshFactory_;
        MaterialFactory<TRenderHandles>& materialFactory_;
        TextureFactory<TRenderHandles>& textureFactory_;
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
            TextureFactory<TRenderHandles>& textureFactory,
            MeshFactory<TRenderHandles>& meshFactory,
            InstanceBufferLayoutFactory<TRenderHandles>& instanceBufferLayoutFactory
        ) :
        ecsWorld_(ecsWorld),
        shaderFactory_(shaderFactory),
        meshFactory_(meshFactory),
        materialFactory_(materialFactory),
        textureFactory_(textureFactory),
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
        EntityBuild&& withBounds() && {
            BoundsProperty::applyTo(entity_, TMesh::boundsData());
            return std::move(*this);
        }

        EntityBuild&& withMaterial(MaterialEntity materialEntity) noexcept {

            material_ = materialFactory_.createMaterial(materialEntity);
            return std::move(*this);
        }

        EntityBuild&& withMaterial(MaterialData material) noexcept {
            material_ = materialFactory_.createMaterial(material);
            return std::move(*this);
        }

        template<std::size_t TTextureCount>
        EntityBuild&& withTextureSet(TextureSet<TTextureCount>&& textureSet) noexcept {
            textureSetHandle_ = textureSet.handle();
            return std::move(*this);
        }

        EntityBuild&& withMotion() noexcept {
            MotionBehavior::applyTo(entity_);
            return std::move(*this);
        }

        template<typename TSpace>
        EntityBuild&& setPosition(helios::math::vec3f position) noexcept {
            PositionProperty::applyTo<THandle, TSpace>(entity_, position);
            return std::move(*this);
        }

        template<typename TVelocitySpace>
        EntityBuild&& setVelocity(helios::math::vec3f velocity) noexcept {
            VelocityProperty::applyTo<THandle, TVelocitySpace>(entity_, velocity);
            return std::move(*this);
        }

        template<typename TInstancedData>
        EntityBuild&& withInstanceBufferLayout() && {
            instanceBufferLayout_ = instanceBufferLayoutFactory_.template createInstanceBufferLayout<TInstancedData>();
            return std::move(*this);
        }



        EntityBuild&& inScene(Scene<TRenderHandles>& scene) {
            scene.addEntity(entity_);
            return std::move(*this);
        }

        [[nodiscard]] Entity entity() const noexcept {
            return entity_;
        }

        EntityBuild&& withShader(Shader<TRenderHandles> shader) noexcept {
            shader_ = shader;
            return std::move(*this);
        }

        EntityBuild&& makeRenderable(const RenderPass& renderPass, const bool instanced = false) noexcept {
            auto shader = shader_ ? *shader_ : shaderFactory_.defaultShader(instanced, textureSetHandle_ ? true : false);

            if (instanced && !instanceBufferLayout_) {
                (void)std::move(*this).template withInstanceBufferLayout<rendering::common::types::DrawData>();
            }

            Renderable::applyTo(
                entity_,
                renderPass,
                shader,
                material_,
                mesh_,
                textureSetHandle_,
                instanceBufferLayout_
            );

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