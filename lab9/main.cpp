// Лабораторная работа №9. Бинарное дерево. Обходы. BST
// Вариант 2:
//   Часть 1 - preOrder, inOrder, postOrder + количество листьев
//   Часть 2 - BST: insert, search, inOrder + k-й наименьший элемент
//   Часть 3 - программа с N = 20 случайных чисел

#include <iostream>
#include <algorithm>
#include <random>
using namespace std;

// Узел дерева
struct Node
{
	int data;
	Node *left;
	Node *right;
	Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// ЧАСТЬ 1. БИНАРНОЕ ДЕРЕВО И ОБХОДЫ

class BinaryTree
{
private:
	Node *root;

	// Прямой обход
	void preOrder(Node *node) const
	{
		if (node == nullptr)
			return;
		cout << node->data << " "; // Сначала корень
		preOrder(node->left);	   // Сначала левое поддерево
		preOrder(node->right);	   // Затем правое поддерево
	}

	// Симметричный обход
	void inOrder(Node *node) const
	{
		if (node == nullptr)
			return;
		inOrder(node->left);	   // Сначала левое поддерево
		cout << node->data << " "; // Затем корень
		inOrder(node->right);	   // Затем правое поддерево
	}

	// Обратный обход
	void postOrder(Node *node) const
	{
		if (node == nullptr)
			return;
		postOrder(node->left);	   // Сначала левое поддерево
		postOrder(node->right);	   // Затем правое поддерево
		cout << node->data << " "; // Затем корень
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

	// Освобождение памяти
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

	// Создание дерева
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

	// Обходы
	void preOrder() const
	{
		preOrder(root);
		cout << endl;
	}
	// Симметричный обход
	void inOrder() const
	{
		inOrder(root);
		cout << endl;
	}

	// Обратный обход
	void postOrder() const
	{
		postOrder(root);
		cout << endl;
	}

	// Количество листьев
	int countLeaves() const { return countLeaves(root); }
};

// ЧАСТЬ 2. БИНАРНОЕ ДЕРЕВО ПОИСКА (BST)

class BST
{
private:
	Node *root;

	// Вставка нового ключа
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

	// Поиск ключа
	Node *search(Node *node, int key) const
	{
		if (node == nullptr || node->data == key)
			return node;
		if (key < node->data)
			return search(node->left, key);
		return search(node->right, key);
	}

	// Минимальный и максимальный элементы
	Node *findMin(Node *node) const
	{
		while (node->left != nullptr)
			node = node->left;
		return node;
	}

	// Максимальный элемент
	Node *findMax(Node *node) const
	{
		while (node->right != nullptr)
			node = node->right;
		return node;
	}

	// Удаление ключа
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
			// Случай 3: два потомка - заменяем на минимальный элемент из правого поддерева
			Node *minNode = findMin(node->right);
			node->data = minNode->data;
			node->right = remove(node->right, minNode->data);
		}
		return node;
	}

	// Симметричный обход: левое поддерево -> узел -> правое поддерево
	void inOrder(Node *node) const
	{
		if (node == nullptr)
			return;
		inOrder(node->left);
		cout << node->data << " ";
		inOrder(node->right);
	}

	// Высота дерева: число узлов на самом длинном пути от корня до листа
	int height(Node *node) const
	{
		if (node == nullptr)
			return 0;
		return 1 + max(height(node->left), height(node->right));
	}

	// k-й наименьший элемент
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

	// Освобождение памяти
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

	void insert(int key) { root = insert(root, key); }					// вставка ключа
	bool search(int key) const { return search(root, key) != nullptr; } // true, если ключ есть в дереве
	void remove(int key) { root = remove(root, key); }					// Удаление ключа
	bool isEmpty() const { return root == nullptr; }					// True, если дерево пустое
	int getHeight() const { return height(root); }						// высота дерева

	// Симметричный обход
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

	// k-й наименьший элемент
	bool kthSmallest(int k, int &result) const
	{
		if (k < 1)
			return false;
		int counter = 0;
		bool found = false;
		kthSmallest(root, k, counter, result, found);
		return found;
	}

	// Минимум и максимум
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

// ДЕМОНСТРАЦИЯ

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