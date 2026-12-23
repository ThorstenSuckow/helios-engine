module;

#include <string>
#include <cassert>
export module helios.engine.rendering.shader.assets:DefaultScreenVertexShader;


namespace {
    constexpr std::string_view DefaultScreenVertexShader = R"(
        #version 410 core

        layout(location = 0) in vec3 aPos;
        layout(location = 1) in vec3 aNormal;
        layout(location = 2) in vec2 aTexCoords;

        out vec2 TexCoords;

        void main() {
            TexCoords = aTexCoords;
            gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);
        }
    )";


};

export namespace helios::engine::rendering::shader::assets {


    constexpr std::string defaultScreenVertexShader() {
        return std::string{DefaultScreenVertexShader};

    }

}
