module;

#include <optional>

export module helios.engine.rendering.common.types:MaterialData;

import helios.math;

export namespace helios::engine::rendering::common::types {

    struct MaterialData {

        /**
         * @brief Base color of the material.
         */
        std::optional<helios::math::vec4f> color;

        [[nodiscard]] bool operator==(const MaterialData& other) const noexcept {
            return color && other.color && color->same(*other.color, 0.0f);
        };
    };


}