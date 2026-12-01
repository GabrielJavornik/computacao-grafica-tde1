#pragma once
#include "Engine/CPrimitives.h"
#include <glm/glm.hpp>
#include <fstream>
#include <sstream>
#include <locale>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <iterator>

// Casa.txt contem 5 numeros por vertice: x, y, z, u, v.
// Cada grupo de 3 vertices representa um triangulo (15 numeros).
inline std::vector<PrimVertex> CarregarCasa(const std::string& caminho)
{
    std::ifstream arquivo(caminho);
    if (!arquivo) throw std::runtime_error("Nao foi possivel abrir: " + caminho);
    std::string texto((std::istreambuf_iterator<char>(arquivo)), std::istreambuf_iterator<char>());
    std::replace(texto.begin(), texto.end(), ',', ' ');
    std::istringstream entrada(texto);
    entrada.imbue(std::locale::classic()); // Arquivo original usa ponto decimal.
    std::vector<float> valores;
    float valor;
    while (entrada >> valor)
    {
        if (!std::isfinite(valor)) throw std::runtime_error("Valor nao finito em Casa.txt");
        valores.push_back(valor);
    }
    if (!entrada.eof() || valores.empty() || valores.size() % 15 != 0)
        throw std::runtime_error("Casa.txt invalido: esperado x,y,z,u,v para cada vertice, em triangulos completos.");
    std::vector<PrimVertex> vertices;
    for (size_t i=0; i<valores.size(); i+=15)
    {
        glm::vec3 a(valores[i],valores[i+1],valores[i+2]);
        glm::vec3 b(valores[i+5],valores[i+6],valores[i+7]);
        glm::vec3 c(valores[i+10],valores[i+11],valores[i+12]);
        glm::vec3 normal = glm::cross(b-a,c-a);
        if (glm::length(normal) < 0.000001f) throw std::runtime_error("Triangulo degenerado em Casa.txt");
        normal = glm::normalize(normal);
        for (int v=0; v<3; v++)
        {
            size_t j=i+v*5;
            vertices.push_back({{valores[j],valores[j+1],valores[j+2]},
                               {valores[j+3],valores[j+4]}, {normal.x,normal.y,normal.z}});
        }
    }
    return vertices;
}
