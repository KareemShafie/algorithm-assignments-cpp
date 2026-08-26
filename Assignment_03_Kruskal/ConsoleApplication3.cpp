#include <iostream>
#include <vector>
#include <map>
#include "Graph.h"

using namespace std;

/*
    from HW1:
    i use the Graph class from Graph.h
    Graph stores the input using:
    1- array of objects (edges)
    2- matrix
    3- linked list representation
*/

/*
    hw3 starts here:
    DSU arrays used for Union-Find version 3
*/
vector<int> parentArr;
vector<int> rankArr;

// create initial sets
void makeSet(int n) {
    parentArr.assign(n + 1, -1);
    rankArr.assign(n + 1, 0);
}

// Find root using path compression
int findSet(int x) {
    if (parentArr[x] < 0)
        return x;

    parentArr[x] = findSet(parentArr[x]);
    return parentArr[x];
}

// union two sets using union by rank
bool unionSet(int a, int b) {
    int rootA = findSet(a);
    int rootB = findSet(b);

    if (rootA == rootB)
        return false;

    if (rankArr[rootA] < rankArr[rootB]) {
        parentArr[rootB] += parentArr[rootA];
        parentArr[rootA] = rootB;
    }
    else if (rankArr[rootA] > rankArr[rootB]) {
        parentArr[rootA] += parentArr[rootB];
        parentArr[rootB] = rootA;
    }
    else {
        parentArr[rootA] += parentArr[rootB];
        parentArr[rootB] = rootA;
        rankArr[rootA]++;
    }

    return true;
}

// sort edges manually by weight
void sortEdges(vector<Edge>& edges) {
    for (int i = 0; i < edges.size() - 1; i++) {
        for (int j = i + 1; j < edges.size(); j++) {
            if (edges[j].w < edges[i].w) {
                Edge temp = edges[i];
                edges[i] = edges[j];
                edges[j] = temp;
            }
        }
    }
}

// print all current sets
void printSets(int n) {
    map<int, vector<int>> sets;

    for (int i = 1; i <= n; i++) {
        int root = findSet(i);
        sets[root].push_back(i);
    }

    for (map<int, vector<int>>::iterator it = sets.begin(); it != sets.end(); it++) {
        cout << "{";

        vector<int> group = it->second;

        for (int i = 0; i < group.size(); i++) {
            cout << group[i];

            if (i != group.size() - 1)
                cout << ", ";
        }

        cout << "} ";
    }

    cout << endl;
}

// Count connected components using DSU
int countComponents(Graph& G) {
    makeSet(G.vertices);

    // from HW1:
    // i use the array of objects representation: G.edges
    for (int i = 0; i < G.edges.size(); i++) {
        unionSet(G.edges[i].u, G.edges[i].v);
    }

    int components = 0;

    for (int i = 1; i <= G.vertices; i++) {
        if (findSet(i) == i)
            components++;
    }

    return components;
}

// check if graph has cycles using DSU
bool hasCycle(Graph& G) {
    makeSet(G.vertices);

    // From HW1:
    // edges are already stored inside the Graph object
    for (int i = 0; i < G.edges.size(); i++) {
        if (!unionSet(G.edges[i].u, G.edges[i].v))
            return true;
    }

    return false;
}

// Apply Kruskal algorithm
void kruskal(Graph& G) {
    // from HW1:
    // copy edges from the Graph class representation
    vector<Edge> edges = G.edges;

    sortEdges(edges);
    makeSet(G.vertices);

    vector<Edge> mst;
    int totalWeight = 0;
    int step = 1;

    cout << "The sets:" << endl;

    cout << "Step" << step << ": ";
    printSets(G.vertices);
    step++;

    for (int i = 0; i < edges.size(); i++) {
        if (unionSet(edges[i].u, edges[i].v)) {
            mst.push_back(edges[i]);
            totalWeight += edges[i].w;

            cout << "Step" << step << ": ";
            printSets(G.vertices);
            step++;
        }

        if (mst.size() == G.vertices - 1)
            break;
    }

    cout << "The final parent array: ";
    for (int i = 1; i <= G.vertices; i++) {
        cout << parentArr[i];

        if (i != G.vertices)
            cout << ", ";
    }
    cout << endl;

    cout << "The MST edges: ";
    for (int i = 0; i < mst.size(); i++) {
        cout << "(" << mst[i].u << "," << mst[i].v << ")";

        if (i != mst.size() - 1)
            cout << ", ";
    }
    cout << endl;

    cout << "The weight of the MST is: " << totalWeight << endl;
}

// DFS help to find any path
bool findPathDFS(int current, int target, Graph& G,
    vector<bool>& visited, vector<int>& path) {

    visited[current] = true;
    path.push_back(current);

    if (current == target)
        return true;

    // From HW1:
    // i use linked list representation to move through neighbors
    adjNode* temp = G.adjList[current].head;

    while (temp != nullptr) {
        int next = temp->vertex;

        if (!visited[next]) {
            if (findPathDFS(next, target, G, visited, path))
                return true;
        }

        temp = temp->next;
    }

    path.pop_back();
    return false;
}

// Find path between two nodes entered by user
void findPathBetweenNodes(Graph& G) {
    while (true) {
        int start, target;

        cout << "Enter two nodes to find a path between them or enter -1 to exit." << endl;
        cout << "Input: ";
        cin >> start;

        if (start == -1) {
            cout << "Goodbye!" << endl;
            break;
        }

        cin >> target;

        if (start < 1 || start > G.vertices || target < 1 || target > G.vertices) {
            cout << "Output: Invalid node number." << endl;
            continue;
        }

        vector<bool> visited(G.vertices + 1, false);
        vector<int> path;

        bool found = findPathDFS(start, target, G, visited, path);

        if (found) {
            cout << "Output: ";
            for (int i = 0; i < path.size(); i++) {
                cout << path[i];

                if (i != path.size() - 1)
                    cout << ", ";
            }
            cout << endl;
        }
        else {
            cout << "Output: No path exists between these nodes" << endl;
        }
    }
}

int main() {
    int n, m;

    cout << "Enter number of nodes: ";
    cin >> n;

    /*
        from HW1:
        Create graph object
        This object stores the graph in edges, matrix, and linked lists
    */
    Graph G(n);

    cout << "Enter number of edges: ";
    cin >> m;

    cout << "Enter edges as: node1 node2 weight" << endl;

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        // from HW1:
        // addEdge stores the edge in all graph representations
        G.addEdge(u, v, w);
    }

    /*
        HW3 logic:
        Check connectivity, apply Kruskal, detect cycles, and find paths
    */
    int components = countComponents(G);

    if (components == 1) {
        cout << "The graph is connected, it has one connected component" << endl;
        kruskal(G);
    }
    else {
        cout << "The graph is not connected, it has " << components << " connected components" << endl;
        cout << "The graph does not have a spanning tree because it is not connected" << endl;
    }

    if (hasCycle(G)) {
        cout << "The graph has cycles" << endl;
    }
    else {
        cout << "The graph is acyclic" << endl;
    }

    findPathBetweenNodes(G);

    return 0;
}

/*
example 1 input:

6
8
1 2 5
1 4 7
2 4 6
2 3 10
2 6 20
4 6 10
6 5 20
3 5 40

then try paths:
1 5
1 2
-1


example 2 input:

5
4
1 2 20
1 3 10
2 3 15
4 5 30

then try paths:
1 3
1 5
-1
*/