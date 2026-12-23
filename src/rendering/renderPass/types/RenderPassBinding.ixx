module;

#include <optional>

export module helios.engine.rendering.renderPass.types:RenderPassBinding;


export namespace helios::rendering {

    template<typename TRenderHandles>
    class RenderPassBinding {

        using RenderPassHandle = typename TRenderHandles::RenderPassHandle;
        using ShaderHandle = typename TRenderHandles::ShaderHandle;

        RenderPassHandle renderPassHandle_{};
        ShaderHandle shaderHandle_{};


    public:
        explicit RenderPassBinding(RenderPassHandle renderPassHandle, ShaderHandle shaderHandle)
        : renderPassHandle_(renderPassHandle), shaderHandle_(shaderHandle) {}

        [[nodiscard]] RenderPassHandle renderPassHandle() const noexcept {
            return renderPassHandle_;
        }

        [[nodiscard]] ShaderHandle shaderHandle() const noexcept {
            return shaderHandle_;
        }
    };



}
