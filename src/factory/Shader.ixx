module;

#include <string>

export module helios.engine.factory:Shader;

import helios.ecs.entity;
import helios.engine.rendering.shader;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class Shader {

        using UniformMapping = helios::engine::rendering::shader::types::UniformMapping;
        using ShaderSourceComponent = helios::engine::rendering::shader::components::ShaderSourceComponent;

        using ShaderMappingHandle = typename TRenderHandles::ShaderMappingHandle;
        using ShaderMappingEntity = ecs::entity::Entity<ecs::entity::EntityManager<ShaderMappingHandle>>;

        using ShaderEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::ShaderHandle>>;
        using ShaderHandle = typename TRenderHandles::ShaderHandle;

        using AttributeMapping = helios::engine::rendering::shader::types::AttributeMapping;

        using ShaderMappingBindingComponent = rendering::shader::components::ShaderMappingBindingComponent<
            ShaderMappingHandle
        >;
        using AttributeMappingsComponent = rendering::shader::components::AttributeMappingsComponent;

        template<typename TUniformScope>
        using UniformMappingsComponent = helios::engine::rendering::shader::components::UniformMappingsComponent<
            TUniformScope>;

        ShaderEntity entity_;

        ShaderMappingEntity shaderMappingEntity_;

    public:

        explicit Shader(
            helios::ecs::entity::EntityWorld& ecsWorld,
            ShaderEntity entity,
            const std::string& vertexShaderResource,
            const std::string& fragmentShaderResource)
        : entity_(entity), shaderMappingEntity_(ecsWorld.add<ShaderMappingHandle>()) {
            entity.template add<ShaderSourceComponent>(vertexShaderResource, fragmentShaderResource);
            entity.template add<ShaderMappingBindingComponent>(
                shaderMappingEntity_.handle()
            );
        }

        template<typename TUniformScope>
        Shader& addUniformMapping(UniformMapping&& mapping) {
            auto& mappingsComponent = entity_.template getOrAdd<UniformMappingsComponent<TUniformScope>>();

            mappingsComponent.addMapping(std::move(mapping));
            return *this;
        }

        Shader& addAttributeMapping(AttributeMapping&& mapping) {
            auto& mappingComponent = shaderMappingEntity_.template getOrAdd<
                AttributeMappingsComponent
            >();

            mappingComponent.addMapping(std::move(mapping));
            return *this;
        }

        ShaderEntity entity() const noexcept {
            return entity_;
        }

        ShaderHandle handle() const noexcept {
            return entity_.handle();
        }
    };


}