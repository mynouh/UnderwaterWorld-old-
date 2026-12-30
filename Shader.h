
#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

class Shader
{
public:
    GLuint ID = 0;

    Shader(const char* vertexPath, const char* fragmentPath);

    void use();

    void setMat4(
        const std::string& name,
        const glm::mat4& mat
    ) const;

    void setVec3(
        const std::string& name,
        const glm::vec3& vec
    ) const;

    void setFloat(
        const std::string& name,
        float val
    ) const;

    void setInt(
        const std::string& name,
        int val
    ) const;

private:
    bool checkCompileErrors(
        GLuint shader,
        const std::string& type
    );
};
