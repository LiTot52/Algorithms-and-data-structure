# Лабораторная работа №10
# Тема: AVL-дерево. Префиксное дерево (Trie)

## Содержание

- [Лабораторная работа №10](#лабораторная-работа-10)
- [Тема: AVL-дерево. Префиксное дерево (Trie)](#тема-avl-дерево-префиксное-дерево-trie)
	- [Содержание](#содержание)
	- [Цель работы](#цель-работы)
	- [Теоретическое обоснование](#теоретическое-обоснование)
	- [Постановка задачи](#постановка-задачи)
		- [main.cpp](#maincpp)
	- [Анализ сложности](#анализ-сложности)
	- [Вывод](#вывод)
	- [Ответы на контрольные вопросы](#ответы-на-контрольные-вопросы)
		- [AVL-дерево](#avl-дерево)
		- [Префиксное дерево (Trie)](#префиксное-дерево-trie)

## Цель работы

1. Реализовать самобалансирующееся AVL-дерево с операциями вставки, удаления и поиска.
2. Освоить механизмы балансировки: правый, левый, правый-левый и левый-правый повороты.
3. Изучить Trie для эффективного хранения и поиска строк.
4. Реализовать операции вставки, поиска и удаления в Trie.
5. Сравнить производительность AVL-дерева, BST и Trie для различных типов данных.

## Теоретическое обоснование

Обычное BST может выродиться в связный список при вставке элементов в отсортированном порядке; в таком случае поиск в примере методички требует `n` шагов (`O(n)`).

**AVL-дерево** - самобалансирующееся бинарное дерево поиска, для каждого узла которого разность высот левого и правого поддеревьев по модулю не превышает `1`. Фактор баланса вычисляется как высота левого поддерева минус высота правого.

| Фактор баланса | Состояние / действие |
| -------------- | -------------------- |
| `-1`, `0`, `1` | Норма, поворот не требуется |
| `2` | Левое поддерево выше; правый поворот |
| `-2` | Правое поддерево выше; левый поворот |

При дисбалансе методичка рассматривает правый и левый повороты, а также их комбинации: левый-правый и правый-левый.

**Trie (префиксное дерево)** предназначено для хранения строк и выполнения операций поиска, вставки и удаления. В приведённой структуре узла есть массив дочерних узлов и признак конца слова.

| Характеристика | BST | AVL | Trie |
| --------------- | --- | --- | ---- |
| Поиск, средний случай | `O(log n)` | `O(log n)` | `O(L)` |
| Вставка, средний случай | `O(log n)` | `O(log n)` | `O(L)` |
| Удаление, средний случай | `O(log n)` | `O(log n)` | `O(L)` |
| Худший случай | `O(n)` | `O(log n)` | `O(L)` |
| Память | `O(n)` | `O(n)` | `O(алфавит × длина)` |

Здесь `L` - длина строки. В методичке также отмечены быстрые строковые операции и возможность автодополнения в Trie.

## Постановка задачи

**Вариант 2**

1. Реализовать AVL-дерево со вставкой и балансировкой, найти максимальный элемент.
2. Реализовать Trie со вставкой, поиском и удалением слова.
3. Сравнить производительность вставки и поиска в AVL-дереве и обычном BST на случайных и отсортированных данных для `N = 1000`, `5000` и `10000` элементов и представить результаты в таблице или графике.


### main.cpp

```cpp
// Лабораторная работа №10. AVL-дерево. Префиксное дерево
// Вариант 2:
//   Часть 1 - AVL: вставка, балансировка + поиск максимального элемента
//   Часть 2 - Trie: вставка, поиск + удаление слова
//   Часть 3 - сравнение AVL и BST (случайные и отсортированные данные)

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>
using namespace std;
using namespace chrono;

// =====================================================================
// ЧАСТЬ 1. AVL-ДЕРЕВО
// =====================================================================

struct AVLNode
{
	int key;
	AVLNode *left;
	AVLNode *right;
	int height; // высота поддерева с корнем в этом узле (лист = 1)
	AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree
{
private:
	AVLNode *root;

	int height(AVLNode *node) const { return node ? node->height : 0; }

	// Фактор баланса = высота левого - высота правого
	int balanceFactor(AVLNode *node) const
	{
		return height(node->left) - height(node->right);
	}

	void updateHeight(AVLNode *node)
	{
		node->height = 1 + max(height(node->left), height(node->right));
	}

	// Правый поворот (левое поддерево слишком высокое)
	AVLNode *rightRotate(AVLNode *y)
	{
		AVLNode *x = y->left;
		AVLNode *T2 = x->right;
		x->right = y;
		y->left = T2;
		updateHeight(y); // сначала нижний узел
		updateHeight(x);
		return x; // x становится новым корнем поддерева
	}

	// Левый поворот (правое поддерево слишком высокое)
	AVLNode *leftRotate(AVLNode *x)
	{
		AVLNode *y = x->right;
		AVLNode *T2 = y->left;
		y->left = x;
		x->right = T2;
		updateHeight(x);
		updateHeight(y);
		return y;
	}

	// Балансировка узла. Возвращает новый корень поддерева.
	AVLNode *balance(AVLNode *node)
	{
		if (node == nullptr)
			return nullptr;
		updateHeight(node);
		int bf = balanceFactor(node);

		if (bf > 1)
		{									   // перекос влево
			if (balanceFactor(node->left) < 0) // левый-правый случай
				node->left = leftRotate(node->left);
			return rightRotate(node);
		}
		if (bf < -1)
		{										// перекос вправо
			if (balanceFactor(node->right) > 0) // правый-левый случай
				node->right = rightRotate(node->right);
			return leftRotate(node);
		}
		return node;
	}

	AVLNode *insert(AVLNode *node, int key)
	{
		if (node == nullptr)
			return new AVLNode(key);
		if (key < node->key)
			node->left = insert(node->left, key);
		else if (key > node->key)
			node->right = insert(node->right, key);
		else
			return node;	  // дубликаты не вставляем
		return balance(node); // балансируем на обратном пути рекурсии
	}

	bool search(AVLNode *node, int key) const
	{
		if (node == nullptr)
			return false;
		if (key == node->key)
			return true;
		return key < node->key ? search(node->left, key) : search(node->right, key);
	}

	void inOrder(AVLNode *node) const
	{
		if (node == nullptr)
			return;
		inOrder(node->left);
		cout << node->key << " ";
		inOrder(node->right);
	}

	// Печать "боком": правое поддерево сверху, левое снизу
	void printTree(AVLNode *node, int level) const
	{
		if (node == nullptr)
			return;
		printTree(node->right, level + 1);
		for (int i = 0; i < level; i++)
			cout << "    ";
		cout << node->key << " (h=" << node->height
			 << ", bf=" << balanceFactor(node) << ")" << endl;
		printTree(node->left, level + 1);
	}

	void destroy(AVLNode *node)
	{
		if (node == nullptr)
			return;
		destroy(node->left);
		destroy(node->right);
		delete node;
	}

public:
	AVLTree() : root(nullptr) {}
	~AVLTree() { destroy(root); }

	void insert(int key) { root = insert(root, key); }
	bool search(int key) const { return search(root, key); }
	int getHeight() const { return height(root); }

	// Дополнительное задание: максимальный элемент - самый правый узел.
	// Возвращает false для пустого дерева.
	bool findMax(int &result) const
	{
		if (root == nullptr)
			return false;
		AVLNode *cur = root;
		while (cur->right != nullptr)
			cur = cur->right;
		result = cur->key;
		return true;
	}

	void print() const
	{
		if (root == nullptr)
		{
			cout << "(дерево пусто)" << endl;
			return;
		}
		printTree(root, 0);
		cout << endl;
	}
	void printInOrder() const
	{
		inOrder(root);
		cout << endl;
	}
};

// Обычное BST - только для сравнения в части 3 (без балансировки)
class SimpleBST
{
private:
	struct Node
	{
		int key;
		Node *left;
		Node *right;
		Node(int k) : key(k), left(nullptr), right(nullptr) {}
	};
	Node *root;

	Node *insert(Node *node, int key)
	{
		if (node == nullptr)
			return new Node(key);
		if (key < node->key)
			node->left = insert(node->left, key);
		else if (key > node->key)
			node->right = insert(node->right, key);
		return node;
	}

	void destroy(Node *node)
	{
		if (node == nullptr)
			return;
		destroy(node->left);
		destroy(node->right);
		delete node;
	}

public:
	SimpleBST() : root(nullptr) {}
	~SimpleBST() { destroy(root); }

	void insert(int key) { root = insert(root, key); }

	bool search(int key) const
	{ // итеративный поиск
		Node *cur = root;
		while (cur != nullptr)
		{
			if (key == cur->key)
				return true;
			cur = (key < cur->key) ? cur->left : cur->right;
		}
		return false;
	}
};

// =====================================================================
// ЧАСТЬ 2. ПРЕФИКСНОЕ ДЕРЕВО (TRIE), только буквы a-z
// =====================================================================

class Trie
{
private:
	struct TrieNode
	{
		TrieNode *children[26];
		bool isEndOfWord;
		TrieNode() : isEndOfWord(false)
		{
			for (int i = 0; i < 26; i++)
				children[i] = nullptr;
		}
	};

	TrieNode *root;

	// Слово допустимо, если не пустое и состоит только из a-z
	static bool isValid(const string &word)
	{
		if (word.empty())
			return false;
		for (char ch : word)
			if (ch < 'a' || ch > 'z')
				return false;
		return true;
	}

	static bool hasChildren(TrieNode *node)
	{
		for (int i = 0; i < 26; i++)
			if (node->children[i] != nullptr)
				return true;
		return false;
	}

	// Рекурсивное удаление. Возвращает true, если текущий узел
	// больше не нужен (не конец другого слова и нет потомков) и его можно удалить.
	bool removeRec(TrieNode *node, const string &word, size_t depth)
	{
		if (depth == word.size())
		{
			node->isEndOfWord = false; // снимаем отметку конца слова
			return !hasChildren(node);
		}
		int index = word[depth] - 'a';
		TrieNode *child = node->children[index];
		if (removeRec(child, word, depth + 1))
		{
			delete child; // ветка больше не нужна
			node->children[index] = nullptr;
			return !node->isEndOfWord && !hasChildren(node);
		}
		return false;
	}

	void destroy(TrieNode *node)
	{
		if (node == nullptr)
			return;
		for (int i = 0; i < 26; i++)
			destroy(node->children[i]);
		delete node;
	}

public:
	Trie() : root(new TrieNode()) {}
	~Trie() { destroy(root); }

	bool insert(const string &word)
	{
		if (!isValid(word))
			return false;
		TrieNode *cur = root;
		for (char ch : word)
		{
			int index = ch - 'a';
			if (cur->children[index] == nullptr)
				cur->children[index] = new TrieNode();
			cur = cur->children[index];
		}
		cur->isEndOfWord = true;
		return true;
	}

	bool search(const string &word) const
	{
		if (!isValid(word))
			return false;
		TrieNode *cur = root;
		for (char ch : word)
		{
			int index = ch - 'a';
			if (cur->children[index] == nullptr)
				return false;
			cur = cur->children[index];
		}
		return cur->isEndOfWord; // "ca" в дереве как префикс, но не как слово
	}

	// Дополнительное задание: удаление слова.
	// Возвращает false, если такого слова нет.
	bool remove(const string &word)
	{
		if (!search(word))
			return false;
		removeRec(root, word, 0); // корень никогда не удаляем
		return true;
	}
};

// =====================================================================
// ЧАСТЬ 3. СРАВНЕНИЕ AVL И BST
// =====================================================================

// Выравнивание текста с кириллицей (setw считает байты, а не символы)
string pad(const string &text, int width)
{
	int len = 0;
	for (unsigned char c : text)
		if ((c & 0xC0) != 0x80)
			len++;
	return string(max(0, width - len), ' ') + text;
}

void compare(int N, bool sortedData)
{
	vector<int> data(N);
	for (int i = 0; i < N; i++)
		data[i] = i;
	if (!sortedData)
	{
		mt19937 gen(2024);
		shuffle(data.begin(), data.end(), gen);
	}

	AVLTree avl;
	SimpleBST bst;
	volatile int sink = 0; // чтобы компилятор не выбросил поиск

	// Вставка в BST
	auto start = high_resolution_clock::now();
	for (int x : data)
		bst.insert(x);
	auto end = high_resolution_clock::now();
	long long bstInsert = duration_cast<microseconds>(end - start).count();

	// Вставка в AVL
	start = high_resolution_clock::now();
	for (int x : data)
		avl.insert(x);
	end = high_resolution_clock::now();
	long long avlInsert = duration_cast<microseconds>(end - start).count();

	// Поиск всех элементов в BST
	start = high_resolution_clock::now();
	for (int x : data)
		sink = sink + bst.search(x);
	end = high_resolution_clock::now();
	long long bstSearch = duration_cast<microseconds>(end - start).count();

	// Поиск всех элементов в AVL
	start = high_resolution_clock::now();
	for (int x : data)
		sink = sink + avl.search(x);
	end = high_resolution_clock::now();
	long long avlSearch = duration_cast<microseconds>(end - start).count();

	cout << setw(7) << N
		 << setw(14) << bstInsert << setw(14) << avlInsert
		 << setw(14) << bstSearch << setw(14) << avlSearch
		 << setw(10) << avl.getHeight() << endl;
}

void printCompareHeader(const string &title)
{
	cout << "\n"
		 << title << " (время в мкс)" << endl;
	cout << setw(7) << "N"
		 << pad("BST вставка", 14) << pad("AVL вставка", 14)
		 << pad("BST поиск", 14) << pad("AVL поиск", 14)
		 << setw(10) << "h(AVL)" << endl;
}

// =====================================================================
// ДЕМОНСТРАЦИЯ
// =====================================================================

int main()
{
	// ---- Часть 1: AVL ----
	cout << "=== Часть 1. AVL-дерево ===" << endl;
	AVLTree tree;
	for (int val : {10, 20, 30, 40, 50, 25})
	{
		cout << "Вставка " << val << ":" << endl;
		tree.insert(val);
		tree.print();
	}
	cout << "Симметричный обход: ";
	tree.printInOrder();
	cout << "Высота: " << tree.getHeight() << endl;

	int mx;
	if (tree.findMax(mx))
		cout << "Максимальный элемент: " << mx << endl;

	AVLTree emptyTree;
	cout << "Максимум в пустом дереве: "
		 << (emptyTree.findMax(mx) ? "найден" : "нет (дерево пусто)") << endl;

	// ---- Часть 2: Trie ----
	cout << "\n=== Часть 2. Trie ===" << endl;
	Trie trie;
	for (string w : {"cat", "car", "cart", "dog"})
		trie.insert(w);

	cout << "search(cat):   " << (trie.search("cat") ? "найдено" : "не найдено") << endl;
	cout << "search(ca):    " << (trie.search("ca") ? "найдено" : "не найдено")
		 << "  (это только префикс)" << endl;
	cout << "search(cattle):" << (trie.search("cattle") ? "найдено" : "не найдено") << endl;

	cout << "\nУдаляем \"car\" (но \"cart\" должно остаться):" << endl;
	cout << "remove(car):  " << (trie.remove("car") ? "удалено" : "нет такого слова") << endl;
	cout << "search(car):  " << (trie.search("car") ? "найдено" : "не найдено") << endl;
	cout << "search(cart): " << (trie.search("cart") ? "найдено" : "не найдено") << endl;

	cout << "\nУдаляем \"dog\" (ветка удаляется целиком):" << endl;
	cout << "remove(dog):  " << (trie.remove("dog") ? "удалено" : "нет такого слова") << endl;
	cout << "remove(dog) повторно: "
		 << (trie.remove("dog") ? "удалено" : "нет такого слова") << endl;
	cout << "insert(\"Cat1\") (недопустимые символы): "
		 << (trie.insert("Cat1") ? "добавлено" : "отклонено") << endl;

	// ---- Часть 3: сравнение ----
	cout << "\n=== Часть 3. Сравнение AVL и BST ===" << endl;
	printCompareHeader("Случайные данные");
	for (int N : {1000, 5000, 10000})
		compare(N, false);

	printCompareHeader("Отсортированные данные (худший случай для BST)");
	for (int N : {1000, 5000, 10000})
		compare(N, true);

	return 0;
}
```

## Анализ сложности

Сложности поиска, вставки и удаления BST, AVL и Trie приведены в таблице теоретического обоснования. Методичка отдельно требует сравнить время вставки и поиска на случайных и отсортированных данных для трёх размеров входных данных.

## Вывод

Работа посвящена балансировке AVL-дерева, структуре Trie и сравнению производительности деревьев поиска и префиксного дерева.

## Ответы на контрольные вопросы

### AVL-дерево

**1. Что такое AVL-дерево? В чём его отличие от обычного BST?**

AVL-дерево - это самобалансирующееся BST, в котором для каждого узла высоты левого и правого поддеревьев отличаются не более чем на единицу. Обычное BST такой баланс не поддерживает и может выродиться в цепочку.

**2. Что такое фактор баланса? Как он вычисляется?**

Фактор баланса узла - высота его левого поддерева минус высота правого.

**3. Какие существуют типы поворотов в AVL-дереве?**

Правый, левый, левый-правый и правый-левый повороты.

**4. Когда применяется правый поворот? Левый поворот?**

Правый поворот применяется при слишком высоком левом поддереве и факторе баланса узла `2`, когда фактор левого потомка неотрицателен. Левый поворот применяется при факторе `-2`, когда фактор правого потомка неположителен.

**5. Когда применяется левый-правый поворот? Правый-левый?**

Левый-правый поворот применяется при факторе баланса узла больше `1` и отрицательном факторе его левого потомка. Правый-левый применяется при факторе узла меньше `-1` и положительном факторе правого потомка.

**6. Какова сложность операций в AVL-дереве?**

По таблице методички поиск, вставка и удаление имеют сложность `O(log n)` в среднем и худшем случае.

**7. Почему AVL-дерево называется самобалансирующимся?**

После изменений дерева оно обновляет высоты узлов и применяет повороты, если фактор баланса выходит за допустимые значения.

**8. Как часто происходит балансировка при вставке?**

После вставки обновляются узлы на пути от нового узла к корню; при обнаружении нарушения баланса выполняется необходимый поворот или их комбинация.

**9. Чем AVL-дерево отличается от красно-чёрного дерева?**

AVL-дерево поддерживает более строгое ограничение на разницу высот поддеревьев. В красно-чёрном дереве баланс задаётся правилами раскраски узлов и является менее строгим.

**10. В каких случаях AVL-дерево эффективнее BST?**

Когда нужна предсказуемая высота дерева и быстрый поиск, в частности при последовательной вставке отсортированных ключей, которая может выродить обычное BST.

### Префиксное дерево (Trie)

**11. Что такое Trie? Для решения каких задач оно используется?**

Trie - структура для хранения строк в виде путей из символов. Она применяется для поиска слов и префиксов, а также для автодополнения.

**12. Какова сложность поиска в Trie? От чего она зависит?**

По таблице методички поиск занимает `O(L)`, где `L` - длина искомой строки.

**13. Какая структура данных эффективнее для строк: Trie или хеш-таблица?**

Для точного поиска отдельного ключа хеш-таблица имеет среднюю сложность `O(1)`. Trie позволяет искать по префиксу за время, зависящее от длины строки, и поддерживает задачи вроде автодополнения.

**14. Как реализовать автодополнение с помощью Trie?**

Найти узел, соответствующий введённому префиксу, затем обойти его потомков и собрать слова, отмеченные как завершённые.

**15. Каковы недостатки Trie? Какой объём памяти он требует?**

Trie может занимать много памяти из-за хранения ссылок на потомков в узлах. В методичке для памяти указана оценка `O(алфавит × длина)`.