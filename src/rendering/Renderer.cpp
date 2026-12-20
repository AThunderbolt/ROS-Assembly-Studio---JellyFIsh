#include "Renderer.h"
#include "Shader.h"

//parts stuff
#include "Model.h"
#include "BoxPart.h"
///
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <vector>
#include <iostream>
namespace {

const int   GRID_HALF_EXTENT = 20;
const float GRID_SPACING     = 1.0f;
const int   MAJOR_LINE_EVERY = 5;
const float AXIS_LENGTH      = 5.0f;

const char* VERTEX_SHADER_SRC = R"(#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

uniform mat4 uViewProj;
out vec3 vColor;

void main() {
    vColor = aColor;
    gl_Position = uViewProj * vec4(aPos, 1.0);
}
)";
// part fragmnets 
const char* PART_VERTEX_SHADER = R"(#version 330 core

layout(location = 0) in vec3 aPos;

uniform mat4 uViewProj;

void main()
{
    gl_Position = uViewProj * vec4(aPos, 1.0);
}
)";

const char* PART_FRAGMENT_SHADER = R"(#version 330 core

uniform vec3 uColor;

out vec4 FragColor;

void main()
{
    FragColor = vec4(uColor, 1.0);
}
)";

const char* FRAGMENT_SHADER_SRC = R"(#version 330 core
in vec3 vColor;
out vec4 FragColor;

void main() {
    FragColor = vec4(vColor, 1.0);
}
)";
///parts matrix implentation
const float CUBE_VERTICES[] = {
    -0.5f, -0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,
     0.5f,  0.5f, -0.5f,
    -0.5f,  0.5f, -0.5f,

    -0.5f, -0.5f,  0.5f,
     0.5f, -0.5f,  0.5f,
     0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f,  0.5f
};

const unsigned int CUBE_INDICES[] = {
    0, 2, 1, 0, 3, 2,
    4, 5, 6, 4, 6, 7,
    0, 1, 5, 0, 5, 4,
    3, 6, 2, 3, 7, 6,
    1, 2, 6, 1, 6, 5,
    0, 4, 7, 0, 7, 3
};
/////////
struct Vertex {
    glm::vec3 pos;
    glm::vec3 color;
};

void UploadLines(const std::vector<Vertex>& verts, GLuint& vao, GLuint& vbo) {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(Vertex), verts.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
    
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

    glBindVertexArray(0);
}

std::vector<Vertex> BuildGridVertices() {
    const glm::vec3 minorColor(0.25f, 0.25f, 0.30f);
    const glm::vec3 majorColor(0.45f, 0.45f, 0.52f);
    const float extent = GRID_HALF_EXTENT * GRID_SPACING;
    
    std::vector<Vertex> verts;
    verts.reserve((GRID_HALF_EXTENT * 2 + 1) * 4);

    for (int i = -GRID_HALF_EXTENT; i <= GRID_HALF_EXTENT; ++i) {
        if (i == 0) continue; // Skip center to avoid z-fighting with main axes

        float p = i * GRID_SPACING;
        glm::vec3 color = (i % MAJOR_LINE_EVERY == 0) ? majorColor : minorColor;

        // Z-parallel lines
        verts.push_back({{p, 0.0f, -extent}, color});
        verts.push_back({{p, 0.0f,  extent}, color});

        // X-parallel lines
        verts.push_back({{-extent, 0.0f, p}, color});
        verts.push_back({{ extent, 0.0f, p}, color});
    }
    return verts;
}

std::vector<Vertex> BuildAxesVertices() {
    const glm::vec3 red(1.0f, 0.2f, 0.2f);
    const glm::vec3 green(0.2f, 1.0f, 0.2f);
    const glm::vec3 blue(0.3f, 0.5f, 1.0f);
    const glm::vec3 origin(0.0f);

    return {
        {origin, red},   {{AXIS_LENGTH, 0.0f, 0.0f}, red},    // X
        {origin, green}, {{0.0f, AXIS_LENGTH, 0.0f}, green},  // Y
        {origin, blue},  {{0.0f, 0.0f, AXIS_LENGTH}, blue},   // Z
    };
}

} // end anonymous namespace

bool Renderer::Init() {
    m_shader = std::make_unique<Shader>(VERTEX_SHADER_SRC, FRAGMENT_SHADER_SRC);
//////////////Part implentionation to upload to GPU
m_partShader = std::make_unique<Shader>(PART_VERTEX_SHADER, PART_FRAGMENT_SHADER);
if(!m_shader->IsValid()||!m_partShader->IsValid()){return false;}
glGenVertexArrays(1, &m_cubeVAO);
glGenBuffers(1, &m_cubeVBO);
glGenBuffers(1,&m_cubeEBO);

glBindVertexArray(m_cubeVAO);

glBindBuffer(GL_ARRAY_BUFFER,m_cubeVBO);
glBufferData(GL_ARRAY_BUFFER, sizeof(CUBE_VERTICES), CUBE_VERTICES, GL_STATIC_DRAW);
glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m_cubeEBO); //if error check here

glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(CUBE_INDICES),CUBE_INDICES,GL_STATIC_DRAW);
glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3 * sizeof(float),(void*)0);

glEnableVertexAttribArray(0);

glBindVertexArray(0);

//glBindVertexArray(0);
////////////////////////////////
    auto gridVerts = BuildGridVertices();
    m_gridVertexCount = static_cast<GLsizei>(gridVerts.size());
    UploadLines(gridVerts, m_gridVAO, m_gridVBO);
        /// TEST !!! --Not working
        std::cout << "Grid Vertices: " << m_gridVertexCount<< std::endl; //
        //
    auto axesVerts = BuildAxesVertices();
    m_axesVertexCount = static_cast<GLsizei>(axesVerts.size());
    UploadLines(axesVerts, m_axesVAO, m_axesVBO);
    // TEST !!! --not working
    std::cout<< "Axis Vertices: " << m_axesVertexCount << std::endl;
    glEnable(GL_DEPTH_TEST);
    return true;
}

void Renderer::Shutdown() {
    glDeleteVertexArrays(1, &m_gridVAO);
    glDeleteBuffers(1, &m_gridVBO);
    
    glDeleteVertexArrays(1, &m_axesVAO);
    glDeleteBuffers(1, &m_axesVBO);
    ///////////////////////////////////part stuff
    glDeleteVertexArrays(1, &m_cubeVAO);
    glDeleteVertexArrays(1, &m_cubeVBO);
    glDeleteBuffers(1,&m_cubeEBO);
    m_partShader.reset();
    m_cubeVAO = 0;
    m_cubeVBO = 0;
    m_cubeEBO = 0;
    ///////////////////////////////////////
    
    m_shader.reset();
    
    m_gridVAO = m_gridVBO = m_axesVAO = m_axesVBO = 0;
}

void Renderer::DrawGrid(const glm::mat4& viewProj) {
    m_shader->Bind();
    m_shader->SetMat4("uViewProj", viewProj);
    // TEST -Works
    //std::cout << m_gridVertexCount << std::endl; //insure if render is actuatlly rending frames
    //
    glBindVertexArray(m_gridVAO);
    glDrawArrays(GL_LINES, 0, m_gridVertexCount);
    glBindVertexArray(0);
    // TEST -Works
   // std::cout << "DrawGrid\n";
}

void Renderer::DrawAxes(const glm::mat4& viewProj) {
    m_shader->Bind();
    m_shader->SetMat4("uViewProj", viewProj);
    
    glBindVertexArray(m_axesVAO);
    glDrawArrays(GL_LINES, 0, m_axesVertexCount);
    glBindVertexArray(0);
}




//
void Renderer::DrawModel(const Model& model, const glm::mat4& viewProj){
//////////////////////////////////////////////////////////////////////////////////////TESTING
static bool printed = false;

    if (!printed){
        std::cout << "DrawModel called!\n";
        std::cout << "Parts: " << model.GetPartCount() << '\n';
        printed = true; 
    }
/////////////////////////////////////////////
    
    m_partShader->Bind();
    glBindVertexArray(m_cubeVAO);
    
    for(const auto& part : model.GetParts()){
        const BoxPart* box = dynamic_cast< const BoxPart*>(part.get());
        if(!box)continue;
////////////////////////////////////////////////////////////////////////////////////////////another test to see if box is called
static bool boxPrinted = false;
if (!boxPrinted){
    std::cout << "BoxPart recognized!\n";
    std::cout << "Dimensions: " << box->GetLength() << ", " << box->GetWidth() << ", " << box->GetHeight() << '\n';
    boxPrinted = true;
}
/////////////////////////////////////////////////////////////////////
            glm::mat4 transform{1.0f};
            
            transform = glm::translate(transform,box->GetPosition());
            glm::vec3 rotation = box->GetRotation();

            transform = glm::rotate(transform, rotation.x, glm::vec3(1,0,0));
            transform = glm::rotate(transform, rotation.y, glm::vec3(0,1,0));
            transform = glm::rotate(transform, rotation.z, glm::vec3(0,0,1));

            transform = glm::scale(transform,glm::vec3(box->GetLength(),box->GetHeight(),box->GetWidth()));

            glm::mat4 mvp = viewProj*transform;

            m_partShader->SetMat4("uViewProj", mvp);

            const glm::vec3 color = box->GetColor();

            //GLint colorLocation = glGetUniformLocation( /* See note below */,"uColor");
            m_partShader->SetVec3("uColor", color);
            glDrawElements(GL_TRIANGLES, 36,GL_UNSIGNED_INT,nullptr);
/////////////////////////////////////////////////////////////////////////////////////////////////////Another Test
static bool errorPrinted = false;

if (!errorPrinted){
    GLenum error = glGetError();
    std::cout << "OpenGL error: " << error << '\n';
        errorPrinted = true;
}
////////////////////////////////////////////////
    }
                glBindVertexArray(0);
}