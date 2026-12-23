/**
 * @file IsFrustumCullerLike.ixx
 * @brief Concept that validates frustum-culling strategy types.
 */
module;

#include<concepts>

export module helios.engine.scene.concepts.IsFrustumCullerLike;

import helios.ecs.common.types;
import helios.engine.scene.types.CullingContext;

using namespace helios::ecs::common::types;
using namespace helios::engine::scene::types;
export namespace helios::engine::scene::concepts {

    /**
     * @brief Constrains types that expose the culling API used by scene extraction systems.
     */
    template <typename T, typename TMemberHandle>
    concept IsFrustumCullerLike = requires(T& t, const TMemberHandle entityHandle, const CullingContext<TMemberHandle>& cullingContext)
    {
        {t.shouldRender(cullingContext)}-> std::same_as<bool>;

    };

}