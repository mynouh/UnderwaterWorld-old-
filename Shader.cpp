
#include "Shader.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

Shader::Shader(
    const char* vertexPath,
    const char* fragmentPath
)
{
    std::string vertexCode;
    std::string fragmentCode;

    std::ifstream vShaderFile(vertexPath);
    std::ifstream fShaderFile(fragmentPath);

    if (!vShaderFile.is_open())
    {
        std::cerr
            << "ERROR: Cannot open vertex shader: "
            << vertexPath << std::endl;

        return;
    }

    if (!fShaderFile.is_open())
    {
        std::cerr
            << "ERROR: Cannot open fragment shader: "
            << fragmentPath << std::endl;

        return;
    }

    std::stringstream vStream;
    std::stringstream fStream;

    vStream << vShaderFile.rdbuf();
    fStream << fShaderFile.rdbuf();

    vertexCode = vStream.str();
    fragmentCode = fStream.str();

    const char* vCode = vertexCode.c_str();
    const char* fCode = fragmentCode.c_str();

    // Compile vertex shader
    GLuint vertex = glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(vertex, 1, &vCode, nullptr);
    glCompileShader(vertex);

    if (!checkCompileErrors(vertex, "VERTEX"))
    {
        glDeleteShader(vertex);
        return;
    }

    // Compile fragment shader
    GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(fragment, 1, &fCode, nullptr);
    glCompileShader(fragment);

    if (!checkCompileErrors(fragment, "FRAGMENT"))
    {
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return;
    }

    // Create shader program
    GLuint program = glCreateProgram();

    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    glLinkProgram(program);

    bool linked = checkCompileErrors(
        program,
        "PROGRAM"
    );

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    if (!linked)
    {
        glDeleteProgram(program);
        return;
    }

    ID = program;

    std::cout
        << "Shader loaded successfully!"
        << std::endl;
}

void Shader::use()
{
    if (ID != 0)
        glUseProgram(ID);
}

void Shader::setMat4(
    const std::string& name,
    const glm::mat4& mat
) const
{
    if (ID == 0)
        return;

    GLint location = glGetUniformLocation(
        ID,
        name.c_str()
    );

    if (location != -1)
    {
        glUniformMatrix4fv(
            location,
            1,
            GL_FALSE,
            &mat[0][0]
        );
    }
}

void Shader::setVec3(
    const std::string& name,
    const glm::vec3& vec
) const
{
    if (ID == 0)
        return;

    GLint location = glGetUniformLocation(
        ID,
        name.c_str()
    );

    if (location != -1)
    {
        glUniform3fv(
            location,
            1,
            &vec[0]
        );
    }
}

void Shader::setFloat(
    const std::string& name,
    float val
) const
{
    if (ID == 0)
        return;

    GLint location = glGetUniformLocation(
        ID,
        name.c_str()
    );

    if (location != -1)
        glUniform1f(location, val);
}

void Shader::setInt(
    const std::string& name,
    int val
) const
{
    if (ID == 0)
        return;

    GLint location = glGetUniformLocation(
        ID,
        name.c_str()
    );

    if (location != -1)
        glUniform1i(location, val);
}

bool Shader::checkCompileErrors(
    GLuint shader,
    const std::string& type
)
{
    GLint success = GL_FALSE;

    GLchar infoLog[2048] = {};

    if (type == "PROGRAM")
    {
        glGetProgramiv(
            shader,
            GL_LINK_STATUS,
            &success
        );

        if (!success)
        {
            glGetProgramInfoLog(
                shader,
                sizeof(infoLog),
                nullptr,
                infoLog
            );

            std::cerr
                << "PROGRAM LINKING ERROR:\n"
                << infoLog
                << std::endl;

            return false;
        }
    }
    else
    {
        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (!success)
        {
            glGetShaderInfoLog(
                shader,
                sizeof(infoLog),
                nullptr,
                infoLog
            );

            std::cerr
                << type
                << " SHADER COMPILATION ERROR:\n"
                << infoLog
                << std::endl;

            return false;
        }
    }

    return true;
}
