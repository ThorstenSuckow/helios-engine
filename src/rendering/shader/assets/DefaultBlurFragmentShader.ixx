module;

#include <string>
#include <cassert>
export module helios.engine.rendering.shader.assets:DefaultBlurFragmentShader;


namespace {
    constexpr std::string_view DefaultBlurFragmentShader = R"(
        #version 410 core

        out vec4 FragColor;
        in vec2 TexCoords;

        #ifdef HELIOS_USE_HORIZONTAL_BLUR
            uniform bool isHorizonal = true;
        #else
            uniform bool isHorizonal = false;
        #endif

        const float weight[5] = float[] (0.2270270270, 0.1945945946, 0.1216216216, 0.0540540541, 0.0162162162);

        uniform sampler2D inputTexture0;

        vec3 blur (vec3 result) {
            vec2 texOffset = 1.0 / textureSize(inputTexture0, 0); // gets size of single texel
            if (isHorizonal) {
                for(int i = 1; i < 5; ++i) {
                    result += texture(inputTexture0, TexCoords + vec2(texOffset.x * i, 0.0)).rgb * weight[i];
                    result += texture(inputTexture0, TexCoords - vec2(texOffset.x * i, 0.0)).rgb * weight[i];
                }
            } else {
                for(int i = 1; i < 5; ++i) {
                    result += texture(inputTexture0, TexCoords + vec2(0.0, texOffset.y * i)).rgb * weight[i];
                    result += texture(inputTexture0, TexCoords - vec2(0.0, texOffset.y * i)).rgb * weight[i];
                }
            }
            return result;
            }

        void main() {
            vec3 result = blur(texture(inputTexture0, TexCoords).rgb * weight[0]);

            FragColor = vec4(result, 1.0);
        }
    )";

    constexpr auto versionPos = DefaultBlurFragmentShader.find("#version");
    constexpr auto insertPos = DefaultBlurFragmentShader.find('\n', versionPos);

    static_assert(insertPos != std::string_view::npos, "Couldn't find newline after Version property");

};

export namespace helios::engine::rendering::shader::assets {

    constexpr std::string defaultBlurXFragmentShader() {
        auto source = std::string{DefaultBlurFragmentShader};
        source.insert(insertPos + 1, "#define HELIOS_USE_HORIZONTAL_BLUR 1\n");
        return source;
    }

    constexpr std::string defaultBlurYFragmentShader() {
        return std::string{DefaultBlurFragmentShader};

    }

    constexpr std::string defaultBlurFragmentShader(const bool isHorizontal) {
        return isHorizontal ? defaultBlurXFragmentShader() : defaultBlurYFragmentShader();
    }


}
