module;


#include <optional>


export module helios.engine.factory:ShaderFactory;

import helios.ecs.entity.EntityWorld;
import helios.ecs.entity;
import :Shader;
import helios.engine.rendering.shader;
import helios.engine.rendering.vertexInput;

export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class ShaderFactory {

        using EntityWorld = helios::ecs::entity::EntityWorld;

        using ShaderEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::ShaderHandle>>;

        using ShaderHandle = typename TRenderHandles::ShaderHandle;

        EntityWorld& ecsWorld_;

        std::optional<Shader<TRenderHandles>> defaultShader_;
        std::optional<Shader<TRenderHandles>> defaultTexturedShader_;
        std::optional<Shader<TRenderHandles>> defaultInstancedShader_;
        std::optional<Shader<TRenderHandles>> defaultInstancedTexturedShader_;
        std::vector<std::optional<Shader<TRenderHandles>>> defaultScreenShader_;
        std::optional<Shader<TRenderHandles>> defaultBlurXShader_;
        std::optional<Shader<TRenderHandles>> defaultBlurYShader_;
        std::optional<Shader<TRenderHandles>> defaultDilationShader_;


    public:

        ShaderFactory(const ShaderFactory&) = delete;
        ShaderFactory& operator=(const ShaderFactory&) = delete;
        ShaderFactory(ShaderFactory&&) = delete;
        ShaderFactory& operator=(ShaderFactory&&) = delete;

        explicit ShaderFactory (EntityWorld& ecsWorld) : ecsWorld_(ecsWorld) {}


        Shader<TRenderHandles> defaultBlurXShader() {
            return defaultBlurShader(true);
        }

        Shader<TRenderHandles> defaultBlurYShader() {
            return defaultBlurShader(false);
        }

        Shader<TRenderHandles> defaultDilationShader() {

            using namespace helios::engine::rendering::shader::types;
            using namespace helios::engine::rendering::shader::assets;
            using namespace helios::engine::rendering::vertexInput::types;

            defaultScreenShader(1);

            if (defaultDilationShader_) {
                return defaultDilationShader_.value();
            }


            auto entity = ecsWorld_.add<ShaderHandle>();
            entity.setActive(true);

            auto shader = Shader<TRenderHandles>(
                ecsWorld_,
                entity,
                defaultScreenVertexShader(),
                defaultDilationFragmentShader()
            );

            shader.addAttributeMapping(AttributeMapping{
                  .semantics = VertexAttributeSemantics::Position,
                  .name = "position",
                  .location= 0
              });

            shader.addAttributeMapping(AttributeMapping{
               .semantics = VertexAttributeSemantics::Normal,
               .name = "normal",
               .location= 1
            });

            shader.addAttributeMapping(AttributeMapping{
               .semantics = VertexAttributeSemantics::TextureCoordinates,
               .name = "texCoords",
               .location= 2
            });

            shader.template addUniformMapping<UniformScope::Material>(
                UniformMapping{UniformSemantics::InputTexture0, "inputTexture0"});

            shader.template addUniformMapping<UniformScope::Material>(
                UniformMapping{UniformSemantics::InputTexture1, "inputTexture1"});

            defaultDilationShader_ = shader;


            return shader;
        }

        Shader<TRenderHandles> defaultBlurShader(bool isHorizontal = false) {

            using namespace helios::engine::rendering::shader::types;
            using namespace helios::engine::rendering::shader::assets;
            using namespace helios::engine::rendering::vertexInput::types;

            defaultScreenShader(1);

            if (isHorizontal && defaultBlurXShader_) {
                return defaultBlurXShader_.value();
            }

            if (!isHorizontal && defaultBlurYShader_) {
                return defaultBlurYShader_.value();
            }


            auto entity = ecsWorld_.add<ShaderHandle>();
            entity.setActive(true);

            auto shader = Shader<TRenderHandles>(
                ecsWorld_,
                entity,
                defaultScreenVertexShader(),
                defaultBlurFragmentShader(isHorizontal)
            );

            shader.addAttributeMapping(AttributeMapping{
                  .semantics = VertexAttributeSemantics::Position,
                  .name = "position",
                  .location= 0
              });

            shader.addAttributeMapping(AttributeMapping{
               .semantics = VertexAttributeSemantics::Normal,
               .name = "normal",
               .location= 1
            });

            shader.addAttributeMapping(AttributeMapping{
               .semantics = VertexAttributeSemantics::TextureCoordinates,
               .name = "texCoords",
               .location= 2
            });

            shader.template addUniformMapping<UniformScope::Material>(
                UniformMapping{UniformSemantics::InputTexture0, "inputTexture0"});

            shader.template addUniformMapping<UniformScope::Material>(
                UniformMapping{UniformSemantics::InputTexture1, "inputTexture1"});

            if (isHorizontal) {
                defaultBlurXShader_ = shader;
            } else {
                defaultBlurYShader_ = shader;
            }

            return shader;
        }



        Shader<TRenderHandles> defaultScreenShader(std::size_t textureCount) {
            using namespace helios::engine::rendering::shader::types;
            using namespace helios::engine::rendering::shader::assets;
            using namespace helios::engine::rendering::vertexInput::types;

            auto entity = ecsWorld_.add<ShaderHandle>();
            entity.setActive(true);

            constexpr bool instanced = false;
            const bool useTexture = textureCount > 0;
            (void)defaultShader(instanced, useTexture);

            if (defaultScreenShader_.size() <= textureCount) {
                defaultScreenShader_.resize(textureCount + 1);
            }

            if (!defaultScreenShader_[textureCount]) {
                defaultScreenShader_[textureCount] = Shader<TRenderHandles>(
                    ecsWorld_,
                    entity,
                    defaultScreenVertexShader(),
                    defaultFragmentShader(textureCount)
                );

                defaultScreenShader_[textureCount]->addAttributeMapping(AttributeMapping{
                      .semantics = VertexAttributeSemantics::Position,
                      .name = "position",
                      .location= 0
                  });

                defaultScreenShader_[textureCount]->addAttributeMapping(AttributeMapping{
                   .semantics = VertexAttributeSemantics::Normal,
                   .name = "normal",
                   .location= 1
                });

                defaultScreenShader_[textureCount]->addAttributeMapping(AttributeMapping{
                   .semantics = VertexAttributeSemantics::TextureCoordinates,
                   .name = "texCoords",
                   .location= 2
                });

                defaultScreenShader_[textureCount]->template addUniformMapping<UniformScope::Material>(
                    UniformMapping{UniformSemantics::InputTexture0, "inputTexture0"});
                defaultScreenShader_[textureCount]->template addUniformMapping<UniformScope::Material>(
                   UniformMapping{UniformSemantics::InputTexture1, "inputTexture1"});
            }

            return *defaultScreenShader_[textureCount];
        }


        Shader<TRenderHandles> defaultShader(const bool instanced, const bool useTexture = false) {

            if (instanced) {
                if (useTexture && defaultInstancedTexturedShader_) {
                    return *defaultInstancedTexturedShader_;
                }
                if (!useTexture && defaultInstancedShader_) {
                    return *defaultInstancedShader_;
                }
            } else {
                if (useTexture && defaultTexturedShader_) {
                    return *defaultTexturedShader_;
                }
                if (!useTexture && defaultShader_) {
                    return *defaultShader_;
                }
            }

            using namespace helios::engine::rendering::shader::types;
            using namespace helios::engine::rendering::shader::assets;
            using namespace helios::engine::rendering::vertexInput::types;

            auto entity = ecsWorld_.add<ShaderHandle>();
            entity.setActive(true);

            auto shader = Shader<TRenderHandles>(
                ecsWorld_,
                entity,
                defaultVertexShader(instanced),
                defaultFragmentShader(useTexture)
            );

            if (instanced) {
                if (useTexture) {
                    defaultInstancedTexturedShader_ = shader;
                } else {
                    defaultInstancedShader_ = shader;
                }
            } else  {
                if (useTexture) {
                    defaultTexturedShader_ = shader;
                } else {
                    defaultShader_ = shader;
                }
            }

            shader.template addUniformMapping<UniformScope::Pass>(
                UniformMapping{UniformSemantics::ProjectionMatrix, "projectionMatrix"});
            shader.template addUniformMapping<UniformScope::Pass>(
               UniformMapping{UniformSemantics::InputTexture0, "inputTexture0"});
            shader.template addUniformMapping<UniformScope::Pass>(
                UniformMapping{UniformSemantics::InputTexture1, "inputTexture1"});
            shader.template addUniformMapping<UniformScope::Pass>(
                UniformMapping{UniformSemantics::ViewMatrix, "viewMatrix"});
            shader.template addUniformMapping<UniformScope::Draw>(
                UniformMapping{UniformSemantics::ModelMatrix, "modelMatrix"});
            shader.template addUniformMapping<UniformScope::Material>(
                UniformMapping{UniformSemantics::MaterialBaseColor, "color"});
            shader.template addUniformMapping<UniformScope::Material>(
                UniformMapping{UniformSemantics::InputTexture0, "inputTexture0"});
            shader.template addUniformMapping<UniformScope::Material>(
                UniformMapping{UniformSemantics::InputTexture1, "inputTexture1"});

            shader.addAttributeMapping(AttributeMapping{
                .semantics = VertexAttributeSemantics::Position,
                .name = "position",
                .location= 0
            });

            shader.addAttributeMapping(AttributeMapping{
               .semantics = VertexAttributeSemantics::Normal,
               .name = "normal",
               .location= 1
            });

            shader.addAttributeMapping(AttributeMapping{
               .semantics = VertexAttributeSemantics::TextureCoordinates,
               .name = "texCoords",
               .location= 2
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

