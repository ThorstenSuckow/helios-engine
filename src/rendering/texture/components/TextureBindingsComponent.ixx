module;

#include <array>

export module helios.engine.rendering.texture.components:TextureBindingsComponent;

export namespace helios::rendering {


    template<typename TRenderHandles, std::size_t TTextureCount>
    struct TextureBindingsComponent {

        using TextureHandle = typename TRenderHandles::TextureHandle;

        std::array<TextureHandle, TTextureCount> targetHandles;

    };



}