module;

#include <string>
#include <cassert>
export module helios.engine.rendering.shader.assets:DefaultDilationFragmentShader;


namespace {
    constexpr std::string_view DefaultDilationFragmentShader = R"(
        #version 410 core

        out vec4 FragColor;
        in vec2 TexCoords;

        const int radius = 6;


        uniform sampler2D inputTexture0;

        vec3 dilate(vec3 color) {

            vec3 newColor = color;

            vec2 texelSize = 1.0 / textureSize(inputTexture0, 0);

            for (int u = -radius; u <= radius; ++u) {
                for (int v = -radius; v <= radius; ++v) {

                    vec2 offset = vec2(u, v);
                    if (length(offset) > radius) {
                        continue;
                    }

                    offset *= texelSize;
                    newColor = max(newColor, texture(inputTexture0, TexCoords + offset).rgb);
                }
            }

            return newColor;
        }

        void main() {
            FragColor = vec4(dilate(texture(inputTexture0, TexCoords).rgb), 1.0);
        }
    )";

    constexpr auto versionPos = DefaultDilationFragmentShader.find("#version");
    constexpr auto insertPos = DefaultDilationFragmentShader.find('\n', versionPos);

    static_assert(insertPos != std::string_view::npos, "Couldn't find newline after Version property");

};

export namespace helios::engine::rendering::shader::assets {

    constexpr std::string defaultDilationFragmentShader() {
        auto source = std::string{DefaultDilationFragmentShader};
        return source;
    }



}
