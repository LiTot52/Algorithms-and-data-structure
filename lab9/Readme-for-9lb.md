# Лабораторная работа №9
# Тема: Бинарное дерево. Обходы. BST

## Содержание

- [Лабораторная работа №9](#лабораторная-работа-9)
- [Тема: Бинарное дерево. Обходы. BST](#тема-бинарное-дерево-обходы-bst)
	- [Содержание](#содержание)
	- [Цель работы](#цель-работы)
	- [Теоретическое обоснование](#теоретическое-обоснование)
	- [Постановка задачи](#постановка-задачи)
		- [main.cpp](#maincpp)
	- [Анализ сложности](#анализ-сложности)
	- [Вывод](#вывод)
	- [Ответы на контрольные вопросы](#ответы-на-контрольные-вопросы)

## Цель работы

1. Реализовать бинарное дерево и изучить прямой, симметричный, обратный и уровневый обходы.
2. Реализовать бинарное дерево поиска (BST) с операциями вставки, удаления и поиска.
3. Освоить применение рекурсии для работы с деревьями.
4. Проанализировать сложность операций в BST.
5. Научиться визуализировать структуру дерева.

## Теоретическое обоснование

**Бинарное дерево** - иерархическая структура, в которой каждый узел имеет не более двух потомков: левого и правого. Методичка определяет корень, лист, внутренний узел, высоту и уровень дерева.

| Обход | Порядок посещения |
| ----- | ----------------- |
| Прямой (pre-order) | Корень → Левый → Правый |
| Симметричный (in-order) | Левый → Корень → Правый |
| Обратный (post-order) | Левый → Правый → Корень |
| Уровневый (level-order) | По уровням слева направо |

**Бинарное дерево поиска (BST)** - бинарное дерево, в котором ключи левого поддерева меньше ключа узла, а ключи правого поддерева больше. Симметричный обход BST даёт отсортированную последовательность.

При удалении узла рассматриваются три случая: удаление листа; замена узла единственным потомком; замена значения минимальным элементом правого поддерева (или максимальным элементом левого) с последующим удалением этого узла.

## Постановка задачи

**Вариант 2**

1. Выполнить прямой, симметричный и обратный обходы бинарного дерева и найти количество листьев.
2. Реализовать для BST вставку, поиск и симметричный обход; найти `k`-й наименьший элемент.
3. Создать BST из 20 случайных чисел, вывести отсортированную последовательность, минимум, максимум и высоту дерева, удалить введённый пользователем элемент и вывести дерево после удаления.

### main.cpp

```cpp
// Лабораторная работа №9. Бинарное дерево. Обходы. BST
// Вариант 2:
//   Часть 1 - preOrder, inOrder, postOrder + количество листьев
//   Часть 2 - BST: insert, search, inOrder + k-й наименьший элемент
//   Часть 3 - программа с N = 20 случайных чисел

#include <iostream>
#include <algorithm>
#include <random>
using namespace std;

// Узел дерева (общий для бинарного дерева и BST)
struct Node
{
	int data;
	Node *left;
	Node *right;
	Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// =====================================================================
// ЧАСТЬ 1. БИНАРНОЕ ДЕРЕВО И ОБХОДЫ
// =====================================================================

class BinaryTree
{
private:
	Node *root;

	// Прямой обход: корень -> левое -> правое
	void preOrder(Node *node) const
	{
		if (node == nullptr)
			return;
		cout << node->data << " ";
		preOrder(node->left);
		preOrder(node->right);
	}

	// Симметричный обход: левое -> корень -> правое
	void inOrder(Node *node) const
	{
		if (node == nullptr)
			return;
		inOrder(node->left);
		cout << node->data << " ";
		inOrder(node->right);
	}

	// Обратный обход: левое -> правое -> корень
	void postOrder(Node *node) const
	{
		if (node == nullptr)
			return;
		postOrder(node->left);
		postOrder(node->right);
		cout << node->data << " ";
	}

	// Лист - узел без потомков
	int countLeaves(Node *node) const
	{
		if (node == nullptr)
			return 0;
		if (node->left == nullptr && node->right == nullptr)
			return 1;
		return countLeaves(node->left) + countLeaves(node->right);
	}

	// Освобождение памяти (обход "снизу вверх")
	void destroy(Node *node)
	{
		if (node == nullptr)
			return;
		destroy(node->left);
		destroy(node->right);
		delete node;
	}

public:
	BinaryTree() : root(nullptr) {}
	~BinaryTree() { destroy(root); }

	// Дерево из методички: корень 10; слева 5 (потомки 3 и 7, у 7 слева 6);
	// справа 15 (справа 20, у 20 слева 18).
	void buildSample()
	{
		destroy(root);
		root = new Node(10);
		root->left = new Node(5);
		root->right = new Node(15);
		root->left->left = new Node(3);
		root->left->right = new Node(7);
		root->right->right = new Node(20);
		root->left->right->left = new Node(6);
		root->right->right->left = new Node(18);
	}

	void preOrder() const
	{
		preOrder(root);
		cout << endl;
	}
	void inOrder() const
	{
		inOrder(root);
		cout << endl;
	}
	void postOrder() const
	{
		postOrder(root);
		cout << endl;
	}
	int countLeaves() const { return countLeaves(root); }
};

// =====================================================================
// ЧАСТЬ 2. БИНАРНОЕ ДЕРЕВО ПОИСКА (BST)
// =====================================================================

class BST
{
private:
	Node *root;

	// Вставка: меньше - влево, больше - вправо, дубликаты игнорируем
	Node *insert(Node *node, int key)
	{
		if (node == nullptr)
			return new Node(key);
		if (key < node->data)
			node->left = insert(node->left, key);
		else if (key > node->data)
			node->right = insert(node->right, key);
		return node;
	}

	Node *search(Node *node, int key) const
	{
		if (node == nullptr || node->data == key)
			return node;
		if (key < node->data)
			return search(node->left, key);
		return search(node->right, key);
	}

	Node *findMin(Node *node) const
	{
		while (node->left != nullptr)
			node = node->left;
		return node;
	}

	Node *findMax(Node *node) const
	{
		while (node->right != nullptr)
			node = node->right;
		return node;
	}

	// Удаление (три случая из методички)
	Node *remove(Node *node, int key)
	{
		if (node == nullptr)
			return nullptr;

		if (key < node->data)
			node->left = remove(node->left, key);
		else if (key > node->data)
			node->right = remove(node->right, key);
		else
		{
			// Случай 1: лист
			if (node->left == nullptr && node->right == nullptr)
			{
				delete node;
				return nullptr;
			}
			// Случай 2: один потомок
			if (node->left == nullptr)
			{
				Node *temp = node->right;
				delete node;
				return temp;
			}
			if (node->right == nullptr)
			{
				Node *temp = node->left;
				delete node;
				return temp;
			}
			// Случай 3: два потомка - берём минимум правого поддерева
			Node *minNode = findMin(node->right);
			node->data = minNode->data;
			node->right = remove(node->right, minNode->data);
		}
		return node;
	}

	void inOrder(Node *node) const
	{
		if (node == nullptr)
			return;
		inOrder(node->left);
		cout << node->data << " ";
		inOrder(node->right);
	}

	int height(Node *node) const
	{
		if (node == nullptr)
			return 0;
		return 1 + max(height(node->left), height(node->right));
	}

	// k-й наименьший: симметричный обход выдаёт числа по возрастанию,
	// поэтому считаем посещённые узлы и останавливаемся на k-м.
	// counter - сколько узлов уже посещено, result - найденное значение.
	void kthSmallest(Node *node, int k, int &counter, int &result, bool &found) const
	{
		if (node == nullptr || found)
			return;
		kthSmallest(node->left, k, counter, result, found);
		if (found)
			return;
		counter++;
		if (counter == k)
		{
			result = node->data;
			found = true;
			return;
		}
		kthSmallest(node->right, k, counter, result, found);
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
	BST() : root(nullptr) {}
	~BST() { destroy(root); }

	void insert(int key) { root = insert(root, key); }
	bool search(int key) const { return search(root, key) != nullptr; }
	void remove(int key) { root = remove(root, key); }
	bool isEmpty() const { return root == nullptr; }
	int getHeight() const { return height(root); }

	void print() const
	{
		if (root == nullptr)
		{
			cout << "(дерево пусто)" << endl;
			return;
		}
		inOrder(root);
		cout << endl;
	}

	// Возвращает true и кладёт значение в result, если k-й элемент существует
	bool kthSmallest(int k, int &result) const
	{
		if (k < 1)
			return false;
		int counter = 0;
		bool found = false;
		kthSmallest(root, k, counter, result, found);
		return found;
	}

	// Минимум и максимум (для пустого дерева возвращают false)
	bool getMin(int &result) const
	{
		if (root == nullptr)
			return false;
		result = findMin(root)->data;
		return true;
	}
	bool getMax(int &result) const
	{
		if (root == nullptr)
			return false;
		result = findMax(root)->data;
		return true;
	}
};

// =====================================================================
// ДЕМОНСТРАЦИЯ
// =====================================================================

void demoPart1()
{
	cout << "=== Часть 1. Бинарное дерево и обходы ===" << endl;
	BinaryTree tree;
	tree.buildSample();
	cout << "Прямой (pre-order):      ";
	tree.preOrder();
	cout << "Симметричный (in-order): ";
	tree.inOrder();
	cout << "Обратный (post-order):   ";
	tree.postOrder();
	cout << "Количество листьев: " << tree.countLeaves() << endl;

	BinaryTree emptyTree;
	cout << "Листьев в пустом дереве: " << emptyTree.countLeaves() << endl;
}

void demoPart2()
{
	cout << "\n=== Часть 2. BST ===" << endl;
	BST tree;
	for (int v : {50, 30, 70, 20, 40, 60, 80})
		tree.insert(v);

	cout << "Симметричный обход: ";
	tree.print();
	cout << "Высота: " << tree.getHeight() << endl;
	cout << "Поиск 40:  " << (tree.search(40) ? "найден" : "не найден") << endl;
	cout << "Поиск 100: " << (tree.search(100) ? "найден" : "не найден") << endl;

	int res;
	for (int k : {1, 3, 7, 8, 0})
	{
		if (tree.kthSmallest(k, res))
			cout << k << "-й наименьший: " << res << endl;
		else
			cout << k << "-й наименьший: не существует" << endl;
	}

	tree.remove(30);
	cout << "После удаления 30: ";
	tree.print();
}

void demoPart3()
{
	cout << "\n=== Часть 3. BST из 20 случайных чисел ===" << endl;
	mt19937 gen(random_device{}());
	uniform_int_distribution<int> dist(1, 100);

	BST tree;
	cout << "Сгенерированная последовательность: ";
	for (int i = 0; i < 20; i++)
	{
		int v = dist(gen);
		cout << v << " ";
		tree.insert(v); // дубликаты будут отброшены
	}
	cout << endl;

	cout << "Симметричный обход (отсортировано): ";
	tree.print();

	int mn, mx;
	if (tree.getMin(mn) && tree.getMax(mx))
		cout << "Минимум: " << mn << ", максимум: " << mx << endl;
	cout << "Высота дерева: " << tree.getHeight() << endl;

	int key;
	cout << "Введите элемент для удаления: ";
	if (cin >> key)
	{
		if (tree.search(key))
		{
			tree.remove(key);
			cout << "Дерево после удаления " << key << ": ";
		}
		else
		{
			cout << "Элемента " << key << " нет в дереве. Дерево без изменений: ";
		}
		tree.print();
	}
	else
	{
		cout << "Ввод не распознан." << endl;
	}
}

int main()
{
	demoPart1();
	demoPart2();
	demoPart3();
	return 0;
}
```

## Анализ сложности

В методичке для поиска, вставки и удаления в BST указана средняя сложность `O(log n)`. Она также отмечает, что оценка операций зависит от структуры дерева; отдельный анализ сложности операций требуется включить в отчёт.

## Вывод

Работа посвящена бинарным деревьям, способам их обхода и операциям бинарного дерева поиска.

## Ответы на контрольные вопросы

**1. Что такое бинарное дерево? Из каких элементов оно состоит?**

Это иерархическая структура, в которой каждый узел имеет не более двух потомков: левого и правого. В дереве выделяют корень, внутренние узлы и листья.

**2. В чём отличие бинарного дерева от бинарного дерева поиска (BST)?**

В обычном бинарном дереве порядок ключей не задан. В BST ключи левого поддерева меньше ключа узла, а ключи правого поддерева больше.

**3. Какие существуют виды обхода бинарного дерева? В чём их особенности?**

Прямой обход посещает корень, левое поддерево, правое поддерево. Симметричный - левое поддерево, корень, правое поддерево. Обратный - левое поддерево, правое поддерево, корень. Уровневый обходит дерево по уровням слева направо.

**4. Какой обход даёт отсортированную последовательность для BST?**

Симметричный обход (in-order).

**5. Какова сложность операций поиска, вставки и удаления в BST? От чего она зависит?**

В среднем для этих операций указана `O(log n)`. Сложность зависит от высоты дерева: если дерево вырождено, операция может потребовать обхода до `n` узлов.

**6. Что происходит с BST, если вставлять элементы в отсортированном порядке?**

Дерево может выродиться в цепочку, поскольку новые узлы последовательно добавляются к одной стороне.

**7. Какие три случая нужно рассмотреть при удалении узла из BST?**

Удаляемый узел является листом; у него один потомок; у него два потомка. В последнем случае значение заменяют минимумом правого поддерева или максимумом левого, после чего удаляют заменивший узел.

**8. Как найти наименьший элемент в BST? Наибольший?**

Для минимума идут от корня по левым ссылкам до крайнего узла. Для максимума - по правым.

**9. Как вычислить высоту бинарного дерева рекурсивно?**

Для пустого дерева вернуть `0`; иначе вернуть `1 + max(height(left), height(right))`.

**10. Что такое наименьший общий предок (LCA) двух узлов в дереве?**

Это самый нижний узел дерева, который является предком обоих заданных узлов.

**11. Как проверить, является ли бинарное дерево BST?**

Проверить для каждого узла, что все ключи его левого поддерева меньше его ключа, а все ключи правого поддерева больше, и повторить проверку для поддеревьев.

**12. Что такое сбалансированное дерево? Почему это важно для производительности?**

Это дерево, высоты поддеревьев которого не отличаются существенно. Баланс не даёт дереву выродиться в цепочку и помогает сохранять высоту порядка `log n`.

**13. Как преобразовать несбалансированное BST в сбалансированное?**

Получить отсортированную последовательность симметричным обходом, выбрать её средний элемент корнем, затем рекурсивно построить левое и правое поддеревья из соответствующих половин.

**14. Как восстановить дерево по массиву обхода (in-order + pre-order)?**

Первый элемент pre-order задаёт корень. Найти его в in-order, разделить массив на левую и правую части и рекурсивно восстановить каждое поддерево.

**15. Как реализовать итеративный (не рекурсивный) обход бинарного дерева?**

Для прямого и симметричного обхода использовать явный стек, сохраняя узлы, к которым нужно вернуться. Для уровневого обхода использовать очередь.