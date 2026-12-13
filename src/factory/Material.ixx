module;


export module helios.engine.factory:Material;

import helios.ecs.entity;
import helios.engine.rendering.common.types;
import helios.engine.core.components;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class Material {

        using MaterialData = helios::engine::rendering::common::types::MaterialData;

        using ColorComponent = helios::engine::core::components::ColorComponent;

        using MaterialHandle = typename TRenderHandles::MaterialHandle;
        using EntityManager = ecs::entity::EntityManager<MaterialHandle>;
        using MaterialEntity = ecs::entity::Entity<EntityManager>;

        MaterialEntity entity_;

        MaterialData materialData_;

    public:

        explicit Material(MaterialEntity materialEntity, MaterialData& materialData)
        : entity_(materialEntity), materialData_(materialData) {

            if (materialData.color) {
                entity_.template add<ColorComponent>(*materialData.color);
            }

        }

        explicit Material(MaterialEntity materialEntity)
       : entity_(materialEntity) {
            materialData_ = MaterialData{};

            if (auto* colorCmp = entity_.template get<ColorComponent>()) {
                materialData_.color = colorCmp->value();
            }
        }


        [[nodiscard]] MaterialData& materialData() noexcept {
            return materialData_;
        }


        [[nodiscard]] MaterialEntity entity() const noexcept {
            return entity_;
        }

        [[nodiscard]] MaterialHandle handle() const noexcept {
            return entity_.handle();
        }


    };

}
