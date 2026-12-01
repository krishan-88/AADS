#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>

using namespace std;

struct Edge
{
    int u;
    int v;
    int weight;
};

class DSU
{
private:
    vector<int> parent;
    vector<int> rankValue;

public:

    DSU(int V)
    {
        parent.resize(V);
        rankValue.resize(V, 0);

        for (int i = 0; i < V; i++)
        {
            parent[i] = i;
        }
    }

    int find(int x)
    {
        if (parent[x] == x)
        {
            return x;
        }

        parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int x, int y)
    {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY)
        {
            return;
        }

        if (rankValue[rootX] < rankValue[rootY])
        {
            parent[rootX] = rootY;
        }
        else if (rankValue[rootX] > rankValue[rootY])
        {
            parent[rootY] = rootX;
        }
        else
        {
            parent[rootY] = rootX;
            rankValue[rootX]++;
        }
    }
};

bool compareEdges(const Edge& a, const Edge& b)
{
    return a.weight < b.weight;
}


int main()
{
    int V, E;

    cout << "Enter the number of vertices: ";
    cin >> V;

    vector<string> vertexNames(V);
    map<string, int> vertexIndex;

    cout << "\nEnter the vertex names:\n";

    for (int i = 0; i < V; i++)
    {
        cin >> vertexNames[i];

        if (vertexIndex.find(vertexNames[i]) != vertexIndex.end())
        {
            cout << "Error: Duplicate vertex name entered.\n";
            return 0;
        }

        vertexIndex[vertexNames[i]] = i;
    }

    cout << "\nEnter the number of edges: ";
    cin >> E;

    vector<Edge> edges(E);

    cout << "\nEnter each edge as: source destination weight\n";

    for (int i = 0; i < E; i++)
    {
        string source, destination;

        cout << "Edge " << i + 1 << ": ";
        cin >> source >> destination >> edges[i].weight;

        if (vertexIndex.find(source) == vertexIndex.end() ||
            vertexIndex.find(destination) == vertexIndex.end())
        {
            cout << "Error: Invalid vertex name entered.\n";
            return 0;
        }

        edges[i].u = vertexIndex[source];
        edges[i].v = vertexIndex[destination];
    }

    sort(edges.begin(), edges.end(), compareEdges);

    cout << "\nEdges in non-decreasing order of weight:\n";

    cout << "Edge\tWeight\n";

    for (const Edge& edge : edges)
    {
        cout << vertexNames[edge.u] << " - "
             << vertexNames[edge.v] << "\t"
             << edge.weight << "\n";
    }

    DSU dsu(V);

    vector<Edge> mst;

    int totalCost = 0;

    int mstEdgeCount = 0;

    cout << "\nKruskal's Algorithm Steps:\n";

    for (const Edge& edge : edges)
    {
        if (mstEdgeCount == V - 1)
        {
            break;
        }

        int rootU = dsu.find(edge.u);

        int rootV = dsu.find(edge.v);

        cout << "\nConsidering edge "
             << vertexNames[edge.u] << " - "
             << vertexNames[edge.v]
             << " with weight " << edge.weight << ".\n";

        if (rootU == rootV)
        {
            cout << "Cycle formed. Edge discarded.\n";
        }
        else
        {
            mst.push_back(edge);

            totalCost += edge.weight;

            mstEdgeCount++;

            dsu.unite(edge.u, edge.v);

            cout << "No cycle formed. Edge included in MST.\n";
        }

        cout << "Edges selected so far: "
             << mstEdgeCount
             << " out of "
             << V - 1
             << ".\n";
    }


    if (mstEdgeCount != V - 1)
    {
        cout << "\nThe graph is disconnected.\n";
        cout << "Minimum Spanning Tree does not exist.\n";

        return 0;
    }

    cout << "\nMinimum Spanning Tree:\n";

    cout << "Edge\tWeight\n";

    for (const Edge& edge : mst)
    {
        cout << vertexNames[edge.u] << " - "
             << vertexNames[edge.v]
             << "\t"
             << edge.weight << "\n";
    }

    cout << "\nTotal cost of MST = " << totalCost << "\n";

    return 0;
}

