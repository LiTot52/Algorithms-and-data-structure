# Лабораторная работа №15
# Тема: Алгоритм Кнута-Морриса-Пратта. STL

**Студент:** Геграев Ислам Русланович
**Группа:** ПИЖ-б-о-25-2
**Вариант:** 2
**Уровень:** продвинутый
**Технологии:** C++

## Содержание

- [Лабораторная работа №15](#лабораторная-работа-15)
- [Тема: Алгоритм Кнута-Морриса-Пратта. STL](#тема-алгоритм-кнута-морриса-пратта-stl)
  - [Содержание](#содержание)
  - [Цель работы](#цель-работы)
  - [Теоретическое обоснование](#теоретическое-обоснование)
  - [Выполнение индивидуального задания](#выполнение-индивидуального-задания)
  - [Вывод](#вывод)
  - [Ответы на контрольные вопросы](#ответы-на-контрольные-вопросы)

## Цель работы

Реализовать префикс-функцию и поиск первого вхождения образца алгоритмом КМП, а также выполнить обработку массива средствами STL для удаления дубликатов.

## Теоретическое обоснование

Префикс-функция на позиции `i` хранит длину наибольшего собственного префикса образца, совпадающего с его суффиксом. При несовпадении в КМП индекс в образце возвращается по этой функции, поэтому символы не просматриваются повторно.

Алгоритмы STL позволяют применять сортировку и удаление повторяющихся элементов к стандартным контейнерам. Для удаления дубликатов сначала выполняется сортировка, затем используется `unique` и `erase`.

## Выполнение индивидуального задания

Вариант 2 реализован в `main.cpp`:

1. Реализовано построение префикс-функции.
2. Реализован поиск всех вхождений КМП.
3. Поиск первого вхождения возвращает начальную позицию образца.
4. Текст вводится с клавиатуры или читается из указанного файла.
5. Для STL-задания использованы `vector`, `sort`, `unique` и `erase`.
6. Вектор отсортирован, а повторяющиеся элементы удалены.

## ???????? ???

```cpp
// Лабораторная работа №15. Алгоритм Кнута-Морриса-Пратта и STL.
// Программа строит префикс-функцию, ищет образец в тексте и
// удаляет дубликаты из массива средствами стандартной библиотеки.

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;

// Часть 1. Построить префикс-функцию для образца.
vector<int> prefixFunction(const string& pattern)
{
    // prefix[i] — длина наибольшего собственного префикса,
    // который одновременно является суффиксом pattern[0..i].
    vector<int> prefix(pattern.size(), 0);
    for (size_t i = 1; i < pattern.size(); ++i)
    {
        int j = prefix[i - 1]; // длина совпадения на предыдущей позиции
        // При несовпадении перейти к более короткому возможному совпадению.
        while (j > 0 && pattern[i] != pattern[j])
            j = prefix[j - 1];
        if (pattern[i] == pattern[j])
            ++j; // совпадение продолжается на один символ
        prefix[i] = j; // сохранить длину совпадения
    }
    return prefix;
}

// Поиск КМП возвращает позиции всех найденных вхождений.
vector<int> kmpSearch(const string& text, const string& pattern)
{
    vector<int> positions;
    if (pattern.empty())
        return positions; // пустой образец не рассматриваем как найденное вхождение
    vector<int> prefix = prefixFunction(pattern); // заранее вычислить переходы образца
    int j = 0; // позиция в образце
    for (size_t i = 0; i < text.size(); ++i)
    {
        // Использовать префикс-функцию вместо возврата к уже прочитанному тексту.
        while (j > 0 && text[i] != pattern[j])
            j = prefix[j - 1];
        if (text[i] == pattern[j])
            ++j; // текущий символ текста совпал с образцом
        if (j == static_cast<int>(pattern.size()))
        {
            positions.push_back(static_cast<int>(i) - j + 1); // записать начало вхождения
            j = prefix[j - 1]; // продолжить поиск возможных перекрывающихся вхождений
        }
    }
    return positions;
}

// Вернуть индекс первого совпадения или -1, если его нет.
int firstKmpOccurrence(const string& text, const string& pattern)
{
    vector<int> positions = kmpSearch(text, pattern);
    return positions.empty() ? -1 : positions[0];
}

// Часть 2. Отсортировать массив и удалить соседние повторяющиеся значения.
vector<int> removeDuplicates(vector<int> values)
{
    sort(values.begin(), values.end()); // одинаковые значения окажутся рядом
    values.erase(unique(values.begin(), values.end()), values.end()); // убрать дубликаты
    return values;
}

int main()
{
    // Часть 1. Считать текст и образец, затем найти первое вхождение КМП.
    cout << "=== Алгоритм КМП ===" << endl;
    cout << "Выберите источник текста (1 - клавиатура, 2 - файл): ";
    int sourceChoice;
    cin >> sourceChoice;
    cin.ignore(); // убрать перевод строки перед чтением текста

    string text;
    if (sourceChoice == 2)
    {
        cout << "Введите имя файла: ";
        string fileName;
        getline(cin, fileName);
        ifstream input(fileName); // открыть файл с текстом
        if (!input)
        {
            cout << "Не удалось открыть файл." << endl;
            return 0;
        }
        getline(input, text, '\0'); // прочитать файл полностью
    }
    else
    {
        cout << "Введите текст: ";
        getline(cin, text);
    }

    cout << "Введите образец: ";
    string pattern;
    getline(cin, pattern);

    vector<int> prefix = prefixFunction(pattern); // вывести таблицу префикс-функции
    cout << "Префикс-функция образца:";
    for (int value : prefix)
        cout << ' ' << value;
    cout << endl;

    vector<int> positions = kmpSearch(text, pattern); // найти позиции образца
    if (positions.empty())
        cout << "Вхождений образца нет." << endl;
    else
    {
        cout << "Все позиции вхождений:";
        for (int position : positions)
            cout << ' ' << position;
        cout << "\nПервое вхождение: " << firstKmpOccurrence(text, pattern) << endl;
    }

    // Часть 2. Удалить дубликаты из массива с помощью vector, sort и unique.
    cout << "\n=== STL: удаление дубликатов ===" << endl;
    cout << "Введите количество элементов массива: ";
    int count;
    if (!(cin >> count) || count < 0)
        return 0;
    vector<int> values(count); // исходный массив
    cout << "Введите элементы массива:" << endl;
    for (int& value : values)
        cin >> value;

    vector<int> uniqueValues = removeDuplicates(values); // отсортированный массив без повторов
    cout << "Массив без дубликатов:";
    for (int value : uniqueValues)
        cout << ' ' << value;
    cout << endl;
    return 0;
}
```
