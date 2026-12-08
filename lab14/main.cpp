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
    int weight; // вес предмета
    int value;  // ценность предмета
};

// Часть 1. Решить задачу о рюкзаке методом двумерной таблицы.
pair<int, vector<int>> knapsack2D(const vector<Item>& items, int capacity)
{
    int n = static_cast<int>(items.size());
    // Строка i рассматривает первые i предметов, столбец w задаёт вместимость.
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    // Сначала не брать предмет, затем проверить, помещается ли его ценность.
    for (int i = 1; i <= n; ++i)
        for (int w = 0; w <= capacity; ++w)
        {
            dp[i][w] = dp[i - 1][w]; // решение без текущего предмета
            if (items[i - 1].weight <= w)
                dp[i][w] = max(dp[i][w],
                    dp[i - 1][w - items[i - 1].weight] + items[i - 1].value);
        }

    // Идти по таблице назад и добавить предмет, если значение изменилось.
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

// Часть 2. Найти длину LCS и восстановить общую подпоследовательность.
pair<int, string> lcs(const string& first, const string& second)
{
    int n = static_cast<int>(first.size());
    int m = static_cast<int>(second.size());
    // dp[i][j] хранит длину LCS первых i и j символов строк.
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            if (first[i - 1] == second[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1; // совпавший символ добавлен
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]); // лучший из двух префиксов
        }

    // Восстановить подпоследовательность, двигаясь от конца таблицы.
    string result;
    int i = n;
    int j = m;
    while (i > 0 && j > 0)
    {
        if (first[i - 1] == second[j - 1])
        {
            result.push_back(first[i - 1]); // символ входит в LCS
            --i;
            --j;
        }
        else if (dp[i - 1][j] > dp[i][j - 1])
            --i; // перейти к предыдущему символу первой строки
        else
            --j; // перейти к предыдущему символу второй строки
    }
    reverse(result.begin(), result.end()); // восстановление шло с конца
    return {dp[n][m], result};
}

int main()
{
    // Часть 1. Считать данные предметов и вывести выбранный набор.
    cout << "=== Задача о рюкзаке 0/1 ===" << endl;
    int itemCount;
    int capacity;
    cout << "Введите количество предметов: ";
    if (!(cin >> itemCount) || itemCount < 0) // проверяем количество предметов
        return 0;
    cout << "Введите вместимость рюкзака: ";
    if (!(cin >> capacity) || capacity < 0) // вместимость не может быть отрицательной
        return 0;

    vector<Item> items(itemCount);
    for (int i = 0; i < itemCount; ++i)
    {
        cout << "Предмет " << i + 1 << " (вес ценность): ";
        // Для каждого предмета вводим вес и ценность.
        cin >> items[i].weight >> items[i].value;
    }

    auto knapsackResult = knapsack2D(items, capacity); // вычислить оптимальный набор
    cout << "Максимальная ценность: " << knapsackResult.first << endl;
    cout << "Выбранные предметы:";
    for (int index : knapsackResult.second)
        cout << ' ' << index + 1;
    cout << endl;

    // Часть 2. Считать две строки и вывести длину и саму LCS.
    cout << "\n=== Наибольшая общая подпоследовательность ===" << endl;
    cin.ignore(); // убрать перевод строки после предыдущего числового ввода
    string first;
    string second;
    cout << "Введите первую строку: ";
    getline(cin, first);
    cout << "Введите вторую строку: ";
    getline(cin, second);

    auto lcsResult = lcs(first, second); // вычислить подпоследовательность
    cout << "Длина LCS: " << lcsResult.first << endl;
    cout << "LCS: " << lcsResult.second << endl;
    return 0;
}
