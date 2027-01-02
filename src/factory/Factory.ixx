module;

#include <cstdint>
#include <string>
#include <optional>
#include <cassert>

export module helios.engine.factory:Factory;

import helios.ecs.entity.EntityWorld;

import helios.engine.rendering.mesh;
import helios.engine.rendering.shader;

import helios.engine.core.components;

import helios.math;

import :TextureSet;
import :TextureSetFactory;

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
import :RenderPassFactory;
import :RenderPass;
import :Viewport;
import :ViewportBuilder;
import :CameraBuilder;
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
        using Viewport = Viewport<TRenderHandles>;

        using RenderPass = RenderPass<TRenderHandles>;
        using RenderTarget = RenderTarget<TRenderHandles>;

        EntityWorld& ecsWorld_;
        WindowFactory windowFactory_;
        TextureSetFactory<TRenderHandles> textureSetFactory_;
        RenderTargetFactory<TRenderHandles> renderTargetFactory_;
        SceneFactory sceneFactory_;
        MeshFactory<TRenderHandles> meshFactory_;
        ShaderFactory<TRenderHandles> shaderFactory_;
        MaterialFactory<TRenderHandles> materialFactory_;
        TextureFactory<TRenderHandles> textureFactory_;
        InstanceBufferLayoutFactory<TRenderHandles> instanceBufferLayoutFactory_;
        RenderPassFactory<TRenderHandles> renderPassFactory_;
        CameraBuilder<TRenderHandles> cameraBuilder_;

    public:

        Factory(const Factory&) = delete;
        Factory& operator=(const Factory&) = delete;
        Factory(Factory&&) = delete;
        Factory& operator=(Factory&&) = delete;

        explicit Factory (EntityWorld& ecsWorld) :
        ecsWorld_(ecsWorld),
        windowFactory_(ecsWorld),
        textureSetFactory_(ecsWorld),
        renderTargetFactory_(ecsWorld),
        sceneFactory_(ecsWorld),
        meshFactory_(ecsWorld),
        shaderFactory_(ecsWorld),
        materialFactory_(ecsWorld),
        textureFactory_(ecsWorld),
        instanceBufferLayoutFactory_(ecsWorld),
        renderPassFactory_(ecsWorld)
        {}

        template<typename TWindowHandle>
        Window<TWindowHandle, TRenderHandles> createWindow(
            const std::string& title, const std::uint32_t width, const std::uint32_t height
        ) {
            return windowFactory_.createWindow<TWindowHandle, TRenderHandles>(
                title, width, height
            );
        }

        template<typename TRenderTargetHandle>
        RenderTarget createRenderTargetFrom(
            Window<TRenderTargetHandle, TRenderHandles>& window
            ) {
            auto* sizeCmp = window.renderTarget().entity().template get<
                spatial::components::Size2DComponent
            >();

            assert(sizeCmp && "Window must have a Size2DComponent");

            return renderTargetFactory_.createRenderTarget(
                static_cast<std::uint32_t>(sizeCmp->value()[0]),
                static_cast<std::uint32_t>(sizeCmp->value()[1]),
                false
            );
        }

        ViewportBuilder<TRenderHandles> buildViewport(Viewport& viewport)  {
            auto viewportBuilder = ViewportBuilder<TRenderHandles>(ecsWorld_, viewport);
            return viewportBuilder;
        }

        ViewportBuilder<TRenderHandles> buildViewport(
            const helios::math::vec4f rect = {0.0f, 0.0f, 1.0f, 1.0f}
        )  {
            using ViewportHandle = typename TRenderHandles::ViewportHandle;

            auto viewportBuilder = ViewportBuilder<TRenderHandles>(ecsWorld_)
                .setRect(rect);

            return viewportBuilder;
        }

        Scene<TRenderHandles> createScene() {
            return sceneFactory_.createScene<TRenderHandles>();
        }

        template<typename TMesh>
        Mesh<TRenderHandles> createMesh() {
            return meshFactory_.template createMesh<TMesh>();
        }

        Shader<TRenderHandles> defaultScreenShader(const std::size_t textureCount) {
            return shaderFactory_.defaultScreenShader(textureCount);
        }


        Shader<TRenderHandles> defaultShader(const bool instanced) {
            return shaderFactory_.defaultShader(instanced);
        }

        template<typename THandle>
        EntityBuild<THandle, TRenderHandles> create() {
            return EntityBuild<THandle, TRenderHandles>(
                ecsWorld_,
                shaderFactory_,
                materialFactory_,
                textureFactory_,
                meshFactory_,
                instanceBufferLayoutFactory_
            );
        }

        RenderPass createRenderPass(Viewport& viewport, RenderTarget& out) {
            return renderPassFactory_.createRenderPass(viewport, out);
        }

        template<typename ... TTextures>
        TextureSet<TRenderHandles> createTextureSet(TTextures&& ...textures) {

            auto textureSet = textureSetFactory_.createTextureSet(
                std::forward<TTextures>(textures)...
            );

            return textureSet;
        }

        CameraBuilder<PerspectiveCamera<TRenderHandles>, TRenderHandles> buildCamera(const float fovYRadians, const float aspectRatio) {
            return CameraBuilder<PerspectiveCamera<TRenderHandles>, TRenderHandles>(ecsWorld_)
                .setPerspective(fovYRadians, aspectRatio);
        }

        template<template <typename> typename TCameraType>
        CameraBuilder<TCameraType<TRenderHandles>, TRenderHandles> buildCamera(const float fovYRadians, const float aspectRatio)
        requires std::is_same_v<TCameraType<TRenderHandles>, PerspectiveCamera<TRenderHandles>> {
            return CameraBuilder<TCameraType<TRenderHandles>, TRenderHandles>(ecsWorld_).setPerspective(fovYRadians, aspectRatio);
        }

        template<template <typename> typename TCameraType>
        CameraBuilder<TCameraType<TRenderHandles>, TRenderHandles> buildCamera() {
            return CameraBuilder<TCameraType<TRenderHandles>, TRenderHandles>(ecsWorld_);
        }

        template<typename TDrawHandle, typename TWindowHandle>
        RenderPass createRenderPass(
            Window<TWindowHandle, TRenderHandles>& window,
            TextureSet<TRenderHandles>&& textureSet, helios::math::vec4f viewportRect = {0.0F, 0.0F, 1.0F, 1.0F}) {

            auto scene = createScene();
            auto camera = buildCamera<OrthographicCamera>().done().inScene();

            auto viewport = buildViewport(viewportRect)
                .setBackgroundColor(helios::rendering::Colors::Black)
                .render(scene)
                .with(camera);

            auto renderTarget = window.renderTarget();
            auto renderPass = createRenderPass(viewport, renderTarget);

            create<TDrawHandle>().template
               withMesh<Quad>()
               .withShader(defaultScreenShader(textureSet.textureCount()))
               .withMaterial({.color = helios::rendering::Colors::Blue})
               .inScene(scene)
               .withTextureSet(std::move(textureSet))
               .makeRenderable();

            return renderPass;
        }
    };

}