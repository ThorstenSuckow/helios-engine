/**
 * @file RenderManager.ixx
 * @brief Batches render commands by target/viewport/material state and flushes them to the backend.
 */
module;

#include <vector>
#include <format>
#include "helios-engine-config.h"
#include <cassert>
#include <algorithm>
#include <iterator>
#include <exception>

export module helios.engine.rendering.RenderManager;

import helios.engine.rendering.RenderDataResolver;
import helios.engine.rendering.RenderBackend;

import helios.engine.scene.components;

import helios.engine.rendering.shader.components;
import helios.engine.rendering.renderTarget.components;
import helios.engine.rendering.mesh.components;
import helios.engine.rendering.vertexInput.types;
import helios.engine.rendering.vertexInput.components;
import helios.engine.rendering.vertexInput.AttributeBufferData;

import helios.engine.rendering.common.commands;
import helios.engine.rendering.common.types;
import helios.engine.scene.types;
import helios.ecs;

import helios.core.log;
import helios.engine.runtime.gameloop.types;

import helios.engine.core.container;

import helios.math;

import helios.engine.rendering.mesh.types;
import helios.engine.rendering.shader.types;

import helios.engine.rendering.renderPass;

using namespace helios::engine::scene::components;
using namespace helios::engine::core::container;

using namespace helios::ecs;
using namespace helios::engine::rendering::common::commands;
using namespace helios::engine::rendering::common::types;
using namespace helios::engine::rendering::mesh::types;
using namespace helios::engine::rendering::shader::types;
using namespace helios::engine::scene::types;
using namespace helios::ecs::common::types;
using namespace helios::engine::scene::types;
using namespace helios::core::log;
#define HELIOS_LOG_SCOPE "helios::engine::rendering::RenderManager"
export namespace helios::engine::rendering {

    /**
     * @brief Collects render commands into hierarchical batches and forwards them to the backend.
     *
     * @tparam TMemberHandle Renderable scene member handle type.
     */
    template<typename TRenderHandles, typename ...TMemberHandles>
    class RenderManager {

        using RenderTargetHandle = TRenderHandles::RenderTargetHandle;
        using ViewportHandle = TRenderHandles::ViewportHandle;
        using SceneHandle = TRenderHandles::SceneHandle;
        using TextureHandle = TRenderHandles::TextureHandle;
        using TextureSetHandle = TRenderHandles::TextureSetHandle;
        using MaterialHandle = TRenderHandles::MaterialHandle;
        using ShaderHandle = TRenderHandles::ShaderHandle;
        using ShaderMappingHandle = TRenderHandles::ShaderMappingHandle;
        using MeshHandle = TRenderHandles::MeshHandle;
        using InstanceBufferLayoutHandle = TRenderHandles::InstanceBufferLayoutHandle;
        using RenderPassHandle = TRenderHandles::RenderPassHandle;

        using ShaderMappingBindingComponent = engine::rendering::shader::components::ShaderMappingBindingComponent<ShaderMappingHandle>;
        using AttributeMappingsComponent = engine::rendering::shader::components::AttributeMappingsComponent;
        using VertexBufferLayoutComponent = engine::rendering::vertexInput::components::VertexBufferLayoutComponent;
        using InstanceBufferLayoutComponent = engine::rendering::vertexInput::components::InstanceBufferLayoutComponent;
        using MeshDataComponent = engine::rendering::mesh::components::MeshDataComponent;

        using AttributeBufferData = engine::rendering::vertexInput::AttributeBufferData;
        using MeshData = engine::rendering::mesh::types::MeshData;


        using RenderPassScheduler = helios::rendering::RenderPassScheduler<TRenderHandles>;

        /**
         * @brief Converts an entity handle to a batch index.
         *
         * @tparam THandle Handle type.
         * @param handle Handle to convert.
         * @return Batch index corresponding to the handle.
         */
        template<typename THandle>
        [[nodiscard]] constexpr static std::size_t entityHandleToBatchIndex(const THandle handle) noexcept {
            return handle.isValid() ? handle.entityId() + 1 : 0;
        }

        /**
         * @brief Clears active child batches and resets the parent batch active flag.
         *
         * @tparam TBatch Parent batch type.
         * @tparam TChildHandle Child batch element type.
         * @param batch Parent batch to reset.
         * @param activeBatchIndices Active child indices to clear.
         * @param batches Child batch storage.
         */
        template<typename TBatch, typename TChildHandle>
        static void clearActive(TBatch* batch, std::vector<std::size_t>& activeBatchIndices, std::vector<TChildHandle>& batches) {
            batch->isActive = false;
            for (auto idx: activeBatchIndices) {
                batches[idx].clear();
            }
            activeBatchIndices.clear();
        }

        /**
         * @brief Returns the existing child batch for a handle or activates a new one.
         *
         * @details Creates a new batch with the specified handle as its owner, whereas invalid handles will all
         * be added to bucket with index = 0.
         * The index for buckets with valid handles will be incremented by 1 to avoid collision with the invalid handle bucket,
         * since (0, 1) is a valid Handle that would otherwise end up in bucket 0.
         *
         * @tparam THandle Handle type used as index source.
         * @tparam TChildBatch Child batch type.
         * @param handle Handle selecting the batch slot.
         * @param batches Child batch storage.
         * @param activeBatchIndices Active child indices list.
         * @return Reference to the active child batch.
         */
        template<typename THandle, typename TChildBatch>
        static TChildBatch& addToBatch(const THandle handle, std::vector<TChildBatch>& batches, std::vector<std::size_t>& activeBatchIndices) {

            auto idx = entityHandleToBatchIndex(handle);
            if (idx >= batches.size()) {
                assert(idx <= 100'000 && "Unreasonable large idx.");
                batches.resize(idx + 1);
            }
            auto& batch = batches[idx];

            if (!batches[idx].isActive) {
                batch.handle = handle;
                batches[idx].isActive = true;
                activeBatchIndices.push_back(idx);
            }

            return batch;
        }

        struct DrawBatch {
            bool isActive{false};
            InstanceBufferLayoutHandle handle;
            std::vector<DrawData> drawData;
            DrawBatch() {
                drawData.reserve(DEFAULT_INSTANCE_DATA_CAPACITY);
            }
            void clear() {
                isActive = false;
                drawData.clear();
            }
        };


        /**
         * @brief Lowest-level batch collecting draw contexts for one mesh.
         */
        struct MeshBatch {
            bool isActive{false};
            MeshHandle handle;
            std::vector<DrawBatch> batches;
            std::vector<std::size_t> activeBatchIndices;
            MeshBatch() = default;
            [[nodiscard]] DrawBatch& getOrAdd(InstanceBufferLayoutHandle hnd) {
                return addToBatch(hnd, batches, activeBatchIndices);
            }
            void clear() {
                clearActive(this, activeBatchIndices, batches);
            }
        };

        /**
         * @brief Groups mesh batches for one material.
         */
        struct MaterialBatch {
            bool isActive{false};
            MaterialHandle handle;
            std::vector<MeshBatch> batches;
            std::vector<std::size_t> activeBatchIndices;
            MaterialBatch(){batches.reserve(MESH_INITIAL_STORAGE_CAPACITY);}
            [[nodiscard]] MeshBatch& getOrAdd(MeshHandle hnd) {
                return addToBatch(hnd, batches, activeBatchIndices);
            }
            void clear() {
                clearActive(this, activeBatchIndices, batches);
            }
        };

        /**
         * @brief Groups material batches for one texture.
         */
        struct TextureSetBatch {
            bool isActive{false};
            TextureSetHandle handle;
            std::vector<MaterialBatch> batches;
            std::vector<std::size_t> activeBatchIndices;
            TextureSetBatch(){batches.reserve(MATERIAL_INITIAL_STORAGE_CAPACITY);}
            [[nodiscard]] MaterialBatch& getOrAdd(MaterialHandle hnd) {
                return addToBatch(hnd, batches, activeBatchIndices);
            }
            void clear() {
                clearActive(this, activeBatchIndices, batches);
            }
        };

        /**
         * @brief Groups texture batches for one shader.
         */
        struct ShaderBatch {
            bool isActive{false};
            ShaderHandle handle;
            std::vector<TextureSetBatch> batches;
            std::vector<std::size_t> activeBatchIndices;
            ShaderBatch(){batches.reserve(TEXTURE_INITIAL_STORAGE_CAPACITY);}
            [[nodiscard]] TextureSetBatch& getOrAdd(TextureSetHandle hnd) {
                return addToBatch(hnd, batches, activeBatchIndices);
            }
            void clear() {
                clearActive(this, activeBatchIndices, batches);
            }
        };

        /**
         * @brief Groups shader batches for one viewport.
         */
        struct ViewportBatch {
            bool isActive{false};
            ViewportHandle handle;
            std::vector<ShaderBatch> batches;
            std::vector<std::size_t> activeBatchIndices;
            [[nodiscard]] ShaderBatch& getOrAdd(ShaderHandle hnd) {
                return addToBatch(hnd, batches, activeBatchIndices);
            }
            ViewportBatch(){batches.reserve(SHADER_INITIAL_STORAGE_CAPACITY);}
            void clear() {
                clearActive(this, activeBatchIndices, batches);
            }
        };

        /**
         * @brief Top-level batch grouping viewport batches per render target.
         */
        struct RenderTargetBatch {
            bool isActive{false};
            RenderTargetHandle handle;
            std::vector<ViewportBatch> batches;
            std::vector<std::size_t> activeBatchIndices;
            [[nodiscard]] ViewportBatch& getOrAdd(ViewportHandle hnd) {
                return addToBatch(hnd, batches, activeBatchIndices);
            }
            RenderTargetBatch(){batches.reserve(VIEWPORT_INITIAL_STORAGE_CAPACITY);}
            void clear() {
                clearActive(this, activeBatchIndices, batches);
            }
        };

        struct RenderPassBatch {
            bool isActive{false};
            RenderPassHandle handle;
            RenderTargetBatch batch;
            RenderPassBatch() = default;

            void clear() {
                isActive = false;
                batch.clear();
            }
        };


        /**
         * @brief Scoped logger used for debug and diagnostics output.
         */
        inline static auto& logger_ = LogManager::loggerForScope(HELIOS_LOG_SCOPE);


        /**
         * @brief Top-level render-target batch storage indexed by handle entity id.
         */
        std::vector<RenderPassBatch> renderPassBatches_;

        /**
         * @brief Active render-target indices used for frame-local flush traversal.
         */
        std::vector<EntityId> activeRenderPassIndices_;

        RenderPassScheduler renderPassScheduler_{};


         [[nodiscard]] std::optional<AttributeBufferData> resolveAttributeBufferData(
           const ShaderHandle shaderHandle,
           const MeshHandle meshHandle,
           const InstanceBufferLayoutHandle instanceLayoutHandle,
           ecs::entity::EntityManager<ShaderHandle>& shaderEntityManager,
           ecs::entity::EntityManager<MeshHandle>& meshEntityManager,
           ecs::entity::EntityManager<ShaderMappingHandle>& shaderMappingEntityManager,
           ecs::entity::EntityManager<InstanceBufferLayoutHandle>& instanceBufferLayoutEntityManager) noexcept {


            AttributeBufferData attributeBufferData{};

            auto shaderEntity = shaderEntityManager.entity(shaderHandle);
            auto meshEntity = meshEntityManager.entity(meshHandle);
            auto instanceBufferLayoutEntity = instanceBufferLayoutEntityManager.entity(instanceLayoutHandle);

            if (!shaderEntity || !meshEntity) {
                logger_.error("ShaderEntity and MeshEntity and InstanceBufferLayoutEntity expected, but not found");
                assert(false && "ShaderEntity or MeshEntity or InstanceBufferLayoutEntity not found");
                return std::nullopt;
            }

             auto *meshDataComponent = meshEntity->template get<MeshDataComponent>();
             if (!meshDataComponent) {
                 logger_.error("MeshDataComponent expected, but not found");
                 assert(false && "MeshDataComponent not found");
                 return std::nullopt;
             }
             attributeBufferData.meshData = &meshEntity->template get<MeshDataComponent>()->meshData;
             attributeBufferData.meshHandle =  meshEntity->handle().toVoid();

             auto* shaderMappingBinding = shaderEntity->template get<ShaderMappingBindingComponent>();
             if (!shaderMappingBinding) {
                 logger_.error("ShaderMappingBinding expected, but not found");
                 assert(false && "ShaderMappingBinding not found");
                 return std::nullopt;
             }

            // read out the shaderMappingBinding and assign the raw value of the
            // handle to the meshData. Check if shader and mesh mapping are compatible
            auto* meshShaderMappingBinding = meshEntity->template get<ShaderMappingBindingComponent>();
            if (meshShaderMappingBinding && shaderMappingBinding->targetHandle() != meshShaderMappingBinding->targetHandle()) {
                logger_.error("ShaderMappingBinding mismatch between shader and mesh");
                assert(false && "ShaderMappingBinding mismatch between shader and mesh");
                return std::nullopt;
            }

            auto shaderMappingsEntity = shaderMappingEntityManager.entity(shaderMappingBinding->targetHandle());
            if (!shaderMappingsEntity) {
                logger_.error("ShaderMapping entity expected, but not found");
                assert(false && "ShaderMapping entity not found");
                return std::nullopt;
            }
            auto* shaderAttributeMappingsComponent = shaderMappingsEntity->template get<AttributeMappingsComponent>();
            if (!shaderAttributeMappingsComponent) {
                logger_.error("AttributeMappingsComponent expected, but not found");
                assert(false && "AttributeMappingsComponent not found");
                return std::nullopt;
            }
            attributeBufferData.shaderAttributeMappings = &shaderAttributeMappingsComponent->shaderAttributeMappings;
            attributeBufferData.shaderMappingHandle = shaderMappingBinding->targetHandle().toVoid();

            auto* vertexBufferLayoutComponent = meshEntity->template get<VertexBufferLayoutComponent>();
            if (!vertexBufferLayoutComponent) {
                logger_.error("VertexBufferLayoutComponent expected, but not found");
                assert(false && "VertexBufferLayoutComponent not found");
                return std::nullopt;
            }
            attributeBufferData.vertexBufferLayout = &vertexBufferLayoutComponent->vertexBufferLayout;

            if (instanceBufferLayoutEntity) {
                auto* instanceBufferLayoutComponent = instanceBufferLayoutEntity->template get<InstanceBufferLayoutComponent>();
                if (!instanceBufferLayoutComponent) {
                    logger_.error("InstanceBufferLayoutComponent expected, but not found");
                    assert(false && "InstanceBufferLayoutComponent not found");
                    return std::nullopt;
                }
                attributeBufferData.instanceBufferLayout = &instanceBufferLayoutComponent->instanceBufferLayout;
                attributeBufferData.instanceBufferLayoutHandle = instanceLayoutHandle.toVoid();
            }


            return attributeBufferData;
        }



        [[nodiscard]] RenderPassBatch& ensureRenderPassBatch(
            RenderPassHandle renderPassHandle, RenderTargetHandle renderTargetHandle) {

             auto renderPassId = renderPassHandle.entityId();

             if (renderPassBatches_.size() <= renderPassId) {
                 renderPassBatches_.resize(renderPassId + 1);
             }

             auto& renderPassBatch = renderPassBatches_[renderPassId];
             auto& renderTargetBatch = renderPassBatch.batch;

             if (!renderPassBatch.isActive) {
                 renderPassBatch.isActive = true;
                 renderPassBatch.handle = renderPassHandle;
                 renderTargetBatch.isActive = true;
                 renderTargetBatch.handle = renderTargetHandle;

                 activeRenderPassIndices_.push_back(renderPassId);
             }

             if (renderTargetBatch.handle != renderTargetHandle) {
                 logger_.error(
                     "RenderPassBatch already configured with different RenderTargetHandle {0}, cannot configure with {1}",
                     renderTargetBatch.handle.entityId(), renderTargetHandle.entityId());
                 assert(false && "RenderPassBatch already configured with different RenderTargetHandle");
                 std::terminate();
             }

             return renderPassBatch;
         };

        /**
         * @brief Resolves the mesh batch for a render context and activates missing hierarchy nodes.
         *
         * @details Batches are scoped by render target and viewport.
         * A viewport is bound to exactly one scene, so sceneHandle is not required
         * as part of the batch key.
         *
         * @tparam TContextType Context type exposing render target, viewport, shader,
         * material, and mesh handles.
         * @param renderContext Render context used as batch key source.
         * @return Reference to the resolved mesh batch.
         */
        template<typename TContextType>
        auto& drawBatchFor(TContextType& renderContext) noexcept {


            auto& renderPassBatch = ensureRenderPassBatch(renderContext.renderPassHandle, renderContext.renderTargetHandle);
            auto& renderTargetBatch = renderPassBatch.batch;
            auto& viewportBatch = renderTargetBatch.getOrAdd(renderContext.viewportHandle);
            auto& shaderBatch = viewportBatch.getOrAdd(renderContext.shaderHandle);
            auto& textureSetBatch = shaderBatch.getOrAdd(renderContext.textureSetHandle);
            auto& materialBatch = textureSetBatch.getOrAdd(renderContext.materialHandle);
            auto& meshBatch = materialBatch.getOrAdd(renderContext.meshHandle);
            auto& drawBatch = meshBatch.getOrAdd(renderContext.instanceBufferLayoutHandle);

            return drawBatch;
        }

    public:

        [[nodiscard]] RenderPassScheduler& scheduler() {
            return renderPassScheduler_;
        }


        /**
         * @brief Flushes all active render-target batches to the backend.
         */
        bool execute(
            ecs::common::container::EcsDataContainer& ecsDataContainer,
            RenderDataResolver& renderDataResolver,
            RenderBackend& renderBackend,
            ecs::entity::EntityManager<MeshHandle>& meshEntityManager,
            ecs::entity::EntityManager<ShaderHandle>& shaderEntityManager,
            ecs::entity::EntityManager<ShaderMappingHandle>& shaderMappingEntityManager,
            ecs::entity::EntityManager<InstanceBufferLayoutHandle>& instanceBufferLayoutEntityManager
        ) noexcept {

            for (auto& schedule : renderPassScheduler_.schedules()) {

                for (auto& renderPassHandle : schedule.renderPassHandles()) {
                    auto renderPassIdx = renderPassHandle.entityId();
                    if (renderPassBatches_.size() <= renderPassIdx) {
                        continue;
                    }
                    auto& renderPassBatch = renderPassBatches_[renderPassIdx];

                    if (!renderPassBatch.isActive) {
                        continue;
                    }

                    auto& renderTargetBatch = renderPassBatch.batch;

                    if (auto renderData = renderDataResolver.resolveRenderTargetData(ecsDataContainer, renderTargetBatch.handle.value())) {
                        renderBackend.beginRenderTargetBatch(*renderData);
                    } else {
                        logger_.error("Failed to resolve render target data for batch");
                        assert(false && "Failed to resolve render target data for batch");
                        continue;
                    }

                    for (auto viewportIdx : renderTargetBatch.activeBatchIndices) {
                        auto& viewportBatch = renderTargetBatch.batches[viewportIdx];

                        if (auto renderData = renderDataResolver.resolveViewportData(ecsDataContainer, viewportBatch.handle.value())) {
                            renderBackend.beginViewportBatch(*renderData);
                        } else {
                            logger_.error("Failed to resolve viewport data for batch");
                            assert(false && "Failed to resolve viewport data for batch");
                            continue;
                        }

                        for (auto shaderIdx : viewportBatch.activeBatchIndices ) {
                            auto& shaderBatch = viewportBatch.batches[shaderIdx];

                            auto shaderData = renderDataResolver.resolveShaderData(ecsDataContainer, shaderBatch.handle.value());

                            if (shaderData) {
                                renderBackend.beginShaderBatch(*shaderData);
                            } else {
                                logger_.error("Failed to resolve shader data for batch");
                                assert(false && "Failed to resolve shader data for batch");
                                continue;
                            }

                            for (auto textureIdx : shaderBatch.activeBatchIndices ) {
                                auto& textureSetBatch = shaderBatch.batches[textureIdx];

                                auto validTextureBatch = textureSetBatch.handle.isValid();
                                // consider invalid (intentionally missing) textures
                                if (validTextureBatch) {

                                    if (auto textureSetData = renderDataResolver.resolveTextureSetData(ecsDataContainer, textureSetBatch.handle.value())) {
                                        renderBackend.beginTextureSetBatch(*textureSetData);
                                    } else {
                                        logger_.error("Failed to resolve texture data for batch");
                                        assert(false && "Failed to resolve texture data for batch");
                                        continue;
                                    }

                                }

                                for (auto materialIdx : textureSetBatch.activeBatchIndices) {
                                    auto& materialBatch = textureSetBatch.batches[materialIdx];

                                    if (auto materialData = renderDataResolver.resolveMaterialData(ecsDataContainer, materialBatch.handle.value())) {
                                        renderBackend.beginMaterialBatch(*materialData);
                                    } else {
                                        logger_.error("Failed to resolve material data for batch");
                                        assert(false && "Failed to resolve material data for batch");
                                        continue;
                                    }

                                    for (auto meshIdx : materialBatch.activeBatchIndices) {
                                        auto& meshBatch = materialBatch.batches[meshIdx];

                                        auto openglMeshData = renderDataResolver.resolveMeshData(ecsDataContainer, meshBatch.handle.value());

                                        if (openglMeshData) {
                                            renderBackend.beginMeshBatch(*openglMeshData);
                                        } else {
                                            logger_.error("Failed to resolve mesh data for batch");
                                            assert(false && "Failed to resolve mesh data for batch");
                                            continue;
                                        }

                                        for (auto drawOrInstanceBatchIdx : meshBatch.activeBatchIndices) {
                                            auto& drawOrInstanceBatch = meshBatch.batches[drawOrInstanceBatchIdx];

                                            auto attributeBufferData = resolveAttributeBufferData(
                                                shaderBatch.handle,
                                                meshBatch.handle,
                                                drawOrInstanceBatch.handle,
                                                shaderEntityManager,
                                                meshEntityManager,
                                                shaderMappingEntityManager,
                                                instanceBufferLayoutEntityManager
                                            );

                                            if (!attributeBufferData) {
                                                logger_.error("Failed to resolve attribute buffer data for batch");
                                                assert(false && "Failed to resolve attribute buffer data for batch");
                                                continue;
                                            }

                                            renderBackend.beginRenderBatch(*attributeBufferData);
                                            renderBackend.renderData(drawOrInstanceBatch.drawData);
                                            renderBackend.endRenderBatch();

                                        }

                                        renderBackend.endMeshBatch();
                                    } // materialBatch

                                    renderBackend.endMaterialBatch();
                                } //textureSetBatch

                                if (validTextureBatch) {
                                    renderBackend.endTextureSetBatch();
                                }
                            } // shader batch

                            renderBackend.endShaderBatch();
                        } // viewportBatch

                        renderBackend.endViewportBatch();
                    } //renderTargetBatch

                    renderBackend.endRenderTargetBatch();



                }
            }

            for (auto idx : activeRenderPassIndices_ ) {
                renderPassBatches_[idx].clear();
            }
            activeRenderPassIndices_.clear();

            return true;
        }


        /**
         * @brief Queues one draw context into the hierarchical batch structure.
         *
         * @details Activates missing nodes for render target, viewport, shader, material, and mesh,
         * then appends the draw context to the mesh batch for later rendering in `flush(...)`.
         *
         * @param renderCommand Command containing per-member render context.
         * @return `true` if the command was accepted.
         */
        template<typename TMemberHandle>
        bool submit(RenderSceneMemberCommand<TMemberHandle, TRenderHandles>&& renderCommand) noexcept {

            auto& renderContext = renderCommand.sceneMemberRenderContext;

            auto& drawBatch = drawBatchFor(renderContext);

            drawBatch.drawData.emplace_back(
                std::move(renderContext.drawData)
            );

            return true;
        }


        /**
         * @brief Registers this manager as handler for render commands.
         *
         * @param commandHandlerRegistry Command handler registry used at runtime.
         */
        bool init(
            ecs::command::CommandHandlerRegistry& commandHandlerRegistry,
            ecs::entity::EntityManager<RenderPassHandle>& renderPassEntityManager,
            ecs::entity::EntityManager<RenderTargetHandle>& renderTargetEntityManager
        ) noexcept {

            if (renderPassScheduler_.schedules().empty()) {
                logger_.error("RenderPassScheduler schedules not implemented yet");
                assert(false && "RenderPassSchedule schedules not available");
                std::terminate();
            }

            auto& schedule = renderPassScheduler_.schedules().back();
            auto& lastRenderPassHandle = schedule.renderPassHandles().back();

            auto renderPassEntity = renderPassEntityManager.entity(lastRenderPassHandle);
            if (!renderPassEntity) {
                logger_.error("RenderPass entity not found for handle {0}", lastRenderPassHandle.entityId());
                assert(false && "RenderPass entity not found");
                std::terminate();
            }
            auto* renderTargetBindingComponent = renderPassEntity->template get<
                helios::rendering::RenderTargetBindingComponent<TRenderHandles>
            >();
            if (!renderTargetBindingComponent) {
                logger_.error("RenderTargetBindingComponent not found for RenderPass entity {0}", lastRenderPassHandle.entityId());
                assert(false && "RenderTargetBindingComponent not found");
                std::terminate();
            }
            auto renderTargetEntity = renderTargetEntityManager.entity(renderTargetBindingComponent->targetHandle());
            if (!renderTargetEntity) {
                logger_.error("RenderTarget entity not found for handle {0}", renderTargetBindingComponent->targetHandle().entityId());
                assert(false && "RenderTarget entity not found");
                std::terminate();
            }

            auto* requestRenderTargetIdComponent = renderTargetEntity->template get<helios::rendering::RequestRenderTargetIdComponent>();
            if (!requestRenderTargetIdComponent) {
                logger_.error("RequestRenderTargetIdComponent not found for RenderTarget entity {0}", renderTargetBindingComponent->targetHandle().entityId());
                assert(false && "RequestRenderTargetIdComponent not found");
                std::terminate();
            }
            if (!requestRenderTargetIdComponent->isWindowRenderTarget) {
                logger_.error("Last RenderPass needs window render target");
                assert(false && "Last RenderPass needs window render target");
                std::terminate();
            }


            (commandHandlerRegistry.template handleCommands<
                RenderSceneMemberCommand<TMemberHandles, TRenderHandles>
            >(*this), ...);

            return true;

        };


        void reset(){/* intentionally noop */}


    };


}