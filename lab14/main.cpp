// Лабораторная работа №14. Динамическое программирование.
// Программа решает задачу о рюкзаке с восстановлением выбранных предметов
// и находит LCS двух строк с восстановлением подпоследовательности.

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

struct Item
{
    int weight;
    int value;
};

pair<int, vector<int>> knapsack2D(const vector<Item>& items, int capacity)
{
    // Задание 1. Заполнить двумерную таблицу значений рюкзака 0/1.
    int n = static_cast<int>(items.size());
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    // dp[i][w] - максимум для первых i предметов при вместимости w.
    for (int i = 1; i <= n; ++i)
        for (int w = 0; w <= capacity; ++w)
        {
            dp[i][w] = dp[i - 1][w];
            if (items[i - 1].weight <= w)
                dp[i][w] = max(dp[i][w],
                    dp[i - 1][w - items[i - 1].weight] + items[i - 1].value);
        }

    // Восстановить выбранные предметы обратным проходом по таблице.
    vector<int> chosen;
    int w = capacity;
    for (int i = n; i >= 1; --i)
        if (dp[i][w] != dp[i - 1][w])
        {
            chosen.push_back(i - 1);
            w -= items[i - 1].weight;
        }
    reverse(chosen.begin(), chosen.end());
    return {dp[n][capacity], chosen};
}

pair<int, string> lcs(const string& first, const string& second)
{
    // Задание 2. Заполнить таблицу длин LCS для префиксов строк.
    int n = static_cast<int>(first.size());
    int m = static_cast<int>(second.size());
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            if (first[i - 1] == second[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }

    // Восстановить саму подпоследовательность, двигаясь от конца таблицы.
    string result;
    int i = n;
    int j = m;
    while (i > 0 && j > 0)
    {
        if (first[i - 1] == second[j - 1])
        {
            result.push_back(first[i - 1]);
            --i;
            --j;
        }
        else if (dp[i - 1][j] > dp[i][j - 1])
            --i;
        else
            --j;
    }
    reverse(result.begin(), result.end());
    return {dp[n][m], result};
}

int main()
{
    // Задание 1. Считать предметы и вместимость, вывести оптимальный набор.
    cout << "=== Задача о рюкзаке 0/1 ===" << endl;
    int itemCount;
    int capacity;
    cout << "Введите количество предметов: ";
    if (!(cin >> itemCount) || itemCount < 0)
        return 0;
    cout << "Введите вместимость рюкзака: ";
    if (!(cin >> capacity) || capacity < 0)
        return 0;

    vector<Item> items(itemCount);
    for (int i = 0; i < itemCount; ++i)
    {
        cout << "Предмет " << i + 1 << " (вес ценность): ";
        cin >> items[i].weight >> items[i].value;
    }

    auto knapsackResult = knapsack2D(items, capacity);
    cout << "Максимальная ценность: " << knapsackResult.first << endl;
    cout << "Выбранные предметы:";
    for (int index : knapsackResult.second)
        cout << ' ' << index + 1;
    cout << endl;

    // Задание 2. Считать две строки и вывести длину и саму LCS.
    cout << "\n=== Наибольшая общая подпоследовательность ===" << endl;
    cin.ignore();
    string first;
    string second;
    cout << "Введите первую строку: ";
    getline(cin, first);
    cout << "Введите вторую строку: ";
    getline(cin, second);

    auto lcsResult = lcs(first, second);
    cout << "Длина LCS: " << lcsResult.first << endl;
    cout << "LCS: " << lcsResult.second << endl;
    return 0;
}
