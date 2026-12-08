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

// Бесконечность для недостижимых вершин,
const long long INF = numeric_limits<long long>::max() / 4;

// Класс графа для алгоритма Дейкстры, хранит списки смежности
class DijkstraGraph
{
private:
    int vertexCount;                          // число вершин
    vector<vector<pair<int, int>>> adjacency; // для каждой вершины список пар: сосед и вес ребра

public:
    // Конструктор: создаёт граф из n вершин без рёбер
    explicit DijkstraGraph(int n) : vertexCount(n), adjacency(n) {}

    // Добавляет неориентированное ребро с весом
    void addUndirectedEdge(int u, int v, int weight)
    {
        adjacency[u].push_back({v, weight}); // ребро из u в v
        adjacency[v].push_back({u, weight}); // ребро из v в u
    }

    // Алгоритм Дейкстры: кратчайшие расстояния от start до всех вершин
    vector<long long> distances(int start) const
    {
        vector<long long> dist(vertexCount, INF); // расстояния, сначала все бесконечные
        // Очередь с приоритетом: наверху пара с наименьшим расстоянием
        priority_queue<pair<long long, int>,
                       vector<pair<long long, int>>,
                       greater<pair<long long, int>>>
            pq;
        dist[start] = 0;     // до старта расстояние ноль
        pq.push({0, start}); // кладём старт в очередь
        while (!pq.empty())  // пока есть вершины
        {
            pair<long long, int> current = pq.top(); // берём ближайшую вершину
            long long distance = current.first;      // расстояние до неё
            int vertex = current.second;             // номер вершины
            pq.pop();                                // убираем из очереди
            if (distance != dist[vertex])            // устаревшая запись, пропускаем
                continue;
            for (const pair<int, int> &edge : adjacency[vertex]) // перебираем соседей
            {
                int to = edge.first;                       // номер соседа
                int weight = edge.second;                  // вес ребра
                long long newDistance = distance + weight; // путь через текущую вершину
                if (newDistance < dist[to])                // нашли путь короче
                {
                    dist[to] = newDistance;     // обновляем расстояние
                    pq.push({newDistance, to}); // кладём в очередь
                }
            }
        }
        return dist;
    }
};

// Класс для алгоритма Флойда-Уоршелла, хранит матрицу расстояний
class FloydWarshall
{
private:
    int vertexCount;                // число вершин
    vector<vector<long long>> dist; // матрица расстояний между всеми парами вершин

public:
    // Конструктор: все расстояния сначала бесконечные
    explicit FloydWarshall(int n) : vertexCount(n),
                                    dist(n, vector<long long>(n, INF)) {}

    // Задаёт ориентированное ребро из u в v с весом
    void setEdge(int u, int v, long long weight)
    {
        dist[u][v] = weight;
    }

    // Запускает алгоритм: ищет кратчайшие пути между всеми парами вершин
    void run()
    {
        for (int i = 0; i < vertexCount; ++i)
            dist[i][i] = 0;                                                    // до самой себя расстояние ноль
        for (int k = 0; k < vertexCount; ++k)                                  // промежуточная вершина
            for (int i = 0; i < vertexCount; ++i)                              // начало пути
                for (int j = 0; j < vertexCount; ++j)                          // конец пути
                    if (dist[i][k] != INF && dist[k][j] != INF)                // оба участка существуют
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]); // берём путь покороче
    }

    // Выводит матрицу кратчайших расстояний
    void print() const
    {
        cout << "Матрица кратчайших расстояний:" << endl;
        for (int i = 0; i < vertexCount; ++i)
        {
            for (int j = 0; j < vertexCount; ++j)
            {
                if (dist[i][j] >= INF)
                    cout << setw(8) << "INF"; // пути нет
                else
                    cout << setw(8) << dist[i][j]; // длина пути
            }
            cout << endl;
        }
    }

    // Проверяет наличие отрицательного цикла
    long double hasNegativeCycle() const
    {
        for (int i = 0; i < vertexCount; ++i)
            if (dist[i][i] < 0) // отрицательное расстояние до себя значит цикл
                return true;
        return false;
    }

    // Возвращает расстояние от i до j
    long long distance(int i, int j) const { return dist[i][j]; }
};

// Выводит расстояния от вершины 0 из результата Дейкстры
void printDijkstraResult(const vector<long long> &dist)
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
    // Часть 1. Дейкстра на неориентированном графе из 6 вершин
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
    printDijkstraResult(dijkstra.distances(0)); // расстояния от вершины 0

    // Часть 2. Флойд-Уоршелл на ориентированном графе из 5 вершин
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
    floyd.run();   // считаем все расстояния
    floyd.print(); // выводим матрицу
    cout << "Отрицательный цикл: "
         << (floyd.hasNegativeCycle() ? "есть" : "нет") << endl;

    // Часть 3. Сравнение алгоритмов на случайном графе из 20 вершин
    cout << "\n=== Часть 3. Сравнение на случайном графе из 20 вершин ===" << endl;
    mt19937 randomEngine(42); // генератор случайных чисел с фиксированным зерном
    DijkstraGraph randomDijkstra(20);
    FloydWarshall randomFloyd(20);
    uniform_int_distribution<int> weightDistribution(1, 20); // случайные числа от 1 до 20
    for (int u = 0; u < 20; ++u)
    {
        for (int v = u + 1; v < 20; ++v)
            if (weightDistribution(randomEngine) <= 6) // ребро появляется с вероятностью 6 из 20
            {
                int weight = weightDistribution(randomEngine); // случайный вес ребра
                randomDijkstra.addUndirectedEdge(u, v, weight);
                randomFloyd.setEdge(u, v, weight);
            }
    }
    vector<long long> randomDistances = randomDijkstra.distances(0); // расстояния Дейкстры от 0
    randomFloyd.run();                                               // расстояния Флойда между всеми парами
    cout << "Расстояние Дейкстры 0 -> 19: "
         << (randomDistances[19] >= INF ? -1 : randomDistances[19]) << endl;
    cout << "Расстояние Флойда-Уоршелла 0 -> 19: "
         << (randomFloyd.distance(0, 19) >= INF ? -1 : randomFloyd.distance(0, 19)) << endl;

    // Замеры времени для разных размеров графа
    cout << "\nЗамеры времени (мкс):" << endl;
    cout << setw(8) << "V" << setw(18) << "Дейкстра" << setw(22) << "Флойда-Уоршелла" << endl;
    for (int vertices : {10, 20, 50, 100})
    {
        DijkstraGraph graph(vertices);                // граф для Дейкстры
        FloydWarshall matrix(vertices);               // матрица для Флойда
        mt19937 engine(1000 + vertices);              // свой генератор для каждого размера
        uniform_int_distribution<int> weights(1, 50); // веса от 1 до 50
        for (int u = 0; u < vertices; ++u)
            for (int v = 0; v < vertices; ++v)
                if (u != v && (engine() % 4 == 0)) // ребро с вероятностью одна четвёртая
                {
                    int w = weights(engine); // случайный вес
                    matrix.setEdge(u, v, w); // ребро в матрицу Флойда
                    if (u < v)
                        graph.addUndirectedEdge(u, v, w); // ребро в граф Дейкстры
                }
        auto dijkstraStart = steady_clock::now(); // старт замера Дейкстры
        graph.distances(0);
        auto dijkstraFinish = steady_clock::now(); // конец замера Дейкстры
        auto floydStart = steady_clock::now();     // старт замера Флойда
        matrix.run();
        auto floydFinish = steady_clock::now(); // конец замера Флойда
        cout << setw(8) << vertices
             << setw(18) << duration_cast<microseconds>(dijkstraFinish - dijkstraStart).count()
             << setw(22) << duration_cast<microseconds>(floydFinish - floydStart).count()
             << endl;
    }
    return 0;
}
