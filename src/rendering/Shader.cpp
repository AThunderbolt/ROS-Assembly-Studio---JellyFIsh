#include "Shader.h"

#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>

Shader::Shader(const std::string& vertexSrc, const std::string& fragmentSrc) {
    GLuint vs{CompileShader(GL_VERTEX_SHADER, vertexSrc)};
    GLuint fs{CompileShader(GL_FRAGMENT_SHADER, fragmentSrc)};
    
    if (!vs || !fs) {
        glDeleteShader(vs);
        glDeleteShader(fs);
        return;  // m_programID stays 0
    }

    m_programID = glCreateProgram();
    glAttachShader(m_programID, vs);
    glAttachShader(m_programID, fs);
    glLinkProgram(m_programID);

    GLint ok{};
    glGetProgramiv(m_programID, GL_LINK_STATUS, &ok);
    if (!ok) {
        GLint length{};
        glGetProgramiv(m_programID, GL_INFO_LOG_LENGTH, &length);
        
        std::string log(length, '\0');
        glGetProgramInfoLog(m_programID, length, nullptr, &log[0]);
        
        std::cerr << "Program link error:\n" << log << std::endl;
        glDeleteProgram(m_programID);
        m_programID = 0;
    }

    // Shader objects are no longer needed once linked (or failed).
    glDeleteShader(vs);
    glDeleteShader(fs);
}

Shader::~Shader() {
    glDeleteProgram(m_programID);
}

void Shader::Bind() const {
    glUseProgram(m_programID);
}

void Shader::UnBind() const {
    glUseProgram(0);
}

void Shader::SetMat4(const std::string& name, const glm::mat4& matrix) {
    // Prototype: looks up the location every call. Cache it later if needed.
    GLint loc{glGetUniformLocation(m_programID, name.c_str())};
    glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(matrix));
}

GLuint Shader::CompileShader(GLenum type, const std::string& source) {
    GLuint shader{glCreateShader(type)};
    const char* src{source.c_str()};
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok{};
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint length{};
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        
        std::string log(length, '\0');
        glGetShaderInfoLog(shader, length, nullptr, &log[0]);
        
        std::cerr << "Shader compile error:\n" << log << std::endl;
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

void Shader::SetVec3(const std::string& name, const glm::vec3& value){
    GLint location = glGetUniformLocation( m_programID,name.c_str());
    if (location != -1){
        glUniform3fv(location,1,glm::value_ptr(value));
    }
}