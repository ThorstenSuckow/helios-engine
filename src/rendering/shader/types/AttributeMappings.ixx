/**
 * @file AttributeMapping.ixx
 * @brief Type that maps an attribute semantic to a shader vertex attribute name.
 */
module;

#include <string>
#include <array>
#include <cstddef>
#include <utility>
#include <cassert>
#include <bitset>
#include "helios-engine-config.h"

export module helios.engine.rendering.shader.types:AttributeMappings;

import helios.engine.rendering.vertexInput.types;

export namespace helios::engine::rendering::shader::types {
    /**
     * @brief Mapping entry from `UniformSemantics` to a concrete uniform name and location..
     */
    struct AttributeMapping {

        /**
         * @brief Semantic key used by runtime systems.
         */
        vertexInput::types::VertexAttributeSemantics semantics;

        /**
         * @brief Vertex attribute variable name expected by the shader program.
         */
        std::string name;

        unsigned int location;
    };

    class AttributeMappings {

        /**
         * @brief Number of supported vertex attribute semantics.
         */
        static constexpr auto VertexAttributeSemanticsCount = static_cast<std::size_t>(
            std::to_underlying(vertexInput::types::VertexAttributeSemantics::size_)
        );

        /**
         * @brief Mapping table from semantic index to vertex attribute name.
         */
        std::array<AttributeMapping, VertexAttributeSemanticsCount> items_{};
        std::bitset<VertexAttributeSemanticsCount> active_;

;
    public:


        /**
         * @brief Constructs mappings from one or more semantic/name entries.
         * @tparam TMappings Mapping entry types compatible with `AttributeMapping`.
         * @param mapping Mapping entries assigned into `mappings` by semantic index.
         * @details
         * The constructor asserts that each semantic value is within the valid
         * `[0, VertexAttributeSemanticsCount)` range.
         */
        template<typename ...TMappings>
        requires (std::same_as<std::remove_cvref_t<TMappings>, AttributeMapping> && ...)
        explicit AttributeMappings(TMappings&& ... mapping)
        {
#if HELIOS_DEBUG
            (assert(std::to_underlying(mapping.semantics) < VertexAttributeSemanticsCount
                && "VertexAttributeSemantics value out of range in AttributeMappings constructor"), ...);
#endif

            (addMapping(std::move(mapping)), ...);
        }


        void addMapping(AttributeMapping&& mapping) {
            const auto idx = std::to_underlying(mapping.semantics);
            items_[idx] = std::move(mapping);
            active_.set(idx);
        }


        [[nodiscard]] const std::array<AttributeMapping, VertexAttributeSemanticsCount>& items() const noexcept {
            return items_;
        };

        [[nodiscard]] std::bitset<VertexAttributeSemanticsCount> active() const noexcept {
            return active_;
        }

    };
}