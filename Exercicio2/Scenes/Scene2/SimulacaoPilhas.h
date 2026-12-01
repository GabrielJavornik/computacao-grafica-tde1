#pragma once
#include <array>
#include <random>
#include <glm/glm.hpp>

// Regras da simulacao, independentes da renderizacao OpenGL.
class SimulacaoPilhas
{
public:
    static constexpr int NUM_PILHAS = 5;
    static constexpr int CAPACIDADE = 10;
    std::array<int, NUM_PILHAS> quantidades{};
    std::array<std::array<glm::vec3, CAPACIDADE>, NUM_PILHAS> cores{};
    int total = 0;
    int ciclo = 1;
    double acumulador = 0.0;

    explicit SimulacaoPilhas(unsigned int seed = std::random_device{}()) : gerador(seed) {}

    void Reset()
    {
        quantidades.fill(0);
        total = 0;
        ciclo = 1;
        acumulador = 0.0;
    }

    void Atualizar(double deltaTime)
    {
        if (deltaTime <= 0.0) return;
        acumulador += deltaTime;
        // Preserva o tempo restante e funciona mesmo com um quadro demorado.
        while (acumulador >= 1.0)
        {
            acumulador -= 1.0;
            if (total == NUM_PILHAS * CAPACIDADE)
            {
                // Mantem o estado completo visivel por um intervalo de um segundo.
                quantidades.fill(0);
                total = 0;
                ciclo++;
            }
            int disponiveis[NUM_PILHAS];
            int quantidadeDisponivel = 0;
            for (int p = 0; p < NUM_PILHAS; p++)
                if (quantidades[p] < CAPACIDADE) disponiveis[quantidadeDisponivel++] = p;
            std::uniform_int_distribution<int> escolher(0, quantidadeDisponivel - 1);
            int pilha = disponiveis[escolher(gerador)];
            std::uniform_real_distribution<float> cor(0.0f, 1.0f);
            cores[pilha][quantidades[pilha]] = glm::vec3(cor(gerador), cor(gerador), cor(gerador));
            quantidades[pilha]++;
            total++;
        }
    }

private:
    std::mt19937 gerador;
};
