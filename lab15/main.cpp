// Лабораторная работа №15. Алгоритм Кнута-Морриса-Пратта и STL.
// Программа строит префикс-функцию, ищет образец в тексте и
// удаляет дубликаты из массива средствами стандартной библиотеки.

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;

vector<int> prefixFunction(const string& pattern)
{
    // Для каждого символа вычислить длину совпадающих префикса и суффикса.
    vector<int> prefix(pattern.size(), 0);
    for (size_t i = 1; i < pattern.size(); ++i)
    {
        int j = prefix[i - 1];
        while (j > 0 && pattern[i] != pattern[j])
            j = prefix[j - 1];
        if (pattern[i] == pattern[j])
            ++j;
        prefix[i] = j;
    }
    return prefix;
}

vector<int> kmpSearch(const string& text, const string& pattern)
{
    // Использовать префикс-функцию, чтобы продолжать поиск без возврата в тексте.
    vector<int> positions;
    if (pattern.empty())
        return positions;
    vector<int> prefix = prefixFunction(pattern);
    int j = 0;
    for (size_t i = 0; i < text.size(); ++i)
    {
        while (j > 0 && text[i] != pattern[j])
            j = prefix[j - 1];
        if (text[i] == pattern[j])
            ++j;
        if (j == static_cast<int>(pattern.size()))
        {
            positions.push_back(static_cast<int>(i) - j + 1);
            j = prefix[j - 1];
        }
    }
    return positions;
}

int firstKmpOccurrence(const string& text, const string& pattern)
{
    vector<int> positions = kmpSearch(text, pattern);
    return positions.empty() ? -1 : positions[0];
}

vector<int> removeDuplicates(vector<int> values)
{
    // После сортировки unique оставляет по одному экземпляру каждого значения.
    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());
    return values;
}

int main()
{
    // Задание 1. Считать текст и образец, затем вывести первое вхождение КМП.
    cout << "=== Алгоритм КМП ===" << endl;
    cout << "Выберите источник текста (1 - клавиатура, 2 - файл): ";
    int sourceChoice;
    cin >> sourceChoice;
    cin.ignore();

    string text;
    if (sourceChoice == 2)
    {
        cout << "Введите имя файла: ";
        string fileName;
        getline(cin, fileName);
        ifstream input(fileName);
        if (!input)
        {
            cout << "Не удалось открыть файл." << endl;
            return 0;
        }
        getline(input, text, '\0');
    }
    else
    {
        cout << "Введите текст: ";
        getline(cin, text);
    }

    cout << "Введите образец: ";
    string pattern;
    getline(cin, pattern);

    vector<int> prefix = prefixFunction(pattern);
    cout << "Префикс-функция образца:";
    for (int value : prefix)
        cout << ' ' << value;
    cout << endl;

    vector<int> positions = kmpSearch(text, pattern);
    if (positions.empty())
        cout << "Вхождений образца нет." << endl;
    else
    {
        cout << "Все позиции вхождений:";
        for (int position : positions)
            cout << ' ' << position;
        cout << "\nПервое вхождение: " << firstKmpOccurrence(text, pattern) << endl;
    }

    // Задание 2. Удалить дубликаты из массива с помощью vector, sort и unique.
    cout << "\n=== STL: удаление дубликатов ===" << endl;
    cout << "Введите количество элементов массива: ";
    int count;
    if (!(cin >> count) || count < 0)
        return 0;
    vector<int> values(count);
    cout << "Введите элементы массива:" << endl;
    for (int& value : values)
        cin >> value;

    vector<int> uniqueValues = removeDuplicates(values);
    cout << "Массив без дубликатов:";
    for (int value : uniqueValues)
        cout << ' ' << value;
    cout << endl;
    return 0;
}
