module;

#include <vector>
#include <span>

export module helios.engine.rendering.texture.components:TextureBindingsComponent;

export namespace helios::rendering {


    template<typename TRenderHandles>
    struct TextureBindingsComponent {

        using TextureHandle = typename TRenderHandles::TextureHandle;

        std::vector<TextureHandle> targetHandles_;

    public:
        explicit TextureBindingsComponent(std::vector<TextureHandle>&& targetHandles)
        : targetHandles_(std::move(targetHandles)) {
        }

        std::span<TextureHandle> targetHandles() {
            return  targetHandles_;
        }

    };



}