// Лабораторная работа №8. Двоичный поиск. Хеш-таблицы
// Вариант 2:
//   Часть 1 - рекурсивный двоичный поиск (int)
//   Часть 2 - хеш-таблица: линейное пробирование, ключ int, значение int
//   Часть 3 - сравнение: хеш-таблица (вариант 2) и итеративный двоичный поиск

#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
#include <iomanip>
using namespace std;
using namespace chrono;

// =====================================================================
// ЧАСТЬ 1. ДВОИЧНЫЙ ПОИСК
// =====================================================================

// Рекурсивный двоичный поиск. Массив ДОЛЖЕН быть отсортирован.
// Возвращает индекс элемента или -1, если элемента нет.
int binarySearchRecursive(const vector<int> &arr, int left, int right, int target)
{
	if (left > right)
		return -1;						 // интервал пуст - элемента нет
	int mid = left + (right - left) / 2; // середина без риска переполнения
	if (arr[mid] == target)
		return mid;		   // нашли
	if (arr[mid] < target) // искомое правее середины
		return binarySearchRecursive(arr, mid + 1, right, target);
	return binarySearchRecursive(arr, left, mid - 1, target); // иначе левее
}

// Удобная обёртка: не нужно каждый раз передавать границы
int binarySearchRecursive(const vector<int> &arr, int target)
{
	return binarySearchRecursive(arr, 0, (int)arr.size() - 1, target);
}

// Итеративный двоичный поиск (нужен для части 3)
int binarySearchIterative(const vector<int> &arr, int target)
{
	int left = 0, right = (int)arr.size() - 1;
	while (left <= right)
	{
		int mid = left + (right - left) / 2;
		if (arr[mid] == target)
			return mid;
		if (arr[mid] < target)
			left = mid + 1;
		else
			right = mid - 1;
	}
	return -1;
}

// =====================================================================
// ЧАСТЬ 2. ХЕШ-ТАБЛИЦА С ЛИНЕЙНЫМ ПРОБИРОВАНИЕМ (int -> int)
// =====================================================================

class HashTableLinear
{
private:
	// Три состояния ячейки. DELETED нужен, чтобы удаление не "ломало"
	// цепочку проб: поиск не должен останавливаться на удалённой ячейке.
	enum State
	{
		EMPTY,
		OCCUPIED,
		DELETED
	};

	struct Entry
	{
		int key = 0;
		int value = 0;
		State state = EMPTY;
	};

	vector<Entry> table;
	int capacity; // размер массива
	int count;	  // сколько элементов сейчас хранится

	// Хеш-функция: остаток от деления (с поддержкой отрицательных ключей)
	int hash(int key) const
	{
		return ((key % capacity) + capacity) % capacity;
	}

public:
	explicit HashTableLinear(int cap = 11) : table(cap), capacity(cap), count(0) {}

	// Вставка. Если ключ уже есть - обновляем значение.
	// Возвращает false, если таблица заполнена.
	bool insert(int key, int value)
	{
		int index = hash(key);
		int firstDeleted = -1; // первая встреченная "удалённая" ячейка

		for (int i = 0; i < capacity; i++)
		{
			int pos = (index + i) % capacity; // линейное пробирование
			Entry &e = table[pos];

			if (e.state == OCCUPIED)
			{
				if (e.key == key)
				{ // ключ уже есть
					e.value = value;
					return true;
				}
			}
			else if (e.state == DELETED)
			{
				if (firstDeleted == -1)
					firstDeleted = pos;
			}
			else
			{ // EMPTY - дальше ключа точно нет
				int target = (firstDeleted != -1) ? firstDeleted : pos;
				table[target] = {key, value, OCCUPIED};
				count++;
				return true;
			}
		}
		// Прошли весь круг без EMPTY. Если была удалённая ячейка - используем её.
		if (firstDeleted != -1)
		{
			table[firstDeleted] = {key, value, OCCUPIED};
			count++;
			return true;
		}
		return false; // таблица полностью заполнена
	}

	// Поиск. Если найден - записывает значение в result и возвращает true.
	bool find(int key, int &result) const
	{
		int index = hash(key);
		for (int i = 0; i < capacity; i++)
		{
			const Entry &e = table[(index + i) % capacity];
			if (e.state == EMPTY)
				return false; // пустая ячейка - ключа нет
			if (e.state == OCCUPIED && e.key == key)
			{
				result = e.value;
				return true;
			}
		}
		return false;
	}

	// Удаление: помечаем ячейку как DELETED
	bool remove(int key)
	{
		int index = hash(key);
		for (int i = 0; i < capacity; i++)
		{
			Entry &e = table[(index + i) % capacity];
			if (e.state == EMPTY)
				return false;
			if (e.state == OCCUPIED && e.key == key)
			{
				e.state = DELETED;
				count--;
				return true;
			}
		}
		return false;
	}

	int size() const { return count; }

	void print() const
	{
		for (int i = 0; i < capacity; i++)
		{
			cout << setw(2) << i << ": ";
			if (table[i].state == OCCUPIED)
				cout << "(" << table[i].key << ", " << table[i].value << ")";
			else if (table[i].state == DELETED)
				cout << "[удалено]";
			else
				cout << "-";
			cout << endl;
		}
	}
};

// =====================================================================
// ЧАСТЬ 3. СРАВНИТЕЛЬНЫЙ АНАЛИЗ
// =====================================================================

// Выравнивание текста с кириллицей (setw считает байты, а не символы)
string pad(const string &text, int width)
{
	int len = 0;
	for (unsigned char c : text)
		if ((c & 0xC0) != 0x80)
			len++; // считаем только начала UTF-8 символов
	return string(max(0, width - len), ' ') + text;
}

// Ближайшее простое число >= n (простой размер таблицы даёт меньше коллизий)
int nextPrime(int n)
{
	auto isPrime = [](int x)
	{
		if (x < 2)
			return false;
		for (int d = 2; d * d <= x; d++)
			if (x % d == 0)
				return false;
		return true;
	};
	while (!isPrime(n))
		n++;
	return n;
}

void compare(int N, int queriesCount)
{
	mt19937 gen(12345);

	// N различных случайных ключей из диапазона [0, 3N)
	vector<int> pool(3 * N);
	for (int i = 0; i < 3 * N; i++)
		pool[i] = i;
	shuffle(pool.begin(), pool.end(), gen);
	vector<int> keys(pool.begin(), pool.begin() + N);

	// Отсортированный массив для двоичного поиска
	vector<int> sorted = keys;
	sort(sorted.begin(), sorted.end());

	// Хеш-таблица
	HashTableLinear ht(nextPrime(N * 2)); // коэффициент загрузки около 0.5
	for (int k : keys)
		ht.insert(k, k * 2);

	// Одинаковые запросы для обоих методов (часть найдётся, часть - нет)
	uniform_int_distribution<int> dist(0, 3 * N - 1);
	vector<int> queries(queriesCount);
	for (int &q : queries)
		q = dist(gen);

	// Каждое измерение повторяем и берём лучшее время: так меньше шума
	// от прогрева кэша и других процессов.
	const int REPEATS = 5;
	long long foundBinary = 0, foundHash = 0; // чтобы компилятор не выбросил циклы
	long long binaryTime = -1, hashTime = -1;

	for (int r = 0; r < REPEATS; r++)
	{
		foundBinary = 0;
		auto start = high_resolution_clock::now();
		for (int q : queries)
			if (binarySearchIterative(sorted, q) != -1)
				foundBinary++;
		auto end = high_resolution_clock::now();
		long long t = duration_cast<microseconds>(end - start).count();
		if (binaryTime < 0 || t < binaryTime)
			binaryTime = t;
	}

	for (int r = 0; r < REPEATS; r++)
	{
		foundHash = 0;
		int tmp;
		auto start = high_resolution_clock::now();
		for (int q : queries)
			if (ht.find(q, tmp))
				foundHash++;
		auto end = high_resolution_clock::now();
		long long t = duration_cast<microseconds>(end - start).count();
		if (hashTime < 0 || t < hashTime)
			hashTime = t;
	}

	cout << setw(8) << N
		 << setw(18) << binaryTime
		 << setw(18) << hashTime
		 << pad(foundBinary == foundHash ? "совпадают" : "ОШИБКА", 14)
		 << endl;
}

// =====================================================================
// ДЕМОНСТРАЦИЯ
// =====================================================================

int main()
{
	// ---- Часть 1: рекурсивный двоичный поиск ----
	cout << "=== Часть 1. Рекурсивный двоичный поиск ===" << endl;
	vector<int> arr = {1, 3, 5, 7, 9, 11, 13};
	for (int target : {7, 1, 13, 4, 100})
	{
		int idx = binarySearchRecursive(arr, target);
		cout << "Поиск " << setw(3) << target << ": "
			 << (idx != -1 ? "индекс " + to_string(idx) : "не найден") << endl;
	}
	// Граничные случаи
	vector<int> empty;
	cout << "Пустой массив, поиск 5: "
		 << (binarySearchRecursive(empty, 5) == -1 ? "не найден" : "найден") << endl;
	vector<int> single = {42};
	cout << "Массив из одного элемента, поиск 42: индекс "
		 << binarySearchRecursive(single, 42) << endl;

	// ---- Часть 2: хеш-таблица ----
	cout << "\n=== Часть 2. Хеш-таблица (линейное пробирование) ===" << endl;
	HashTableLinear ht(7);
	ht.insert(10, 100);
	ht.insert(17, 170); // 10 % 7 == 17 % 7 == 3 -> коллизия
	ht.insert(24, 240); // ещё одна коллизия
	ht.insert(5, 50);
	ht.print();

	int value;
	cout << "\nНайти 17: " << (ht.find(17, value) ? "значение " + to_string(value) : "нет") << endl;
	cout << "Найти 99: " << (ht.find(99, value) ? "значение " + to_string(value) : "нет") << endl;

	cout << "\nУдаляем 10 (середина цепочки коллизий):" << endl;
	ht.remove(10);
	ht.print();
	cout << "Ключ 24 всё ещё находится: " << (ht.find(24, value) ? "да" : "нет") << endl;
	cout << "Элементов в таблице: " << ht.size() << endl;

	// ---- Часть 3: сравнение ----
	cout << "\n=== Часть 3. Сравнение (100000 запросов, время в мкс) ===" << endl;
	cout << setw(8) << "N" << pad("Бинарный поиск", 18) << pad("Хеш-таблица", 18)
		 << pad("Результаты", 14) << endl;
	for (int N : {1000, 10000, 100000})
		compare(N, 100000);

	return 0;
}