#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { A, B, C, D, E, F, VERTEX_COUNT };
static const char labels[] = "abcdef";

/* 행과 열은 a, b, c, d, e, f 순서이며 0은 간선이 없음을 뜻한다. */
static const int graph[VERTEX_COUNT][VERTEX_COUNT] = {
    {0, 2, 0, 4, 0, 0},
    {2, 0, 4, 4, 3, 1},
    {0, 4, 0, 0, 0, 5},
    {4, 4, 0, 0, 2, 0},
    {0, 3, 0, 2, 0, 5},
    {0, 1, 5, 0, 5, 0}
};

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
    int key[VERTEX_COUNT];
    int parents[VERTEX_COUNT];
    int costs[VERTEX_COUNT] = {0};
    bool in_tree[VERTEX_COUNT] = {false};
    int total = 0;

    for (int vertex = 0; vertex < VERTEX_COUNT; ++vertex) {
        key[vertex] = INT_MAX;
        parents[vertex] = -1;
    }
    key[A] = 0;

    puts("프림 알고리즘 - a에서 시작하는 최소 신장 트리");
    for (int step = 0; step < VERTEX_COUNT; ++step) {
        int current = -1;
        int minimum = INT_MAX;
        for (int vertex = 0; vertex < VERTEX_COUNT; ++vertex) {
            if (!in_tree[vertex] && key[vertex] < minimum) {
                current = vertex;
                minimum = key[vertex];
            }
        }
        if (current < 0) {
            fputs("그래프가 연결되어 있지 않습니다.\n", stderr);
            return EXIT_FAILURE;
        }

        in_tree[current] = true;
        int previous = parents[current];
        if (previous >= 0) {
            total += key[current];
            costs[current] = costs[previous] + key[current];
            printf("간선 %c-%c (가중치 %d) 선택\n",
                   labels[previous], labels[current], key[current]);
        }

        /* 트리 바깥 정점마다 트리에 연결하는 가장 가벼운 간선을 기억한다. */
        for (int next = 0; next < VERTEX_COUNT; ++next) {
            int weight = graph[current][next];
            if (!in_tree[next] && weight > 0 && weight < key[next]) {
                key[next] = weight;
                parents[next] = current;
            }
        }
    }
    printf("최소 신장 트리의 총 가중치 = %d\n", total);

    puts("\n최소 신장 트리에서 a부터 각 정점까지의 경로");
    for (int vertex = 0; vertex < VERTEX_COUNT; ++vertex) {
        printf("%c까지 (비용 %d) - ", labels[vertex], costs[vertex]);
        print_path(parents, vertex);
        putchar('\n');
    }
    return EXIT_SUCCESS;
}
