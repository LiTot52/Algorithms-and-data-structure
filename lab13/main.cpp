// Лабораторная работа №13. Алгоритмы Прима и Краскала.
// Программа строит минимальное остовное дерево двумя алгоритмами
// и сравнивает их время работы на тестовых графах.

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>
using namespace std;
using namespace chrono;

struct Edge
{
    int u;
    int v;
    int weight;
};

class Prim
{
private:
    int vertexCount;
    vector<vector<pair<int, int>>> graph;

public:
    explicit Prim(int n) : vertexCount(n), graph(n) {}

    void addEdge(int u, int v, int weight)
    {
        graph[u].push_back({v, weight});
        graph[v].push_back({u, weight});
    }

    pair<int, vector<Edge>> run(int start = 0) const
    {
        // Приоритетная очередь хранит рёбра, ведущие к ещё не включённым вершинам.
        vector<bool> used(vertexCount, false);
        priority_queue<tuple<int, int, int>,
                       vector<tuple<int, int, int>>,
                       greater<tuple<int, int, int>>> edges;
        vector<Edge> result;
        int total = 0;
        used[start] = true;
        for (const pair<int, int>& edge : graph[start])
            edges.push(make_tuple(edge.second, start, edge.first));

        while (!edges.empty() && static_cast<int>(result.size()) < vertexCount - 1)
        {
            tuple<int, int, int> current = edges.top();
            int weight = get<0>(current);
            int u = get<1>(current);
            int v = get<2>(current);
            edges.pop();
            if (used[v])
                continue;
            used[v] = true;
            total += weight;
            result.push_back({u, v, weight});
            for (const pair<int, int>& edge : graph[v])
                if (!used[edge.first])
                    edges.push(make_tuple(edge.second, v, edge.first));
        }
        if (static_cast<int>(result.size()) != vertexCount - 1)
            total = -1;
        return {total, result};
    }
};

class DSU
{
private:
    vector<int> parent;
    vector<int> rank;

public:
    explicit DSU(int n) : parent(n), rank(n, 0)
    {
        for (int i = 0; i < n; ++i)
            parent[i] = i;
    }

    int find(int v)
    {
        // Сжатие пути ускоряет последующие поиски представителя множества.
        if (parent[v] != v)
            parent[v] = find(parent[v]);
        return parent[v];
    }

    bool unite(int a, int b)
    {
        // Объединение по рангу не даёт деревьям DSU становиться высокими.
        a = find(a);
        b = find(b);
        if (a == b)
            return false;
        if (rank[a] < rank[b])
            swap(a, b);
        parent[b] = a;
        if (rank[a] == rank[b])
            ++rank[a];
        return true;
    }
};

pair<int, vector<Edge>> kruskal(int vertexCount, vector<Edge> edges)
{
    // Сортировать рёбра по весу и добавлять только соединяющие разные компоненты.
    sort(edges.begin(), edges.end(),
         [](const Edge& a, const Edge& b)
         { return a.weight < b.weight; });
    DSU dsu(vertexCount);
    vector<Edge> result;
    int total = 0;
    for (const Edge& edge : edges)
    {
        if (dsu.unite(edge.u, edge.v))
        {
            result.push_back(edge);
            total += edge.weight;
            if (static_cast<int>(result.size()) == vertexCount - 1)
                break;
        }
    }
    if (static_cast<int>(result.size()) != vertexCount - 1)
        total = -1;
    return {total, result};
}

void printEdges(const vector<Edge>& edges)
{
    for (const Edge& edge : edges)
        cout << edge.u << "-" << edge.v << " (" << edge.weight << ")" << endl;
}

int main()
{
    // Задание 3. Подготовить сеть городов и решить задачу о прокладке дорог.
    const int n = 6;
    vector<Edge> edges = {
        {0, 1, 4}, {0, 2, 3}, {1, 2, 2},
        {1, 3, 2}, {2, 4, 3}, {3, 4, 5}, {4, 5, 5}
    };
    vector<string> cities = {"A", "B", "C", "D", "E", "F"};

    // Задание 1. Построить MST алгоритмом Прима с приоритетной очередью.
    Prim prim(n);
    for (const Edge& edge : edges)
        prim.addEdge(edge.u, edge.v, edge.weight);

    auto primResult = prim.run();
    cout << "Алгоритм Прима" << endl;
    if (primResult.first >= 0)
    {
        cout << "Минимальная стоимость: " << primResult.first << endl;
        cout << "Рёбра в порядке добавления:" << endl;
        printEdges(primResult.second);
    }
    else
        cout << "Граф не связный." << endl;

    // Задание 2. Построить MST алгоритмом Краскала с использованием DSU.
    auto kruskalResult = kruskal(n, edges);
    cout << "\nАлгоритм Краскала с DSU" << endl;
    if (kruskalResult.first >= 0)
    {
        cout << "Минимальная стоимость: " << kruskalResult.first << endl;
        cout << "Рёбра в порядке добавления:" << endl;
        for (const Edge& edge : kruskalResult.second)
            cout << cities[edge.u] << "-" << cities[edge.v]
                 << " (" << edge.weight << ")" << endl;
    }
    else
        cout << "Граф не связный. Компонент больше одной." << endl;

    // Задание 3. Сравнить время алгоритмов на связных случайных графах.
    cout << "\nСравнение времени на случайных графах" << endl;
    cout << setw(8) << "V" << setw(15) << "Прим (мкс)"
         << setw(15) << "Краскал (мкс)" << endl;
    for (int vertices : {100, 500, 1000})
    {
        vector<Edge> randomEdges;
        Prim randomPrim(vertices);
        mt19937 engine(vertices);
        uniform_int_distribution<int> weights(1, 1000);
        for (int u = 0; u < vertices - 1; ++u)
        {
            int w = weights(engine);
            randomPrim.addEdge(u, u + 1, w);
            randomEdges.push_back({u, u + 1, w});
        }
        for (int u = 0; u < vertices; ++u)
            for (int count = 0; count < 3; ++count)
            {
                int v = engine() % vertices;
                if (u != v)
                {
                    int w = weights(engine);
                    randomPrim.addEdge(u, v, w);
                    randomEdges.push_back({u, v, w});
                }
            }
        auto startPrim = steady_clock::now();
        randomPrim.run();
        auto finishPrim = steady_clock::now();
        auto startKruskal = steady_clock::now();
        kruskal(vertices, randomEdges);
        auto finishKruskal = steady_clock::now();
        cout << setw(8) << vertices
             << setw(15) << duration_cast<microseconds>(finishPrim - startPrim).count()
             << setw(15) << duration_cast<microseconds>(finishKruskal - startKruskal).count()
             << endl;
    }
    return 0;
}
