module;

#include <cstdint>
#include <string>
#include <optional>

export module helios.engine.factory:Factory;

import helios.ecs.entity.EntityWorld;

import helios.engine.rendering.mesh;
import helios.engine.rendering.shader;

import :RenderTargetFactory;
import :Scene;
import :SceneFactory;
import :Window;
import :WindowFactory;
import :MeshFactory;
import :Mesh;
import :Shader;
import :ShaderFactory;
import :EntityBuild;
import :Material;
import :MaterialFactory;

import :InstanceBufferLayoutFactory;

export namespace helios::engine::factory {

    /**
     * @brief Factory for creating engine-level resources and entities.
     *
     * @details The Factory provides methods to create engine-level resources
     * (e.g. render targets, viewports, cameras) and entities with their associated
     * components. It abstracts away the details of entity creation and component
     * initialization, providing a convenient interface for constructing complex
     * objects in the engine.
     */
    template<typename TRenderHandles>
    class Factory {

        using EntityWorld = helios::ecs::entity::EntityWorld;
        using MeshData = helios::engine::rendering::mesh::types::MeshData;
;

        EntityWorld& ecsWorld_;
        WindowFactory windowFactory_;
        RenderTargetFactory<TRenderHandles> renderTargetFactory_;
        SceneFactory sceneFactory_;
        MeshFactory<TRenderHandles> meshFactory_;
        ShaderFactory<TRenderHandles> shaderFactory_;
        MaterialFactory<TRenderHandles> materialFactory_;
        InstanceBufferLayoutFactory<TRenderHandles> instanceBufferLayoutFactory_;

    public:

        Factory(const Factory&) = delete;
        Factory& operator=(const Factory&) = delete;
        Factory(Factory&&) = delete;
        Factory& operator=(Factory&&) = delete;

        explicit Factory (EntityWorld& ecsWorld) :
        ecsWorld_(ecsWorld),
        windowFactory_(ecsWorld),
        renderTargetFactory_(ecsWorld),
        sceneFactory_(ecsWorld),
        meshFactory_(ecsWorld),
        shaderFactory_(ecsWorld),
        materialFactory_(ecsWorld),
        instanceBufferLayoutFactory_(ecsWorld) {}

        template<typename TWindowHandle>
        Window<TWindowHandle, TRenderHandles> createWindow(
            const std::string& title, const std::uint32_t width, const std::uint32_t height
        ) {
            return windowFactory_.createWindow<TWindowHandle, TRenderHandles>(
                title, width, height
            );
        }

        template<typename TRenderTargetHandle>
        RenderTarget<TRenderHandles> from(
            const Window<TRenderTargetHandle, TRenderHandles>& window
        ) {
            return RenderTarget<TRenderHandles>(window.renderTargetEntity());
        }

        Scene<TRenderHandles> createScene() {
            return sceneFactory_.createScene<TRenderHandles>();
        }

        template<typename TMesh>
        Mesh<TRenderHandles> createMesh() {
            return meshFactory_.template createMesh<TMesh>();
        }


        Shader<TRenderHandles> defaultShader(const bool instanced) {
            return shaderFactory_.defaultShader(instanced);
        }

        template<typename THandle>
        EntityBuild<THandle, TRenderHandles> create() {
            return EntityBuild<THandle, TRenderHandles>(
                ecsWorld_, shaderFactory_, materialFactory_, meshFactory_, instanceBufferLayoutFactory_
            );
        }

    };

}