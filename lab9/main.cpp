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