#ifndef BANK_H
#define BANK_H
#include <vector>
#include <memory>
#include <algorithm>
#include "Account.h"

// Контейнер счетов (std::vector<unique_ptr<Account>>)
class Bank
{
	// std::vector является контейнером STL для счётов с единоличным владением.
	std::vector<std::unique_ptr<Account>> accounts;

	void requireNotEmpty() const
	{
		// Общая проверка помогает единообразно сообщать об операции над пустой системой.
		if (accounts.empty())
			throw std::logic_error("Список счетов пуст");
	}
	std::vector<std::unique_ptr<Account>>::iterator findIt(const std::string &num)
	{
		// find_if выполняет поиск последовательным перебором с заданным предикатом.
		return std::find_if(accounts.begin(), accounts.end(),
							[&](const std::unique_ptr<Account> &a)
							{ return a->getNumber() == num; });
	}

public:
	void add(std::unique_ptr<Account> a)
	{
		// Исключения защищают контейнер от пустого номера и повторного номера.
		if (a->getNumber().empty())
			throw std::invalid_argument("Номер счёта не может быть пустым");
		if (findIt(a->getNumber()) != accounts.end())
			throw std::invalid_argument("Счёт с номером " + a->getNumber() + " уже существует");
		accounts.push_back(std::move(a));
	}

	Account &get(const std::string &num)
	{
		requireNotEmpty();
		auto it = findIt(num);
		if (it == accounts.end())
			throw std::out_of_range("Счёт " + num + " не найден");
		return **it;
	}

	void remove(const std::string &num)
	{
		requireNotEmpty();
		auto it = findIt(num);
		if (it == accounts.end())
			throw std::out_of_range("Счёт " + num + " не найден");
		accounts.erase(it);
	}

	void transfer(const std::string &from, const std::string &to, double amount)
	{
		// Нельзя переводить деньги счёту самому себе.
		if (from == to)
			throw std::invalid_argument("Счета совпадают");
		Account &a = get(from);
		Account &b = get(to);
		// Снятие выполняется до зачисления, поэтому перевод не создаёт баланс при ошибке.
		a.withdraw(amount, "TransferOut"); // если не хватит средств - исключение до зачисления
		b.deposit(amount, "TransferIn");
	}

	void applyInterestAll()
	{
		requireNotEmpty();
		// Для каждого элемента вызывается виртуальный метод фактического класса счёта.
		for (auto &a : accounts)
			a->applyInterest();
	}

	void showAll() const
	{
		requireNotEmpty();
		for (const auto &a : accounts)
			a->printInfo();
	}

	void showHistory(const std::string &num)
	{
		const Account &a = get(num);
		if (a.getHistory().empty())
		{
			std::cout << "Операций нет" << std::endl;
			return;
		}
		for (const auto &t : a.getHistory())
			std::cout << t.type << ": " << t.amount << " (баланс после: " << t.balanceAfter << ")\n";
	}

	// Сортировка: 1 - баланс, 2 - номер, 3 - владелец
	void sortBy(int key)
	{
		requireNotEmpty();
		// std::sort с лямбда-функцией сравнивает элементы по выбранному критерию.
		std::sort(accounts.begin(), accounts.end(),
				  [key](const std::unique_ptr<Account> &a, const std::unique_ptr<Account> &b)
				  {
					  if (key == 1)
						  return a->getBalance() < b->getBalance();
					  if (key == 2)
						  return a->getNumber() < b->getNumber();
					  return a->getOwner() < b->getOwner();
				  });
	}

	// Поиск выполняется по владельцу с частичным совпадением строки.
	void findByOwner(const std::string &s) const
	{
		bool f = false;
		for (const auto &a : accounts)
			if (a->getOwner().find(s) != std::string::npos)
			{
				a->printInfo();
				f = true;
			}
		if (!f)
			std::cout << "Ничего не найдено" << std::endl;
	}
	// Поиск выполняется по точному типу счёта.
	void findByType(const std::string &t) const
	{
		bool f = false;
		for (const auto &a : accounts)
			if (a->getType() == t)
			{
				a->printInfo();
				f = true;
			}
		if (!f)
			std::cout << "Ничего не найдено" << std::endl;
	}
	// Поиск выполняется по включающему диапазону баланса.
	void findByBalance(double lo, double hi) const
	{
		if (lo > hi)
			throw std::invalid_argument("Минимум больше максимума");
		bool f = false;
		for (const auto &a : accounts)
			if (a->getBalance() >= lo && a->getBalance() <= hi)
			{
				a->printInfo();
				f = true;
			}
		if (!f)
			std::cout << "Ничего не найдено" << std::endl;
	}

	// Сериализация: сохранить все объекты в текстовый файл.
	void saveToFile(const std::string &fn) const
	{
		std::ofstream out(fn);
		if (!out.is_open())
			throw std::runtime_error("Не удалось открыть файл " + fn + " для записи");
		out << accounts.size() << '\n';
		for (const auto &a : accounts)
			a->save(out);
		if (!out)
			throw std::runtime_error("Ошибка записи в файл " + fn);
	}

	void loadFromFile(const std::string &fn)
	{
		std::ifstream in(fn);
		if (!in.is_open())
			throw std::runtime_error("Не удалось открыть файл " + fn);
		size_t n;
		in >> n;
		in.ignore(10000, '\n');
		if (in.fail())
			throw std::runtime_error("Некорректный формат данных в файле");
		std::vector<std::unique_ptr<Account>> tmp; // при ошибке старые данные не теряются
		for (size_t i = 0; i < n; ++i)
		{
			std::string type;
			std::getline(in, type);
			std::unique_ptr<Account> a;
			if (type == "Savings")
				a = std::make_unique<SavingsAccount>();
			else if (type == "Checking")
				a = std::make_unique<CheckingAccount>();
			else if (type == "Credit")
				a = std::make_unique<CreditAccount>();
			else
				throw std::runtime_error("Неизвестный тип счёта: " + type);
			a->load(in);
			tmp.push_back(std::move(a));
		}
		accounts = std::move(tmp);
	}

	void clear() { accounts.clear(); }
	size_t size() const { return accounts.size(); }
};

#endif