#ifndef GRAPH_H
#define GRAPH_H

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <vector>

struct Graph {
    int n;
    std::vector<int> a;
};

struct Options {
    int n = 6;
    int p = 40;
    int start = 1;
    int directed = -1;
    int weighted = 1;
    const char *input = nullptr;
};

static void fail(const char *message)
{
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}

static void print_matrix(const Graph *g)
{
    puts("Матрица смежности:");
    printf("    ");
    for (int i = 0; i < g->n; ++i)
        printf(" %3d", i + 1);
    puts("");
    for (int u = 0; u < g->n; ++u) {
        printf("%3d ", u + 1);
        for (int v = 0; v < g->n; ++v)
            printf(" %3d", g->a[u * g->n + v]);
        puts("");
    }
}

static void print_vector(const char *label, const std::vector<int> &dist)
{
    printf("%s", label);
    for (int value : dist)
        printf(" %d", value);
    puts("");
}

static int number(const char *s, int low, int high)
{
    char *end;
    errno = 0;
    long x = strtol(s, &end, 10);
    if (errno || end == s || *end || x < low || x > high) {
        fprintf(stderr, "Недопустимое число: %s (ожидается %d..%d)\n", s, low, high);
        exit(EXIT_FAILURE);
    }
    return (int)x;
}

static Options options(int argc, char **argv)
{
    Options o;
    for (int i = 1; i < argc; ++i) {
        const char *s = argv[i];
        if (!strcmp(s, "--help")) {
            puts("--n 1..2000 --p 0..100 --start 1..n");
            puts("--directed 0|1 --weighted 0|1 --input matrix.txt");
            puts("При генерации без --directed выводятся оба варианта графа.");
            exit(EXIT_SUCCESS);
        }
        if (!strcmp(s, "--benchmark"))
            fail("В ЛР10 замеры не требуются.");
        if (i + 1 == argc) {
            fprintf(stderr, "Нет значения: %s\n", s);
            exit(EXIT_FAILURE);
        }
        const char *v = argv[++i];
        if (!strcmp(s, "--n"))
            o.n = number(v, 1, 2000);
        else if (!strcmp(s, "--p"))
            o.p = number(v, 0, 100);
        else if (!strcmp(s, "--start"))
            o.start = number(v, 1, 2000);
        else if (!strcmp(s, "--directed"))
            o.directed = number(v, 0, 1);
        else if (!strcmp(s, "--weighted"))
            o.weighted = number(v, 0, 1);
        else if (!strcmp(s, "--input"))
            o.input = v;
        else {
            fprintf(stderr, "Неизвестный параметр: %s\n", s);
            exit(EXIT_FAILURE);
        }
    }
    return o;
}

static int read_number(FILE *f, int low, int high, const char *message)
{
    char token[32];
    if (fscanf(f, "%31s", token) != 1 || strlen(token) == sizeof token - 1)
        fail(message);
    return number(token, low, high);
}

static Graph load_graph(const Options *o)
{
    FILE *f = nullptr;
    int n = o->n;
    if (o->input) {
        f = fopen(o->input, "r");
        if (!f) {
            perror(o->input);
            exit(EXIT_FAILURE);
        }
        n = read_number(f, 1, 2000, "Неверный размер матрицы");
    }
    if (o->start > n)
        fail("Начальная вершина вне графа");
    Graph g = {n, std::vector<int>(n * n)};

    if (f) {
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                int max_weight = u == v ? 0 : (o->weighted ? 100000 : 1);
                int w = read_number(f, 0, max_weight, "Неверный элемент матрицы");
                if (!o->directed && v < u && w != g.a[v * n + u])
                    fail("Матрица несимметрична");
                g.a[u * n + v] = w;
            }
        }
        char extra;
        if (fscanf(f, " %c", &extra) == 1)
            fail("Лишние данные в файле");
        if (ferror(f))
            fail("Ошибка чтения матрицы");
        fclose(f);
    } else {
        for (int u = 0; u < n; ++u) {
            for (int v = o->directed ? 0 : u + 1; v < n; ++v) {
                if (u == v || rand() % 100 >= o->p)
                    continue;
                int w = o->weighted ? 1 + rand() % 9 : 1;
                g.a[u * n + v] = w;
                if (!o->directed)
                    g.a[v * n + u] = w;
            }
        }
    }
    return g;
}

#endif
