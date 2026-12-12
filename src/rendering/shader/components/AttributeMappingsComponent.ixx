/**
* @file AttributeMappingsBindingComponent.ixx
 * @brief Component that stores semantic-to-vertex-attribute-name mappings for shader usage.
 */
module;

#include <memory>

export module helios.engine.rendering.shader.components:AttributeMappingsComponent;

import helios.engine.rendering.shader.types;

export namespace helios::engine::rendering::shader::components {

    /**
     * @brief Stores shader attribute names indexed by `ShaderAttributeSemantics`.
     */
    struct AttributeMappingsComponent {

        types::AttributeMappings shaderAttributeMappings;

        void addMapping(types::AttributeMapping&& mapping) {
            shaderAttributeMappings.addMapping(std::move(mapping));
        }

    };

}