#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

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
    int distances[VERTEX_COUNT];
    int parents[VERTEX_COUNT];
    bool settled[VERTEX_COUNT] = {false};

    for (int vertex = 0; vertex < VERTEX_COUNT; ++vertex) {
        distances[vertex] = INT_MAX;
        parents[vertex] = -1;
    }
    distances[A] = 0;

    puts("다익스트라 알고리즘 - a에서 출발하는 최단경로");
    for (int step = 0; step < VERTEX_COUNT; ++step) {
        int current = -1;
        int minimum = INT_MAX;
        for (int vertex = 0; vertex < VERTEX_COUNT; ++vertex) {
            if (!settled[vertex] && distances[vertex] < minimum) {
                current = vertex;
                minimum = distances[vertex];
            }
        }
        if (current < 0) {
            break;
        }

        settled[current] = true;
        printf("정점 %c의 최단거리 확정 (거리 %d)\n", labels[current], distances[current]);

        /* a에서 current를 거치는 경로가 더 짧으면 거리와 이전 정점을 바꾼다. */
        for (int next = 0; next < VERTEX_COUNT; ++next) {
            int weight = graph[current][next];
            if (settled[next] || weight == 0 || weight > INT_MAX - minimum) {
                continue;
            }
            int candidate = minimum + weight;
            if (candidate < distances[next]) {
                distances[next] = candidate;
                parents[next] = current;
            }
        }
    }

    puts("\na부터 각 정점까지의 최단경로");
    for (int vertex = 0; vertex < VERTEX_COUNT; ++vertex) {
        if (distances[vertex] == INT_MAX) {
            printf("정점 %c에 도달할 수 없습니다.\n", labels[vertex]);
            continue;
        }
        printf("%c까지 (거리 %d) - ", labels[vertex], distances[vertex]);
        print_path(parents, vertex);
        putchar('\n');
    }
    return 0;
}
