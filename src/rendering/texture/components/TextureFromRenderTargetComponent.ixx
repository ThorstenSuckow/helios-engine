module;

#include <cstdint>
#include <optional>

export module helios.engine.rendering.texture.components:TextureFromRenderTargetComponent;


export namespace helios::rendering {

    /**
     * @brief Component indicating that a texture is sourced from a render target.
     *
     * @details
     * This component is used to mark textures that are generated from render targets,
     * allowing systems to identify and handle them appropriately.
     */
    template <typename TRenderHandles>
    struct TextureFromRenderTargetComponent {

        using HandleType = typename TRenderHandles::RenderTargetHandle;

        HandleType targetHandle_;

        std::uint32_t renderTargetId_{};

    public:

        TextureFromRenderTargetComponent() = default;

        void setTargetHandle(HandleType handle) noexcept {
            targetHandle_ = handle;
        }

        void setRenderTargetId(std::uint32_t id) noexcept {
            renderTargetId_ = id;
        }


        [[nodiscard]] std::uint32_t renderTargetId() const noexcept {
            return renderTargetId_;
        }

        [[nodiscard]] HandleType targetHandle() const noexcept {
            return targetHandle_;
        }

    };

}
