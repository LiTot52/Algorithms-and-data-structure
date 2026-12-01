// Лабораторная работа №8. Двоичный поиск. Хеш-таблицы
// Вариант 2:
//   Часть 1 - рекурсивный двоичный поиск (int)
//   Часть 2 - хеш-таблица: линейное пробирование, ключ int, значение int
//   Часть 3 - сравнение: хеш-таблица и итеративный двоичный поиск

#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
#include <iomanip>
using namespace std;
using namespace chrono;

// ЧАСТЬ 1. ДВОИЧНЫЙ ПОИСК

int binarySearchRecursive(const vector<int> &arr, int left, int right, int target)
{
	if (left > right) // Элемент не найден
		return -1;
	int mid = left + (right - left) / 2; // Избегаем переполнения
	if (arr[mid] == target)
		return mid;
	if (arr[mid] < target)										   // Если элемент меньше целевого, ищем в правой части
		return binarySearchRecursive(arr, mid + 1, right, target); // Если элемент больше целевого, ищем в левой части
	return binarySearchRecursive(arr, left, mid - 1, target);
}

// Вспомогательная функция для вызова рекурсивного поиска
int binarySearchRecursive(const vector<int> &arr, int target)
{
	return binarySearchRecursive(arr, 0, (int)arr.size() - 1, target); //  Поиск с границ всего массива
}

// Итеративный двоичный поиск
int binarySearchIterative(const vector<int> &arr, int target)
{
	int left = 0, right = (int)arr.size() - 1; //  Поиск с границ всего массива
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

// ЧАСТЬ 2. ХЕШ-ТАБЛИЦА С ЛИНЕЙНЫМ ПРОБИРОВАНИЕМ

class HashTableLinear
{
private:
	// Состояние ячейки хеш-таблицы
	enum State
	{
		EMPTY,	  // Пустая ячейка
		OCCUPIED, // Занятая ячейка
		DELETED	  // Удалённая ячейка
	};

	// Структура для хранения пары ключ-значение и состояния ячейки
	struct Entry
	{
		int key = 0;		 // Ключ
		int value = 0;		 // Значение
		State state = EMPTY; // Состояние ячейки
	};

	vector<Entry> table; // Вектор для хранения ячеек хеш-таблицы
	int capacity;
	int count;

	// Хеш-функция: остаток от деления
	int hash(int key) const
	{
		return ((key % capacity) + capacity) % capacity;
	}

public:
	explicit HashTableLinear(int cap = 11) : table(cap), capacity(cap), count(0) {}

	// Вставка пары ключ-значение. Если ключ уже существует, обновляем значение.
	bool insert(int key, int value)
	{
		int index = hash(key);
		int firstDeleted = -1;

		for (int i = 0; i < capacity; i++)
		{
			int pos = (index + i) % capacity;
			Entry &e = table[pos];

			if (e.state == OCCUPIED)
			{
				if (e.key == key)
				{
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
			{
				int target = (firstDeleted != -1) ? firstDeleted : pos;
				table[target] = {key, value, OCCUPIED};
				count++;
				return true;
			}
		}

		if (firstDeleted != -1)
		{
			table[firstDeleted] = {key, value, OCCUPIED};
			count++;
			return true;
		}
		return false;
	}

	// Поиск.
	bool find(int key, int &result) const
	{
		int index = hash(key);
		for (int i = 0; i < capacity; i++)
		{
			const Entry &e = table[(index + i) % capacity];
			if (e.state == EMPTY)
				return false;
			if (e.state == OCCUPIED && e.key == key)
			{
				result = e.value;
				return true;
			}
		}
		return false;
	}

	// Удаление ключа. Возвращает true, если ключ был найден и удалён.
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

	// Возвращает количество элементов в таблице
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

// ЧАСТЬ 3. СРАВНИТЕЛЬНЫЙ АНАЛИЗ

string pad(const string &text, int width)
{
	int len = 0;
	for (unsigned char c : text) // Подсчёт длины строки в символах
		if ((c & 0xC0) != 0x80)	 // Пропускаем байты продолжения
			len++;
	return string(max(0, width - len), ' ') + text; // Выравнивание по правому краю
}

// Функция для нахождения следующего простого числа
int nextPrime(int n)
{
	auto isPrime = [](int x) // Функция для проверки простого числа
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

	vector<int> pool(3 * N);
	for (int i = 0; i < 3 * N; i++)
		pool[i] = i;
	shuffle(pool.begin(), pool.end(), gen);
	vector<int> keys(pool.begin(), pool.begin() + N);

	vector<int> sorted = keys;
	sort(sorted.begin(), sorted.end());

	// Хеш-таблица
	HashTableLinear ht(nextPrime(N * 2));
	for (int k : keys)
		ht.insert(k, k * 2);

	// Одинаковые запросы для обоих методов
	uniform_int_distribution<int> dist(0, 3 * N - 1);
	vector<int> queries(queriesCount);
	for (int &q : queries)
		q = dist(gen);

	const int REPEATS = 5;
	long long foundBinary = 0, foundHash = 0;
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

int main()
{
	// Часть 1: рекурсивный двоичный поиск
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

	//  Часть 2: хеш-таблица
	cout << "\n=== Часть 2. Хеш-таблица (линейное пробирование) ===" << endl;
	HashTableLinear ht(7);
	ht.insert(10, 100);
	ht.insert(17, 170);
	ht.insert(24, 240);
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

	// Часть 3: сравнение
	cout << "\n=== Часть 3. Сравнение (100000 запросов, время в мкс) ===" << endl;
	cout << setw(8) << "N" << pad("Бинарный поиск", 18) << pad("Хеш-таблица", 18)
		 << pad("Результаты", 14) << endl;
	for (int N : {1000, 10000, 100000})
		compare(N, 100000);

	return 0;
}