module;

#include <string>

export module helios.engine.rendering.shader.assets:DefaultFragmentShader;

namespace {
        constexpr std::string_view DefaultFragmentShader = R"(
        #version 410 core

        out vec4 FragColor;

        uniform vec4 color;

        void main() {
            FragColor = color;
        }

    )";

};

export namespace helios::engine::rendering::shader::assets {


    constexpr std::string defaultFragmentShader() {
        return std::string{DefaultFragmentShader};
    }


}
