#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CPrimitives.h"
#include <cstddef>

// Mesmo formato de vertice e atributos usados por CPrimitives.
class Malha
{
public:
    std::vector<PrimVertex> vertices;
    Malha() = default;
    Malha(const Malha&) = delete;
    Malha& operator=(const Malha&) = delete;
    ~Malha() { glDeleteBuffers(1, &VBO); glDeleteVertexArrays(1, &VAO); }

    void Triangulo(glm::vec3 a, glm::vec3 b, glm::vec3 c,
                   glm::vec2 ta, glm::vec2 tb, glm::vec2 tc)
    {
        glm::vec3 normal = glm::normalize(glm::cross(b-a, c-a));
        for (const auto& item : {std::pair{a,ta}, std::pair{b,tb}, std::pair{c,tc}})
            vertices.push_back({{item.first.x,item.first.y,item.first.z},
                               {item.second.x,item.second.y}, {normal.x,normal.y,normal.z}});
    }

    void Quad(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d,
              glm::vec2 minimo, glm::vec2 maximo)
    {
        Triangulo(a,b,c,minimo,{maximo.x,minimo.y},maximo);
        Triangulo(a,c,d,minimo,maximo,{minimo.x,maximo.y});
    }

    void CriarBuffers()
    {
        if (!VAO) glGenVertexArrays(1, &VAO);
        if (!VBO) glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(PrimVertex), vertices.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(PrimVertex),(void*)offsetof(PrimVertex,position));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(PrimVertex),(void*)offsetof(PrimVertex,normal));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(PrimVertex),(void*)offsetof(PrimVertex,texCoord));
        glEnableVertexAttribArray(2);
        glBindVertexArray(0);
    }

    void Desenhar()
    {
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)vertices.size());
        glBindVertexArray(0);
    }

private:
    GLuint VAO = 0, VBO = 0;
};
