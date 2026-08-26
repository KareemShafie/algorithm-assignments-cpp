#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include "SinglyList.h"

using namespace std;

struct Edge {
    int u;
    int v;
    int w;
};

class Graph {
public:
    int vertices;
    vector<Edge> edges;
    vector<vector<int>> matrix;
    vector<SinglyList> adjList;

    Graph(int v) {
        vertices = v;
        matrix.resize(v + 1, vector<int>(v + 1, 0));
        adjList.resize(v + 1);
    }

    void addEdge(int u, int v, int w) {
        Edge e;
        e.u = u;
        e.v = v;
        e.w = w;

        edges.push_back(e);

        matrix[u][v] = w;
        matrix[v][u] = w;

        adjList[u].insert(v, w);
        adjList[v].insert(u, w);
    }
};

#endif