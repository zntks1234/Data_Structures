#include <stdio.h>
#include <stdlib.h>

enum { A, B, C, D, E, F, VERTEX_COUNT };
static const char labels[] = "abcdef";

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

static int compare_edges(const void *first, const void *second)
{
    const Edge *left = first;
    const Edge *right = second;

    if (left->weight != right->weight) {
        return left->weight - right->weight;
    }
    if (left->from != right->from) {
        return left->from - right->from;
    }
    return left->to - right->to;
}

static int find_root(int sets[], int vertex)
{
    if (sets[vertex] != vertex) {
        sets[vertex] = find_root(sets, sets[vertex]);
    }
    return sets[vertex];
}

/* 완성된 트리를 a에서 순회해 각 정점의 경로와 비용을 기록한다. */
static void record_tree_paths(int tree[][VERTEX_COUNT], int vertex,
                              int previous, int parents[], int costs[])
{
    parents[vertex] = previous;
    for (int next = 0; next < VERTEX_COUNT; ++next) {
        int weight = tree[vertex][next];
        if (next != previous && weight > 0) {
            costs[next] = costs[vertex] + weight;
            record_tree_paths(tree, next, vertex, parents, costs);
        }
    }
}

static void print_path(const int parents[], int vertex)
{
    if (parents[vertex] >= 0) {
        print_path(parents, parents[vertex]);
        printf(" -> ");
    }
    putchar(labels[vertex]);
}

int main(void)
{
    Edge edges[] = {
        {A, B, 2}, {A, D, 4}, {B, C, 4},
        {B, D, 4}, {B, E, 3}, {B, F, 1},
        {C, F, 5}, {D, E, 2}, {E, F, 5}
    };
    const size_t edge_count = sizeof edges / sizeof edges[0];
    int sets[VERTEX_COUNT];
    int tree[VERTEX_COUNT][VERTEX_COUNT] = {0};
    int selected = 0;
    int total = 0;

    for (int vertex = 0; vertex < VERTEX_COUNT; ++vertex) {
        sets[vertex] = vertex;
    }

    /* 크루스칼 II: 가중치가 작은 간선부터 검토한다. */
    qsort(edges, edge_count, sizeof edges[0], compare_edges);
    puts("크루스칼 Ⅱ 알고리즘 - 최소 신장 트리");
    for (size_t i = 0; i < edge_count && selected < VERTEX_COUNT - 1; ++i) {
        Edge edge = edges[i];
        int from_root = find_root(sets, edge.from);
        int to_root = find_root(sets, edge.to);
        printf("간선 %c-%c (가중치 %d) - ", labels[edge.from], labels[edge.to], edge.weight);
        if (from_root == to_root) {
            puts("사이클이 생겨 건너뜀");
            continue;
        }

        sets[to_root] = from_root;
        tree[edge.from][edge.to] = edge.weight;
        tree[edge.to][edge.from] = edge.weight;
        total += edge.weight;
        ++selected;
        puts("선택");
    }

    if (selected != VERTEX_COUNT - 1) {
        fputs("그래프가 연결되어 있지 않습니다.\n", stderr);
        return EXIT_FAILURE;
    }
    printf("최소 신장 트리의 총 가중치 = %d\n", total);

    int parents[VERTEX_COUNT];
    int costs[VERTEX_COUNT] = {0};
    record_tree_paths(tree, A, -1, parents, costs);
    puts("\n최소 신장 트리에서 a부터 각 정점까지의 경로");
    for (int vertex = 0; vertex < VERTEX_COUNT; ++vertex) {
        printf("%c까지 (비용 %d) - ", labels[vertex], costs[vertex]);
        print_path(parents, vertex);
        putchar('\n');
    }
    return EXIT_SUCCESS;
}
