# Лабораторная работа №11
# Тема: Представление графов. DFS и BFS

**Студент:** Геграев Ислам Русланович
**Группа:** ПИЖ-б-о-25-2
**Вариант:** 2
**Уровень:** продвинутый
**Технологии:** C++

## Содержание

- [Лабораторная работа №11](#лабораторная-работа-11)
- [Тема: Представление графов. DFS и BFS](#тема-представление-графов-dfs-и-bfs)
  - [Содержание](#содержание)
  - [Цель работы](#цель-работы)
  - [Теоретическое обоснование](#теоретическое-обоснование)
  - [Выполнение индивидуального задания](#выполнение-индивидуального-задания)
  - [Вывод](#вывод)
  - [Ответы на контрольные вопросы](#ответы-на-контрольные-вопросы)

## Цель работы

Изучить представление неориентированного графа без весов с помощью матрицы смежности, реализовать обходы DFS и BFS и применить их для поиска достижимых вершин, компонент связности и кратчайшего пути.

## Теоретическое обоснование

Матрица смежности графа с `n` вершинами — это таблица `n x n`, в которой единица означает наличие ребра, а ноль — его отсутствие. Для неориентированного графа матрица является симметричной.

DFS выполняет обход с возвратом и обычно реализуется рекурсивно. BFS использует очередь и сначала посещает вершины ближайшего уровня. В невзвешенном графе BFS находит кратчайший путь по количеству рёбер.

## Выполнение индивидуального задания

Вариант 2 реализован в `main.cpp`:

1. Граф хранится в матрице смежности.
2. Реализованы добавление и удаление ребра неориентированного графа.
3. Реализованы рекурсивный DFS и BFS.
4. Для заданной начальной вершины выводятся вершины, достижимые обоими обходами.
5. Реализован поиск компонент связности.
6. Поиск кратчайшего пути выполнен алгоритмом BFS.

Класс `Graph` создаёт граф с заданным числом вершин, печатает матрицу смежности и выполняет все требуемые операции.


```cpp
// Лабораторная работа №11. Представление графов. DFS и BFS.
// Программа хранит неориентированный граф без весов в матрице смежности,
// выполняет DFS и BFS и находит достижимые вершины и кратчайший путь.

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph
{
private:
    int vertexCount;
    vector<vector<bool>> adjacency;

public:
    explicit Graph(int vertices) : vertexCount(vertices),
        adjacency(vertices, vector<bool>(vertices, false)) {}

    // Задание 1. Добавить ребро в матрицу неориентированного графа.
    bool addEdge(int from, int to)
    {
        if (from < 0 || from >= vertexCount || to < 0 || to >= vertexCount)
            return false;
        adjacency[from][to] = adjacency[to][from] = true;
        return true;
    }

    // Удалить ребро симметрично в обеих ячейках матрицы.
    bool removeEdge(int from, int to)
    {
        if (from < 0 || from >= vertexCount || to < 0 || to >= vertexCount)
            return false;
        adjacency[from][to] = adjacency[to][from] = false;
        return true;
    }

    // Вывести матрицу смежности графа.
    void print() const
    {
        cout << "Матрица смежности:" << endl;
        for (int i = 0; i < vertexCount; ++i)
        {
            for (int j = 0; j < vertexCount; ++j)
                cout << adjacency[i][j] << ' ';
            cout << endl;
        }
    }

    // Задание 2. Рекурсивный DFS собирает все достижимые вершины.
    vector<int> dfsFrom(int start) const
    {
        vector<bool> visited(vertexCount, false);
        vector<int> result;
        dfsConst(start, visited, result);
        return result;
    }

    // Отмечать вершину до перехода к её непосещённым соседям.
    void dfsConst(int start, vector<bool>& visited, vector<int>& result) const
    {
        visited[start] = true;
        result.push_back(start);
        for (int to = 0; to < vertexCount; ++to)
            if (adjacency[start][to] && !visited[to])
                dfsConst(to, visited, result);
    }

    // Задание 2. BFS обходит достижимые вершины при помощи очереди.
    vector<int> bfsFrom(int start) const
    {
        vector<bool> visited(vertexCount, false);
        vector<int> result;
        queue<int> q;
        visited[start] = true;
        q.push(start);
        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            result.push_back(v);
            for (int to = 0; to < vertexCount; ++to)
                if (adjacency[v][to] && !visited[to])
                {
                    visited[to] = true;
                    q.push(to);
                }
        }
        return result;
    }

    // Найти компоненты связности запуском DFS из каждой непосещённой вершины.
    vector<vector<int>> connectedComponents() const
    {
        vector<bool> visited(vertexCount, false);
        vector<vector<int>> components;
        for (int start = 0; start < vertexCount; ++start)
        {
            if (visited[start])
                continue;
            vector<int> component;
            dfsConst(start, visited, component);
            components.push_back(component);
        }
        return components;
    }

    // Задание 3. BFS находит кратчайший путь и сохраняет предшественников.
    bool shortestPath(int start, int finish, vector<int>& path) const
    {
        vector<bool> visited(vertexCount, false);
        vector<int> previous(vertexCount, -1);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            if (v == finish)
                break;
            for (int to = 0; to < vertexCount; ++to)
                if (adjacency[v][to] && !visited[to])
                {
                    visited[to] = true;
                    previous[to] = v;
                    q.push(to);
                }
        }
        if (!visited[finish])
            return false;
        for (int v = finish; v != -1; v = previous[v])
            path.push_back(v);
        for (size_t i = 0, j = path.size(); i < j / 2; ++i)
            swap(path[i], path[j - i - 1]);
        return true;
    }
};

void printVertices(const string& title, const vector<int>& vertices)
{
    cout << title;
    for (int v : vertices)
        cout << v << ' ';
    cout << endl;
}

int main()
{
    // Задание 1. Создать тестовый граф и показать его матрицу смежности.
    // Пример графа: 0-1-2-3, 0-5-4-6 и 4-3.
    Graph graph(7);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(0, 5);
    graph.addEdge(5, 4);
    graph.addEdge(4, 6);
    graph.addEdge(4, 3);
    graph.print();

    // Задание 2. Вывести вершины, достижимые из начальной вершины.
    int start = 0;
    printVertices("\nDFS из вершины 0: ", graph.dfsFrom(start));
    printVertices("BFS из вершины 0: ", graph.bfsFrom(start));

    // Задание 3. Показать компоненты связности и кратчайший путь BFS.
    cout << "\nКомпоненты связности:" << endl;
    int number = 1;
    for (const vector<int>& component : graph.connectedComponents())
    {
        cout << number++ << ": ";
        for (int v : component)
            cout << v << ' ';
        cout << endl;
    }

    vector<int> path;
    if (graph.shortestPath(1, 6, path))
    {
        cout << "\nКратчайший путь 1 -> 6: ";
        for (size_t i = 0; i < path.size(); ++i)
        {
            if (i)
                cout << " -> ";
            cout << path[i];
        }
        cout << endl;
    }

    graph.removeEdge(4, 3);
    cout << "\nПосле удаления ребра (4, 3) кратчайший путь 1 -> 6: ";
    path.clear();
    if (graph.shortestPath(1, 6, path))
    {
        for (size_t i = 0; i < path.size(); ++i)
        {
            if (i)
                cout << " -> ";
            cout << path[i];
        }
    }
    else
        cout << "пути нет";
    cout << endl;
    return 0;
}
```

## Вывод

В ходе работы реализовано представление графа матрицей смежности и основные операции обхода. DFS применён для поиска компонент связности, а BFS — для поиска достижимых вершин и кратчайшего пути в невзвешенном графе.

## Ответы на контрольные вопросы

1. Граф состоит из вершин и рёбер, связывающих вершины.
2. В ориентированном графе ребро имеет направление, в неориентированном — нет.
3. Матрица смежности хранит наличие рёбер в таблице `V x V`. Она проста и обеспечивает быстрый поиск ребра, но требует `O(V²)` памяти.
4. Список смежности хранит соседей каждой вершины. Он экономнее для разреженных графов.
5. Матрица удобна для плотных графов и частой проверки ребра; список — для разреженных графов.
6. Проверка ребра в матрице занимает `O(1)`, в списке смежности — `O(degree(v))`.
7. Перебор соседей в матрице занимает `O(V)`, в списке — `O(degree(v))`.
8. DFS рекурсивно углубляется в соседние вершины до возврата.
9. DFS применяется для компонент связности, поиска циклов, мостов и топологической сортировки.
10. BFS обходит граф по уровням с помощью очереди.
11. BFS применяется для кратчайших путей, поиска расстояний и компонент связности в невзвешенном графе.
12. Рекурсивный DFS проще, итеративный использует явный стек и не ограничен глубиной рекурсии.
13. BFS проходит по числу рёбер от стартовой вершины по возрастанию расстояния, поэтому находит кратчайший путь.
14. Для каждой непосещённой вершины запускается DFS; посещённые вершины образуют компоненту связности.
15. При DFS нужно отслеживать серые и чёрные вершины или проверять переход в уже посещённую вершину с учётом родителя.
