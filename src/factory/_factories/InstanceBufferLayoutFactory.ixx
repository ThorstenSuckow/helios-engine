module;

#include <vector>
#include <optional>

export module helios.engine.factory:InstanceBufferLayoutFactory;

import helios.core.common.types;
import helios.ecs.entity.EntityWorld;
import helios.ecs.entity;
import helios.engine.rendering.mesh;

import :InstanceBufferLayout;


export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class InstanceBufferLayoutFactory {

        struct InstanceBufferLayoutTypeIdDomain{};
        using InstanceBufferLayoutTypeId = helios::core::common::types::TypeId<InstanceBufferLayoutTypeIdDomain>;


        using MeshData = rendering::mesh::types::MeshData;

        using EntityWorld = helios::ecs::entity::EntityWorld;


        using MeshHandle = typename TRenderHandles::MeshHandle;

        EntityWorld& ecsWorld_;

        std::vector<std::optional<InstanceBufferLayout<TRenderHandles>>> instanceBufferLayoutStorage_;


        template<typename TInstanceDataLayout>
        InstanceBufferLayout<TRenderHandles> getOrAdd() {
            auto typeId = InstanceBufferLayoutTypeId::template id<TInstanceDataLayout>().value();
            if (instanceBufferLayoutStorage_.size() <= typeId) {
                instanceBufferLayoutStorage_.resize(typeId + 1);
            }
            if (!instanceBufferLayoutStorage_[typeId]) {
                auto entity = ecsWorld_.add<typename TRenderHandles::InstanceBufferLayoutHandle>();
                entity.setActive(true);
                instanceBufferLayoutStorage_[typeId].emplace(
                    entity,
                    helios::engine::rendering::vertexInput::types::InstanceBufferLayout::template from<TInstanceDataLayout>());
            }

            return *instanceBufferLayoutStorage_[typeId];
        }
    public:

        InstanceBufferLayoutFactory(const InstanceBufferLayoutFactory&) = delete;
        InstanceBufferLayoutFactory& operator=(const InstanceBufferLayoutFactory&) = delete;
        InstanceBufferLayoutFactory(InstanceBufferLayoutFactory&&) = delete;
        InstanceBufferLayoutFactory& operator=(InstanceBufferLayoutFactory&&) = delete;

        explicit InstanceBufferLayoutFactory (EntityWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        template<typename TInstanceDataLayout>
        InstanceBufferLayout<TRenderHandles> createInstanceBufferLayout() {
            return getOrAdd<TInstanceDataLayout>();
        }


    };

}

