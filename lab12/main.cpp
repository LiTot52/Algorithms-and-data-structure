// Лабораторная работа №12. Алгоритмы Дейкстры и Флойда-Уоршелла.
// Программа находит кратчайшие пути, сравнивает алгоритмы на графе
// и измеряет время их работы для нескольких размеров входных данных.

#include <iostream>
#include <vector>
#include <queue>
#include <random>
#include <chrono>
#include <iomanip>
#include <limits>
using namespace std;
using namespace chrono;

const long long INF = numeric_limits<long long>::max() / 4;

class DijkstraGraph
{
private:
    int vertexCount;
    vector<vector<pair<int, int>>> adjacency;

public:
    explicit DijkstraGraph(int n) : vertexCount(n), adjacency(n) {}

    void addUndirectedEdge(int u, int v, int weight)
    {
        adjacency[u].push_back({v, weight});
        adjacency[v].push_back({u, weight});
    }

    vector<long long> distances(int start) const
    {
        // Очередь каждый раз выбирает вершину с минимальным расстоянием.
        vector<long long> dist(vertexCount, INF);
        priority_queue<pair<long long, int>,
                       vector<pair<long long, int>>,
                       greater<pair<long long, int>>> pq;
        dist[start] = 0;
        pq.push({0, start});
        while (!pq.empty())
        {
            pair<long long, int> current = pq.top();
            long long distance = current.first;
            int vertex = current.second;
            pq.pop();
            if (distance != dist[vertex])
                continue;
            for (const pair<int, int>& edge : adjacency[vertex])
            {
                int to = edge.first;
                int weight = edge.second;
                long long newDistance = distance + weight;
                if (newDistance < dist[to])
                {
                    dist[to] = newDistance;
                    pq.push({newDistance, to});
                }
            }
        }
        return dist;
    }
};

class FloydWarshall
{
private:
    int vertexCount;
    vector<vector<long long>> dist;

public:
    explicit FloydWarshall(int n) : vertexCount(n),
        dist(n, vector<long long>(n, INF)) {}

    void setEdge(int u, int v, long long weight)
    {
        dist[u][v] = weight;
    }

    void run()
    {
        // Проверять для каждой пары путь через очередную промежуточную вершину.
        for (int i = 0; i < vertexCount; ++i)
            dist[i][i] = 0;
        for (int k = 0; k < vertexCount; ++k)
            for (int i = 0; i < vertexCount; ++i)
                for (int j = 0; j < vertexCount; ++j)
                    if (dist[i][k] != INF && dist[k][j] != INF)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
    }

    void print() const
    {
        cout << "Матрица кратчайших расстояний:" << endl;
        for (int i = 0; i < vertexCount; ++i)
        {
            for (int j = 0; j < vertexCount; ++j)
            {
                if (dist[i][j] >= INF)
                    cout << setw(8) << "INF";
                else
                    cout << setw(8) << dist[i][j];
            }
            cout << endl;
        }
    }

    long double hasNegativeCycle() const
    {
        for (int i = 0; i < vertexCount; ++i)
            if (dist[i][i] < 0)
                return true;
        return false;
    }

    long long distance(int i, int j) const { return dist[i][j]; }
};

void printDijkstraResult(const vector<long long>& dist)
{
    cout << "Расстояния от вершины 0:" << endl;
    for (size_t i = 0; i < dist.size(); ++i)
    {
        cout << i << ": ";
        if (dist[i] >= INF)
            cout << "недостижима";
        else
            cout << dist[i];
        cout << endl;
    }
}

int main()
{
    // Задание 1. Запустить Дейкстру с priority_queue на неориентированном графе.
    cout << "=== Часть 1. Алгоритм Дейкстры ===" << endl;
    DijkstraGraph dijkstra(6);
    dijkstra.addUndirectedEdge(0, 1, 7);
    dijkstra.addUndirectedEdge(0, 2, 9);
    dijkstra.addUndirectedEdge(0, 5, 14);
    dijkstra.addUndirectedEdge(1, 2, 10);
    dijkstra.addUndirectedEdge(1, 3, 15);
    dijkstra.addUndirectedEdge(2, 3, 11);
    dijkstra.addUndirectedEdge(2, 5, 2);
    dijkstra.addUndirectedEdge(3, 4, 6);
    dijkstra.addUndirectedEdge(4, 5, 9);
    printDijkstraResult(dijkstra.distances(0));

    // Задание 2. Вывести матрицу расстояний для ориентированного графа.
    cout << "\n=== Часть 2. Алгоритм Флойда-Уоршелла ===" << endl;
    FloydWarshall floyd(5);
    floyd.setEdge(0, 1, 3);
    floyd.setEdge(0, 2, 8);
    floyd.setEdge(0, 4, -4);
    floyd.setEdge(1, 2, 7);
    floyd.setEdge(1, 3, 1);
    floyd.setEdge(2, 1, 4);
    floyd.setEdge(3, 0, 2);
    floyd.setEdge(3, 2, -5);
    floyd.setEdge(4, 3, 6);
    floyd.run();
    floyd.print();
    cout << "Отрицательный цикл: "
         << (floyd.hasNegativeCycle() ? "есть" : "нет") << endl;

    // Задание 3. Сравнить результаты и время на тестовых графах.
    cout << "\n=== Часть 3. Сравнение на случайном графе из 20 вершин ===" << endl;
    mt19937 randomEngine(42);
    DijkstraGraph randomDijkstra(20);
    FloydWarshall randomFloyd(20);
    uniform_int_distribution<int> weightDistribution(1, 20);
    for (int u = 0; u < 20; ++u)
    {
        for (int v = u + 1; v < 20; ++v)
            if (weightDistribution(randomEngine) <= 6)
            {
                int weight = weightDistribution(randomEngine);
                randomDijkstra.addUndirectedEdge(u, v, weight);
                randomFloyd.setEdge(u, v, weight);
            }
    }
    vector<long long> randomDistances = randomDijkstra.distances(0);
    randomFloyd.run();
    cout << "Расстояние Дейкстры 0 -> 19: "
         << (randomDistances[19] >= INF ? -1 : randomDistances[19]) << endl;
    cout << "Расстояние Флойда-Уоршелла 0 -> 19: "
         << (randomFloyd.distance(0, 19) >= INF ? -1 :
             randomFloyd.distance(0, 19)) << endl;

    cout << "\nЗамеры времени (мкс):" << endl;
    cout << setw(8) << "V" << setw(18) << "Дейкстра" << setw(22) << "Флойда-Уоршелла" << endl;
    for (int vertices : {10, 20, 50, 100})
    {
        DijkstraGraph graph(vertices);
        FloydWarshall matrix(vertices);
        mt19937 engine(1000 + vertices);
        uniform_int_distribution<int> weights(1, 50);
        for (int u = 0; u < vertices; ++u)
            for (int v = 0; v < vertices; ++v)
                if (u != v && (engine() % 4 == 0))
                {
                    int w = weights(engine);
                    matrix.setEdge(u, v, w);
                    if (u < v)
                        graph.addUndirectedEdge(u, v, w);
                }
        auto dijkstraStart = steady_clock::now();
        graph.distances(0);
        auto dijkstraFinish = steady_clock::now();
        auto floydStart = steady_clock::now();
        matrix.run();
        auto floydFinish = steady_clock::now();
        cout << setw(8) << vertices
             << setw(18) << duration_cast<microseconds>(dijkstraFinish - dijkstraStart).count()
             << setw(22) << duration_cast<microseconds>(floydFinish - floydStart).count()
             << endl;
    }
    return 0;
}
