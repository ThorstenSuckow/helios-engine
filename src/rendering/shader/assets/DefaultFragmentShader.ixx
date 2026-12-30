module;

#include <string>

export module helios.engine.rendering.shader.assets:DefaultFragmentShader;

namespace {
        constexpr std::string_view DefaultFragmentShader = R"(
        #version 410 core

        out vec4 FragColor;

        in vec2 TexCoords;

        uniform vec4 color;

#ifdef HELIOS_USE_INPUT_TEXTURE_0
        uniform sampler2D inputTexture0;
#endif

#ifdef HELIOS_USE_INPUT_TEXTURE_1
        uniform sampler2D inputTexture1;
#endif


        void main() {

#if defined(HELIOS_USE_INPUT_TEXTURE_0) && defined(HELIOS_USE_INPUT_TEXTURE_1)

    vec4 background  = texture(inputTexture0, TexCoords);
    vec4 foreground = texture(inputTexture1, TexCoords);

    FragColor = vec4(background.rgb * 0.8 + foreground.rgb, 1.0);

#elif defined(HELIOS_USE_INPUT_TEXTURE_0)
    FragColor = texture(inputTexture0, TexCoords);
#elif defined(HELIOS_USE_INPUT_TEXTURE_1)
    FragColor = texture(inputTexture1, TexCoords);
#else
    FragColor = color;
#endif
        }

    )";

    constexpr auto versionPos = DefaultFragmentShader.find("#version");
    constexpr auto insertPos = DefaultFragmentShader.find('\n', versionPos);

    static_assert(insertPos != std::string_view::npos, "Couldn't find newline after Version property");

};

export namespace helios::engine::rendering::shader::assets {


    constexpr std::string defaultFragmentShader(const std::size_t textureCount) {
        auto source = std::string{DefaultFragmentShader};

        for (std::size_t i = 0; i < textureCount; ++i) {
            source.insert(insertPos + 1 , "\n#define HELIOS_USE_INPUT_TEXTURE_" + std::to_string(i) + " 1\n");
        }

        return source;
    }


}
