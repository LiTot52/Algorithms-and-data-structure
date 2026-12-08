# Лабораторная работа №13
# Тема: Алгоритмы Прима и Краскала. Минимальное остовное дерево

**Студент:** Геграев Ислам Русланович
**Группа:** ПИЖ-б-о-25-2
**Вариант:** 2
**Уровень:** продвинутый
**Технологии:** C++

## Содержание

- [Лабораторная работа №13](#лабораторная-работа-13)
- [Тема: Алгоритмы Прима и Краскала. Минимальное остовное дерево](#тема-алгоритмы-прима-и-краскала-минимальное-остовное-дерево)
  - [Содержание](#содержание)
  - [Цель работы](#цель-работы)
  - [Теоретическое обоснование](#теоретическое-обоснование)
  - [Выполнение индивидуального задания](#выполнение-индивидуального-задания)
  - [Вывод](#вывод)
  - [Ответы на контрольные вопросы](#ответы-на-контрольные-вопросы)

## Цель работы

Реализовать алгоритм Прима с приоритетной очередью и алгоритм Краскала с системой непересекающихся множеств, а также применить MST для задачи прокладки сетей.

## Теоретическое обоснование

Минимальное остовное дерево связывает все вершины связного графа с минимальной суммой весов рёбер. Алгоритм Прима растит дерево от одной начальной вершины. Алгоритм Краскала сортирует рёбра и добавляет те, которые не создают цикл.

DSU хранит разбиение вершин на компоненты и поддерживает поиск представителя множества и объединение множеств с ранговой оптимизацией.

## Выполнение индивидуального задания

Вариант 2 реализован в `main.cpp`:

1. Алгоритм Прима реализован с `priority_queue`.
2. Рёбра добавляются в MST в порядке их выбора.
3. Алгоритм Краскала реализован с DSU.
4. Рёбра Краскала выводятся в порядке добавления.
5. Решена прикладная задача соединения шести городов.
6. Для графа из шести городов минимальная стоимость и список рёбер выводятся в консоль.

## ???????? ???

```cpp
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
    int u;      // первая вершина ребра
    int v;      // вторая вершина ребра
    int weight; // стоимость ребра
};

// Часть 1. Алгоритм Прима с приоритетной очередью.
class Prim
{
private:
    int vertexCount;                          // число вершин
    vector<vector<pair<int, int>>> graph;     // сосед и вес ребра

public:
    // Создать граф из n вершин без рёбер.
    explicit Prim(int n) : vertexCount(n), graph(n) {}

    // Добавить ребро в обе стороны, так как граф неориентированный.
    void addEdge(int u, int v, int weight)
    {
        graph[u].push_back({v, weight});
        graph[v].push_back({u, weight});
    }

    // Построить MST, начиная с указанной вершины.
    pair<int, vector<Edge>> run(int start = 0) const
    {
        vector<bool> used(vertexCount, false); // вершины, уже включённые в MST
        // В очереди сначала идёт ребро с наименьшим весом.
        priority_queue<tuple<int, int, int>,
                       vector<tuple<int, int, int>>,
                       greater<tuple<int, int, int>>> edges;
        vector<Edge> result; // рёбра построенного дерева
        int total = 0;        // суммарный вес MST
        used[start] = true;   // начинаем дерево с начальной вершины
        // Добавляем в очередь рёбра, выходящие из начальной вершины.
        for (const pair<int, int>& edge : graph[start])
            edges.push(make_tuple(edge.second, start, edge.first));

        // Добавляем минимальное ребро, пока не включим все вершины.
        while (!edges.empty() && static_cast<int>(result.size()) < vertexCount - 1)
        {
            tuple<int, int, int> current = edges.top();
            int weight = get<0>(current); // вес ребра
            int u = get<1>(current);      // вершина, из которой оно выходит
            int v = get<2>(current);      // вершина, в которую оно ведёт
            edges.pop();                  // удалить обработанное ребро
            if (used[v])                  // не добавлять ребро, создающее цикл
                continue;
            used[v] = true;                         // включить вершину в дерево
            total += weight;                        // учесть стоимость ребра
            result.push_back({u, v, weight});       // сохранить ребро MST
            // Добавить в очередь рёбра из новой вершины к ещё не посещённым.
            for (const pair<int, int>& edge : graph[v])
                if (!used[edge.first])
                    edges.push(make_tuple(edge.second, v, edge.first));
        }
        // Если рёбер меньше V-1, граф не связный и MST не существует.
        if (static_cast<int>(result.size()) != vertexCount - 1)
            total = -1;
        return {total, result};
    }
};

// Часть 2. Система непересекающихся множеств для алгоритма Краскала.
class DSU
{
private:
    vector<int> parent; // родитель каждой вершины
    vector<int> rank;   // приближённая высота дерева множества

public:
    // Изначально каждая вершина образует отдельное множество.
    explicit DSU(int n) : parent(n), rank(n, 0)
    {
        for (int i = 0; i < n; ++i)
            parent[i] = i;
    }

    int find(int v)
    {
        // Сжатие пути ускоряет последующие поиски представителя множества.
        if (parent[v] != v)
            parent[v] = find(parent[v]); // сразу связать вершину с корнем
        return parent[v];
    }

    bool unite(int a, int b)
    {
        a = find(a); // найти множество первой вершины
        b = find(b); // найти множество второй вершины
        if (a == b)  // вершины уже связаны, новое ребро создало бы цикл
            return false;
        // Подвесить дерево меньшего ранга к дереву большего ранга.
        if (rank[a] < rank[b])
            swap(a, b);
        parent[b] = a; // объединить два множества
        if (rank[a] == rank[b])
            ++rank[a]; // увеличить ранг при равных высотах
        return true;   // множества успешно объединены
    }
};

// Отсортировать рёбра и выбрать те, которые соединяют разные компоненты.
pair<int, vector<Edge>> kruskal(int vertexCount, vector<Edge> edges)
{
    // Краскал рассматривает рёбра от самого лёгкого к самому тяжёлому.
    sort(edges.begin(), edges.end(),
         [](const Edge& a, const Edge& b)
         { return a.weight < b.weight; });
    DSU dsu(vertexCount);
    vector<Edge> result; // выбранные рёбра MST
    int total = 0;        // суммарная стоимость дерева
    for (const Edge& edge : edges)
    {
        if (dsu.unite(edge.u, edge.v)) // добавляем ребро, если цикла не будет
        {
            result.push_back(edge); // сохранить ребро в порядке выбора
            total += edge.weight;   // учесть его вес
            if (static_cast<int>(result.size()) == vertexCount - 1)
                break; // остовное дерево уже построено
        }
    }
    // Недостаточное число рёбер означает, что граф не связный.
    if (static_cast<int>(result.size()) != vertexCount - 1)
        total = -1;
    return {total, result};
}

// Вывести выбранные рёбра и их веса.
void printEdges(const vector<Edge>& edges)
{
    for (const Edge& edge : edges)
        cout << edge.u << "-" << edge.v << " (" << edge.weight << ")" << endl;
}

int main()
{
    // Часть 3. Подготовить сеть городов и решить задачу о прокладке дорог.
    const int n = 6;
    // Номера вершин соответствуют городам A, B, C, D, E и F.
    vector<Edge> edges = {
        {0, 1, 4}, {0, 2, 3}, {1, 2, 2},
        {1, 3, 2}, {2, 4, 3}, {3, 4, 5}, {4, 5, 5}
    };
    vector<string> cities = {"A", "B", "C", "D", "E", "F"};

    // Часть 1. Построить MST алгоритмом Прима с приоритетной очередью.
    Prim prim(n);
    for (const Edge& edge : edges)
        prim.addEdge(edge.u, edge.v, edge.weight);

    auto primResult = prim.run(); // запускаем построение остова
    cout << "Алгоритм Прима" << endl;
    if (primResult.first >= 0)
    {
        cout << "Минимальная стоимость: " << primResult.first << endl;
        cout << "Рёбра в порядке добавления:" << endl;
        printEdges(primResult.second);
    }
    else
        cout << "Граф не связный." << endl; // единого остовного дерева нет

    // Часть 2. Построить MST алгоритмом Краскала с использованием DSU.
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

    // Дополнительное сравнение времени на связных случайных графах.
    cout << "\nСравнение времени на случайных графах" << endl;
    cout << setw(8) << "V" << setw(15) << "Прим (мкс)"
         << setw(15) << "Краскал (мкс)" << endl;
    for (int vertices : {100, 500, 1000})
    {
        vector<Edge> randomEdges;
        Prim randomPrim(vertices);
        mt19937 engine(vertices); // фиксируем генератор для повторяемых запусков
        uniform_int_distribution<int> weights(1, 1000); // случайные веса рёбер
        // Цепочка гарантирует связность тестового графа.
        for (int u = 0; u < vertices - 1; ++u)
        {
            int w = weights(engine);
            randomPrim.addEdge(u, u + 1, w);
            randomEdges.push_back({u, u + 1, w});
        }
        // Добавляем дополнительные случайные рёбра.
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
        auto startPrim = steady_clock::now(); // начало замера Прима
        randomPrim.run();
        auto finishPrim = steady_clock::now(); // конец замера Прима
        auto startKruskal = steady_clock::now(); // начало замера Краскала
        kruskal(vertices, randomEdges);
        auto finishKruskal = steady_clock::now(); // конец замера Краскала
        cout << setw(8) << vertices
             << setw(15) << duration_cast<microseconds>(finishPrim - startPrim).count()
             << setw(15) << duration_cast<microseconds>(finishKruskal - startKruskal).count()
             << endl;
    }
    return 0;
}
```
