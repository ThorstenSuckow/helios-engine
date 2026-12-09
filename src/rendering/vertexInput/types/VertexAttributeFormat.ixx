module;

#include<cstdint>
#include<utility>

export module helios.engine.rendering.vertexInput.types:VertexAttributeFormat;
import :VertexAttributeType;


export namespace helios::engine::rendering::vertexInput::types {


    struct VertexAttributeFormat {
        std::uint32_t locationCount;
        std::uint32_t componentsPerLocation;
        std::uint32_t locationStrideBytes;


        /**
         * @brief Maps engine attribute type to OpenGL attribute format details.
         *
         * @param attributeType Engine-side vertex attribute type.
         * @return Expanded format used to configure one or multiple attribute locations.
         */
        [[nodiscard]] static VertexAttributeFormat from(VertexAttributeType attributeType) noexcept {

            switch (attributeType) {
                case VertexAttributeType::Float:
                    return VertexAttributeFormat{1, 1, 0};
                case VertexAttributeType::Vec2f:
                    return VertexAttributeFormat{1, 2, 0};
                case VertexAttributeType::Vec3f:
                    return VertexAttributeFormat{1, 3, 0};
                case VertexAttributeType::Vec4f:
                    return VertexAttributeFormat{1, 4, 0};
                case VertexAttributeType::Mat4f:
                    return VertexAttributeFormat{4, 4, sizeof(float) * 4};
                default:
                    std::unreachable();
            }
        }
    };
};


