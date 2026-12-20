module;

#include <vector>

export module helios.engine.rendering.renderPass.types:ShaderSet;

import :RenderPassType;

import helios.ecs;

export namespace helios::rendering {

    template<typename TRenderHandles>
    struct ShaderSetItem {

        using ShaderHandle = TRenderHandles::ShaderHandle;

        RenderPassType type;

        ShaderHandle shader{};

        ShaderHandle instancedShader{};

        ShaderHandle nonInstancedShader{};



    };

    template<typename TRenderHandles>
    class ShaderSet {

        using ShaderSetHandle = typename TRenderHandles::ShaderSetHandle;

        using EntityWorld = helios::ecs::entity::EntityWorld;

        std::vector<ShaderSetItem<TRenderHandles>> items_;

        ShaderSetHandle* handle_ = nullptr;

        EntityWorld& entityWorld_;

    public:

        explicit ShaderSet(EntityWorld& entityWorld, ShaderSetHandle* handle)
        : entityWorld_(entityWorld), handle_(handle) {}

         ShaderSet& add(ShaderSetItem<TRenderHandles>&& shaderSetItem) {

            items_.push_back(std::move(shaderSetItem));


            return *this;
        }





    };


}