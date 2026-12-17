module;

#include <string>
#include <cassert>
export module helios.engine.rendering.shader.assets:DefaultVertexShader;


namespace {
    constexpr std::string_view DefaultVertexShader = R"(
        #version 410 core

        layout(location = 0) in vec3 aPos;
        layout(location = 1) in vec3 aNormal;
        layout(location = 2) in vec2 aTexCoords;

        #ifdef HELIOS_USE_INSTANCING
            layout(location=4) in mat4 modelMatrix;
        #else
            uniform mat4 modelMatrix;
        #endif

        uniform mat4 viewMatrix;
        uniform mat4 projectionMatrix;

        out vec2 TexCoords;

        void main() {
            TexCoords = aTexCoords;
            gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(aPos, 1.0);

        }
    )";

    constexpr auto versionPos = DefaultVertexShader.find("#version");
    constexpr auto insertPos = DefaultVertexShader.find('\n', versionPos);

    static_assert(insertPos != std::string_view::npos, "Couldn't find newline after Version property");

};

export namespace helios::engine::rendering::shader::assets {


    constexpr std::string defaultVertexShader(const bool instanced) {
        auto source = std::string{DefaultVertexShader};

        if (instanced) {
            source.insert(insertPos + 1, "#define HELIOS_USE_INSTANCING 1\n");
        }

        return source;
    }

}
