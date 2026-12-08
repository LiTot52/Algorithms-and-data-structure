// Лабораторная работа №11. Графы, DFS и BFS.
// Неориентированный граф без весов в матрице смежности.

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Класс графа: хранит матрицу смежности и умеет обходить граф
class Graph
{
private:
    int vertexCount;                // число вершин
    vector<vector<bool>> adjacency; // матрица смежности, true значит есть ребро

public:
    // Конструктор: создаёт граф без рёбер
    explicit Graph(int vertices) : vertexCount(vertices),
                                   adjacency(vertices, vector<bool>(vertices, false)) {}

    // Добавляет ребро между from и to
    bool addEdge(int from, int to)
    {
        if (from < 0 || from >= vertexCount || to < 0 || to >= vertexCount)
            return false;                                 // неверный номер вершины
        adjacency[from][to] = adjacency[to][from] = true; // ребро в обе стороны
        return true;
    }

    // Удаляет ребро между from и to
    bool removeEdge(int from, int to)
    {
        if (from < 0 || from >= vertexCount || to < 0 || to >= vertexCount)
            return false;                                  // неверный номер вершины
        adjacency[from][to] = adjacency[to][from] = false; // убираем в обе стороны
        return true;
    }

    // Выводит матрицу смежности
    void print() const
    {
        cout << "Матрица смежности:" << endl;
        for (int i = 0; i < vertexCount; ++i) // строки матрицы
        {
            for (int j = 0; j < vertexCount; ++j) // столбцы матрицы
                cout << adjacency[i][j] << ' ';
            cout << endl;
        }
    }

    // Обход в глубину из start, возвращает порядок вершин
    vector<int> dfsFrom(int start) const
    {
        vector<bool> visited(vertexCount, false); // отметки посещённых вершин
        vector<int> result;                       // порядок обхода
        dfsConst(start, visited, result);         // запускаем рекурсию
        return result;
    }

    // Рекурсивный шаг DFS
    void dfsConst(int start, vector<bool> &visited, vector<int> &result) const
    {
        visited[start] = true;   // отмечаем вершину
        result.push_back(start); // записываем в результат
        for (int to = 0; to < vertexCount; ++to)
            if (adjacency[start][to] && !visited[to]) // есть ребро и сосед новый
                dfsConst(to, visited, result);        // идём вглубь
    }

    // Обход в ширину из start, возвращает порядок вершин
    vector<int> bfsFrom(int start) const
    {
        vector<bool> visited(vertexCount, false); // отметки посещённых вершин
        vector<int> result;                       // порядок обхода
        queue<int> q;                             // очередь вершин
        visited[start] = true;                    // отмечаем старт
        q.push(start);                            // кладём старт в очередь
        while (!q.empty())                        // пока есть вершины
        {
            int v = q.front();   // берём первую вершину
            q.pop();             // убираем её из очереди
            result.push_back(v); // записываем в результат
            for (int to = 0; to < vertexCount; ++to)
                if (adjacency[v][to] && !visited[to]) // новый сосед
                {
                    visited[to] = true; // отмечаем сразу
                    q.push(to);         // кладём в очередь
                }
        }
        return result;
    }

    // Находит компоненты связности, каждая компонента это вектор вершин
    vector<vector<int>> connectedComponents() const
    {
        vector<bool> visited(vertexCount, false); // общие отметки посещения
        vector<vector<int>> components;           // список компонент
        for (int start = 0; start < vertexCount; ++start)
        {
            if (visited[start]) // вершина уже в какой-то компоненте
                continue;
            vector<int> component;               // новая компонента
            dfsConst(start, visited, component); // собираем её обходом
            components.push_back(component);     // сохраняем компоненту
        }
        return components;
    }

    // Кратчайший путь от start до finish по числу рёбер
    bool shortestPath(int start, int finish, vector<int> &path) const
    {
        vector<bool> visited(vertexCount, false); // отметки посещённых вершин
        vector<int> previous(vertexCount, -1);    // откуда пришли в вершину
        queue<int> q;                             // очередь для BFS
        visited[start] = true;
        q.push(start);
        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            if (v == finish) // дошли до цели
                break;
            for (int to = 0; to < vertexCount; ++to)
                if (adjacency[v][to] && !visited[to])
                {
                    visited[to] = true;
                    previous[to] = v; // запоминаем предыдущую вершину
                    q.push(to);
                }
        }
        if (!visited[finish]) // цель недостижима
            return false;
        for (int v = finish; v != -1; v = previous[v]) // идём от конца к началу
            path.push_back(v);
        for (size_t i = 0, j = path.size(); i < j / 2; ++i) // разворачиваем путь
            swap(path[i], path[j - i - 1]);
        return true;
    }
};

// Выводит заголовок и вершины через пробел
void printVertices(const string &title, const vector<int> &vertices)
{
    cout << title;
    for (int v : vertices)
        cout << v << ' ';
    cout << endl;
}

int main()
{
    // Создаём граф из 7 вершин и добавляем рёбра
    Graph graph(7);
    graph.addEdge(0, 1);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);
    graph.addEdge(0, 5);
    graph.addEdge(5, 4);
    graph.addEdge(4, 6);
    graph.addEdge(4, 3);
    graph.print(); // показываем матрицу

    // Обходы из вершины 0
    int start = 0;
    printVertices("\nDFS из вершины 0: ", graph.dfsFrom(start));
    printVertices("BFS из вершины 0: ", graph.bfsFrom(start));

    // Компоненты связности
    cout << "\nКомпоненты связности:" << endl;
    int number = 1; // номер компоненты
    for (const vector<int> &component : graph.connectedComponents())
    {
        cout << number++ << ": ";
        for (int v : component)
            cout << v << ' ';
        cout << endl;
    }

    // Кратчайший путь из 1 в 6
    vector<int> path; // сюда запишется путь
    if (graph.shortestPath(1, 6, path))
    {
        cout << "\nКратчайший путь 1 -> 6: ";
        for (size_t i = 0; i < path.size(); ++i)
        {
            if (i)
                cout << " -> "; // стрелка между вершинами
            cout << path[i];
        }
        cout << endl;
    }

    // Удаляем ребро и ищем путь снова
    graph.removeEdge(4, 3);
    cout << "\nПосле удаления ребра (4, 3) кратчайший путь 1 -> 6: ";
    path.clear(); // очищаем старый путь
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