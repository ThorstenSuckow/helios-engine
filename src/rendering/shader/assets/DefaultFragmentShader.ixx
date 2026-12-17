module;

#include <string>

export module helios.engine.rendering.shader.assets:DefaultFragmentShader;

namespace {
        constexpr std::string_view DefaultFragmentShader = R"(
        #version 410 core

        out vec4 FragColor;

        in vec2 TexCoords;

        uniform vec4 color;

        uniform sampler2D colorTexture;

        void main() {
#ifdef HELIOS_USE_TEXTURE
            FragColor = texture(colorTexture, TexCoords);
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


    constexpr std::string defaultFragmentShader(const bool useTexture) {
        auto source = std::string{DefaultFragmentShader};

        if (useTexture) {
            source.insert(insertPos + 1 , "\n#define HELIOS_USE_TEXTURE 1\n");
        }
        return source;
    }


}
