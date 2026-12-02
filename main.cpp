#include "graph.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <queue>

using Distances = std::array<int, VERTICES>;

static void first_visit(const Matrix &matrix, int start)
{
    Distances distance;
    distance.fill(-1);

    std::queue<int> queue;
    distance[start] = 0;
    queue.push(start);

    std::printf("Порядок обхода в ширину:");
    while (!queue.empty()) {
        int u = queue.front();
        queue.pop();
        std::printf(" %d", u + 1);

        for (int v = 0; v < VERTICES; ++v) {
            if (matrix[u][v] > 0 && distance[v] == -1) {
                distance[v] = distance[u] + matrix[u][v];
                queue.push(v);
            }
        }
    }

    std::printf("\nРасстояния при первом посещении:");
    for (int value : distance)
        std::printf(" %d", value);
    std::puts("");
}

static Distances dijkstra(const Matrix &matrix, int start)
{
    Distances distance;
    distance.fill(-1);
    std::array<bool, VERTICES> used{};
    distance[start] = 0;

    for (int step = 0; step < VERTICES; ++step) {
        int u = -1;
        for (int v = 0; v < VERTICES; ++v) {
            if (!used[v] && distance[v] >= 0 && (u == -1 || distance[v] < distance[u]))
                u = v;
        }
        if (u == -1)
            break;

        used[u] = true;
        for (int v = 0; v < VERTICES; ++v) {
            int weight = matrix[u][v];
            int candidate = distance[u] + weight;
            if (weight > 0 && (distance[v] == -1 || candidate < distance[v]))
                distance[v] = candidate;
        }
    }

    return distance;
}

static void print_vertices(const char *label, const Distances &eccentricity, int target)
{
    std::printf("%s", label);
    for (int v = 0; v < VERTICES; ++v) {
        if (eccentricity[v] == target)
            std::printf(" %d", v + 1);
    }
    std::puts("");
}

static void print_metrics(const Matrix &matrix)
{
    Matrix distances;
    for (int u = 0; u < VERTICES; ++u)
        distances[u] = dijkstra(matrix, u);

    std::puts("\nМатрица кратчайших расстояний:");
    std::printf("    ");
    for (int v = 0; v < VERTICES; ++v)
        std::printf("%4d", v + 1);
    std::puts(" | Эксцентриситет");

    Distances eccentricity;
    for (int u = 0; u < VERTICES; ++u) {
        const Distances &row = distances[u];
        eccentricity[u] = *std::max_element(row.begin(), row.end());

        std::printf("%3d ", u + 1);
        for (int distance : row)
            std::printf("%4d", distance);
        std::printf(" | %d\n", eccentricity[u]);
    }

    int radius = *std::min_element(eccentricity.begin(), eccentricity.end());
    int diameter = *std::max_element(eccentricity.begin(), eccentricity.end());

    std::printf("\nРадиус: %d\nДиаметр: %d\n", radius, diameter);
    print_vertices("Центральные вершины:", eccentricity, radius);
    print_vertices("Периферийные вершины:", eccentricity, diameter);
}

static void run(bool weighted, bool directed)
{
    Matrix matrix = generate_graph(weighted, directed);
    std::printf("Граф: %s, %s\n",
                directed ? "ориентированный" : "неориентированный",
                weighted ? "взвешенный" : "невзвешенный");
    print_matrix(matrix);
    first_visit(matrix, 0);
    print_metrics(matrix);
}

int main(int argc, char **argv)
{
    bool weighted = true;
    int directed = -1;

    for (int i = 1; i < argc; i += 2) {
        if (i + 1 == argc || (std::strcmp(argv[i + 1], "0") != 0 &&
                              std::strcmp(argv[i + 1], "1") != 0)) {
            std::fputs("Допустимые параметры: --weighted 0|1 --directed 0|1\n", stderr);
            return EXIT_FAILURE;
        }

        bool enabled = argv[i + 1][0] == '1';
        if (std::strcmp(argv[i], "--weighted") == 0)
            weighted = enabled;
        else if (std::strcmp(argv[i], "--directed") == 0)
            directed = enabled;
        else {
            std::fprintf(stderr, "Неизвестный параметр: %s\n", argv[i]);
            return EXIT_FAILURE;
        }
    }

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    if (directed != 1)
        run(weighted, false);
    if (directed != 0) {
        if (directed == -1)
            std::puts("");
        run(weighted, true);
    }
}
