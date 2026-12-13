module;

#include <vector>

export module helios.engine.factory:MaterialFactory;

import helios.ecs;
import helios.engine.rendering.common.types;
import :Material;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class MaterialFactory {

        using EcsWorld = helios::ecs::entity::EntityWorld;

        using MaterialData = helios::engine::rendering::common::types::MaterialData;

        using MaterialHandle = typename TRenderHandles::MaterialHandle;

        using MaterialEntity = ecs::entity::Entity<ecs::entity::EntityManager<MaterialHandle>>;

        std::vector<Material<TRenderHandles>> materials_;

        EcsWorld& ecsWorld_;

        Material<TRenderHandles>& getOrAdd(MaterialData& materialData) {
            for (auto& mat : materials_) {
                if (mat.materialData() == materialData) {
                    return mat;
                }
            }
            auto materialEntity = ecsWorld_.add<MaterialHandle>();
            materialEntity.setActive(true);
            materials_.emplace_back(materialEntity, materialData);
            return materials_.back();
        }

        Material<TRenderHandles>& getOrAdd(MaterialEntity materialEntity) {

            for (auto& mat : materials_) {
                if (mat.entity() == materialEntity) {
                    return mat;
                }
            }

            materials_.emplace_back(materialEntity);
            return materials_.back();
        }

    public:

        explicit MaterialFactory(EcsWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        [[nodiscard]] Material<TRenderHandles> createMaterial(MaterialData& material) {
            return getOrAdd(material);
        }

        [[nodiscard]] Material<TRenderHandles> createMaterial(MaterialEntity materialEntity) {
            return getOrAdd(materialEntity);
        }


    };


}