#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <iomanip>
#include <windows.h>

using namespace std;

long long comparisons = 0;
long long assignments = 0;

struct Edge {
    int u, v, weight;
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

struct DSU {
    vector<int> parent;
    DSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
        }
    }
};

void runKruskal(int V, vector<Edge>& edges) {
    comparisons = 0;
    assignments = 0;
    vector<Edge> mst;
    DSU dsu(V);

    sort(edges.begin(), edges.end());


    int weightSum = 0;
    for (const auto& edge : edges) {
        comparisons++;
        if (dsu.find(edge.u) != dsu.find(edge.v)) {
            dsu.unite(edge.u, edge.v);
            mst.push_back(edge);
            weightSum += edge.weight;
            assignments++;
        }
    }

    cout << "--- Алгоритм Крускала ---" << endl;
    cout << "Вага MST: " << weightSum << endl;
    cout << "Ребра: ";
    for (const auto& e : mst) cout << "(" << e.u + 1 << "-" << e.v + 1 << ") ";
    cout << endl;
}

void runPrim(int V, const vector<vector<pair<int, int>>>& adj) {
    comparisons = 0;
    assignments = 0;
    int weightSum = 0;
    vector<int> parent(V, -1);
    vector<int> key(V, 99999);
    vector<bool> inMST(V, false);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    key[0] = 0;
    pq.push({ 0, 0 });
    assignments += 2;

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        if (inMST[u]) continue;
        inMST[u] = true;
        assignments++;

        weightSum += key[u];

        for (auto& neighbor : adj[u]) {
            int v = neighbor.first;
            int weight = neighbor.second;

            comparisons++;
            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                pq.push({ key[v], v });
                parent[v] = u;
                assignments += 3;
            }
        }
    }

    cout << "--- Алгоритм Прима ---" << endl;
    cout << "Вага MST: " << weightSum << endl;
    cout << "Ребра: ";
    for (int i = 1; i < V; ++i) {
        if (parent[i] != -1)
            cout << "(" << parent[i] + 1 << "-" << i + 1 << ") ";
    }
    cout << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int V = 10;
    vector<Edge> edges = {
        {0, 1, 2}, {0, 2, 4},
        {1, 3, 4}, {1, 7, 6},
        {2, 3, 3}, {2, 4, 6},
        {3, 5, 3}, {3, 4, 5},
        {4, 5, 4}, {4, 8, 2}, {4, 9, 1},
        {5, 8, 2}, {5, 6, 3},
        {6, 7, 5}, {6, 8, 4},
        {8, 9, 2}
    };

    vector<vector<pair<int, int>>> adj(V);
    for (const auto& e : edges) {
        adj[e.u].push_back({ e.v, e.weight });
        adj[e.v].push_back({ e.u, e.weight });
    }

    cout << "Лабораторна 11-12. Алгоритми Прима та Крускала\n" << endl;

    long long kComp, kAssig, pComp, pAssig;


    runKruskal(V, edges);
    kComp = comparisons;
    kAssig = assignments;
    cout << "Порівнянь: " << kComp << ", Присвоєнь: " << kAssig << "\n" << endl;


    runPrim(V, adj);
    pComp = comparisons;
    pAssig = assignments;
    cout << "Порівнянь: " << pComp << ", Присвоєнь: " << pAssig << "\n" << endl;


    cout << "------------------------------------------------" << endl;
    cout << "| Алгоритм   |   Порівняння   |   Присвоєння   |" << endl;
    cout << "------------------------------------------------" << endl;
    cout << "| Крускала   | " << setw(14) << kComp << " | " << setw(14) << kAssig << " |" << endl;
    cout << "| Прима      | " << setw(14) << pComp << " | " << setw(14) << pAssig << " |" << endl;
    cout << "------------------------------------------------" << endl;

    system("pause");
    return 0;
}