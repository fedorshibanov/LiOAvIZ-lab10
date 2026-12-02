#ifndef GRAPH_H
#define GRAPH_H

#include <array>
#include <cstdio>
#include <cstdlib>

constexpr int VERTICES = 6;
constexpr int EDGE_CHANCE = 40;

using Matrix = std::array<std::array<int, VERTICES>, VERTICES>;

inline Matrix generate_graph(bool weighted, bool directed)
{
    Matrix matrix{};

    for (int u = 0; u < VERTICES; ++u) {
        for (int v = directed ? 0 : u; v < VERTICES; ++v) {
            bool cycle_edge = v == (u + 1) % VERTICES ||
                              (!directed && u == 0 && v == VERTICES - 1);
            if (!cycle_edge && std::rand() % 100 >= EDGE_CHANCE)
                continue;

            int weight = weighted ? 1 + std::rand() % 9 : 1;
            matrix[u][v] = weight;
            if (!directed)
                matrix[v][u] = weight;
        }
    }

    return matrix;
}

inline void print_matrix(const Matrix &matrix)
{
    std::puts("Матрица смежности:");
    for (const auto &row : matrix) {
        for (int weight : row)
            std::printf("%3d", weight);
        std::puts("");
    }
}

#endif
