module;


#include <optional>


export module helios.engine.factory:ShaderFactory;

import helios.ecs.entity.EntityWorld;
import helios.ecs.entity;
import :Shader;
import helios.engine.rendering.shader;
import helios.engine.rendering.vertexInput;

export namespace helios::engine::factory {

    class ShaderFactory {

        using EntityWorld = helios::ecs::entity::EntityWorld;


        template<typename TRenderHandles>
        using ShaderEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::ShaderHandle>>;

        template<typename TRenderHandles>
        using ShaderHandle = typename TRenderHandles::ShaderHandle;

        EntityWorld& ecsWorld_;

    public:

        ShaderFactory(const ShaderFactory&) = delete;
        ShaderFactory& operator=(const ShaderFactory&) = delete;
        ShaderFactory(ShaderFactory&&) = delete;
        ShaderFactory& operator=(ShaderFactory&&) = delete;

        explicit ShaderFactory (EntityWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        template<typename TRenderHandles>
        Shader<TRenderHandles> defaultShader(const bool instanced) {

            using namespace helios::engine::rendering::shader::types;
            using namespace helios::engine::rendering::shader::assets;
            using namespace helios::engine::rendering::vertexInput::types;

            auto entity = ecsWorld_.add<ShaderHandle<TRenderHandles>>();
            entity.setActive(true);

            auto shader = Shader<TRenderHandles>(
                ecsWorld_,
                entity,
                instanced
                    ? defaultVertexShader(true)
                    : defaultVertexShader(false),
                defaultFragmentShader()
            );

            shader.template addUniformMapping<UniformScope::Pass>(
                UniformMapping{UniformSemantics::ProjectionMatrix, "projectionMatrix"});
            shader.template addUniformMapping<UniformScope::Pass>(
                UniformMapping{UniformSemantics::ViewMatrix, "viewMatrix"});
            shader.template addUniformMapping<UniformScope::Draw>(
                UniformMapping{UniformSemantics::ModelMatrix, "modelMatrix"});
            shader.template addUniformMapping<UniformScope::Material>(
                UniformMapping{UniformSemantics::MaterialBaseColor, "color"});

            shader.addAttributeMapping(AttributeMapping{
                .semantics = VertexAttributeSemantics::Position,
                .name = "position",
                .location= 0
            });

            if (instanced) {
                shader.addAttributeMapping(AttributeMapping{
                    .semantics = VertexAttributeSemantics::InstancedModelMatrix,
                    .name = "modelMatrix",
                    .location= 4
                });
            }


            return shader;
        }


    };

}

