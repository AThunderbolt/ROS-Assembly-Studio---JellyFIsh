#pragma  once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
class Renderer;
class Shader{
    public:
        Shader(const std::string& vertexSrc, const std::string& fragmentSrc);
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        void Bind() const;
        void UnBind() const;

        void SetMat4(const std::string& name, const glm::mat4& matrix);
        bool IsValid() const{return m_programID != 0;}

        void SetVec3(const std::string& name, const glm::vec3& value);

    private:
        GLuint CompileShader(GLenum type, const std::string& source);
        
        GLuint m_programID{};
};