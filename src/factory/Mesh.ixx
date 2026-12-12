module;


export module helios.engine.factory:Mesh;

import helios.ecs.entity;

import helios.engine.rendering.mesh;
import helios.engine.rendering.common.types;

import helios.engine.rendering.vertexInput;
import helios.engine.rendering.shader;


export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class Mesh {

        using ShaderMappingHandle = typename TRenderHandles::ShaderMappingHandle;
        using MeshHandle = typename TRenderHandles::MeshHandle;
        using MeshEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::MeshHandle>>;


        using MeshData  = helios::engine::rendering::mesh::types::MeshData;
        using MeshDataComponent     = helios::engine::rendering::mesh::components::MeshDataComponent;
        using MeshUploadRequestComponent = helios::engine::rendering::mesh::components::MeshUploadRequestComponent;
        using VertexBufferLayoutComponent = helios::engine::rendering::vertexInput::components::VertexBufferLayoutComponent;
        using ShaderMappingBindingComponent = helios::engine::rendering::shader::components::ShaderMappingBindingComponent<ShaderMappingHandle>;
        using VertexBufferLayout = helios::engine::rendering::vertexInput::types::VertexBufferLayout;
        using Vertex = helios::engine::rendering::common::types::Vertex;

        MeshEntity entity_;


    public:

        explicit Mesh(MeshEntity entity, const MeshData& meshData)
        : entity_(entity) {

            entity.template add<MeshDataComponent>(meshData);
            entity.template add<MeshUploadRequestComponent>();
            entity.template add<VertexBufferLayoutComponent>(VertexBufferLayout::from<Vertex>());
           // entity.template add<ShaderMappingBindingComponent<ShaderMappingHandle>>(defaultShaderMappings.handle());


        }


        MeshEntity entity() const noexcept {
            return entity_;
        }

        MeshHandle handle() const noexcept {
            return entity_.handle();
        }
    };


}