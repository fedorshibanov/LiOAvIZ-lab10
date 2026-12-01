#include "graph.h"
#include <queue>

static void first_visit(const Graph *g, int start, int *d)
{
    std::queue<int> queue;
    for (int i = 0; i < g->n; ++i)
        d[i] = -1;
    d[start] = 0;
    queue.push(start);

    printf("Порядок обхода в ширину:");
    while (!queue.empty()) {
        int u = queue.front();
        queue.pop();
        printf(" %d", u + 1);
        for (int v = 0; v < g->n; ++v) {
            int w = g->a[u * g->n + v];
            if (w > 0 && d[v] < 0) {
                d[v] = d[u] + w;
                queue.push(v);
            }
        }
    }
    puts("");
}

static void dijkstra(const Graph *g, int start, int *d, bool *used)
{
    for (int v = 0; v < g->n; ++v) {
        d[v] = -1;
        used[v] = false;
    }
    d[start] = 0;
    for (;;) {
        int u = -1;
        for (int v = 0; v < g->n; ++v)
            if (!used[v] && d[v] >= 0 && (u < 0 || d[v] < d[u]))
                u = v;
        if (u < 0)
            break;
        used[u] = true;
        for (int v = 0; v < g->n; ++v) {
            int w = g->a[u * g->n + v];
            if (w > 0 && (d[v] < 0 || d[u] + w < d[v]))
                d[v] = d[u] + w;
        }
    }
}

static void metrics(const Graph *g, int start, int *d)
{
    bool *used = static_cast<bool *>(allocate(g->n, sizeof *used));
    int *ecc = static_cast<int *>(allocate(g->n, sizeof *ecc));
    int radius = INT_MAX, diameter = 0;

    dijkstra(g, start, d, used);
    print_vector("Кратчайшие расстояния (Дейкстра):", d, g->n);
    puts("Матрица кратчайших расстояний (-1 = INF):");
    for (int u = 0; u < g->n; ++u) {
        dijkstra(g, u, d, used);
        printf("%d:", u + 1);
        print_vector("", d, g->n);

        int e = 0;
        for (int v = 0; v < g->n; ++v) {
            if (d[v] < 0) {
                e = INT_MAX;
                break;
            }
            if (d[v] > e)
                e = d[v];
        }
        ecc[u] = e;
        if (e < radius)
            radius = e;
        if (e > diameter)
            diameter = e;
    }

    printf("Эксцентриситеты:");
    for (int u = 0; u < g->n; ++u) {
        if (ecc[u] == INT_MAX)
            printf(" INF");
        else
            printf(" %d", ecc[u]);
    }
    puts("");
    if (radius == INT_MAX)
        puts("Радиус: INF");
    else
        printf("Радиус: %d\n", radius);
    if (diameter == INT_MAX)
        puts("Диаметр: INF");
    else
        printf("Диаметр: %d\n", diameter);
    printf("Центральные вершины:");
    for (int u = 0; u < g->n; ++u)
        if (ecc[u] == radius)
            printf(" %d", u + 1);
    printf("\nПериферийные вершины:");
    for (int u = 0; u < g->n; ++u)
        if (ecc[u] == diameter)
            printf(" %d", u + 1);
    puts("");
    if (diameter == INT_MAX)
        puts("Используется расширенная метрика с INF для недостижимых пар.");

    free(ecc);
    free(used);
}

static void run(Options o)
{
    Graph g = load_graph(&o);
    printf("ЛР10. n=%d, p=%d%%, start=%d\n", g.n, o.p, o.start);
    printf("Граф: %s, %s\n",
           o.directed ? "ориентированный" : "неориентированный",
           o.weighted ? "взвешенный" : "невзвешенный");
    print_matrix(&g);
    int *d = static_cast<int *>(allocate(g.n, sizeof *d));
    first_visit(&g, o.start - 1, d);
    print_vector("Первое посещение (методичка):", d, g.n);
    metrics(&g, o.start - 1, d);
    free(d);
    free(g.a);
}

int main(int argc, char **argv)
{
    srand((unsigned)time(NULL));
    Options o = options(argc, argv);
    bool both = o.directed < 0 && !o.input;
    if (o.directed < 0)
        o.directed = 0;
    run(o);
    if (both) {
        puts("");
        o.directed = 1;
        run(o);
    }
    return 0;
}
