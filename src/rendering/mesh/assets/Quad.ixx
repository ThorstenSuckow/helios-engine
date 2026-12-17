/**
 * @file Quad.ixx
 * @brief Quad2D mesh asset with positions, normals, UVs, and indexed triangles.
 */
module;

#include <span>
#include <array>

export module helios.engine.rendering.mesh.assets:Quad;

import helios.math;
import helios.engine.rendering.common.types;
import helios.engine.rendering.mesh.types.PrimitiveType;
import helios.engine.rendering.mesh.types.MeshData;

using namespace helios::engine::rendering::common::types;
using namespace helios::engine::rendering::mesh::types;
export namespace helios::engine {

    struct Quad {


        static constexpr std::array<Vertex, 4> vertices{
            {
                {{-1.0f,  1.0f, 0.0f}, { 0.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
                {{ 1.0f,  1.0f, 0.0f}, { 0.0f,  0.0f,  0.0f}, {1.0f, 1.0f}},
                {{ 1.0f, -1.0f, 0.0f}, { 0.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
                {{-1.0f, -1.0f, 0.0f}, { 0.0f,  0.0f,  0.0f}, {0.0f, 0.0f}}
            }
        };


        static constexpr std::array<unsigned int, 6> indices = {
            0, 1, 2, 0, 2, 3
        };


        static constexpr PrimitiveType primitiveType = PrimitiveType::Triangles;

        static MeshData meshData() {
            return MeshData{
                std::span{vertices},
                std::span{indices},
                primitiveType
            };

        };

        static helios::math::aabbf boundsData() {
            return helios::math::aabbf{
                -1.0f, -1.0f, -0.0f, 1.0f, 1.0f, 0.0f
            };
        }

    };

}