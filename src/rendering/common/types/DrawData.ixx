/**
 * @file DrawData.ixx
 * @brief Per-instance payload used by rendering paths.
 */

module;

export module helios.engine.rendering.common.types.DrawData;

import helios.math;

export namespace helios::engine::rendering::common::types {
    
    struct DrawData {
        /**
         * @brief Model transform matrix for one rendered instance.
         */
        math::mat4f modelMatrix;

        /**
         * @brief Normalized age value. 0.0 begin of life, 1.0 end of life.
         */
        float normalizedAge = 0.0f;
    };
}

