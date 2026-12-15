#include <iostream>

#define MAXINT 32767
#define MVNum 100

//图的邻接矩阵定义法
struct AMGraph{
    char vexs[MVNum];
    int arcs[MVNum][MVNum];
    int vexnum, arcnum;
};

//图的邻接表定义法
struct ArcNode{
    int adjvex;
    ArcNode* nextarc;
};

struct VNode{
    int data;
    ArcNode* firstarc;
};

struct ALGraph{
    VNode vexs[MVNum];
    int vexnum, arcnum;
};

//图的深度优先遍历算法DFS
int visited[MVNum] = {};
void DFS(const AMGraph& graph, int v) {
    std::cout << v << ' ';
    visited[v] = 1;
    for (int w = 0; w < graph.vexnum; ++w) {
        if (visited[w] == 0 && graph.arcs[v][w] != 0) {
            DFS(graph, w);
        }
    }
}

//图的广度优先遍历算法BFS
void BFS(const AMGraph& graph) {
    for (int v = 0; v < graph.vexnum; ++v) {
        for (int w = 0; w < graph.vexnum; ++w) {
            if (visited[w] == 0 && graph.arcs[v][w] != 0) {
                std::cout << w << ' ';
                visited[w] = 1;
            }
        }
    }
}