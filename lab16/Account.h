#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <iomanip>
#include <fstream>

// Транзакция хранит тип операции, сумму и баланс после её выполнения.
struct Transaction
{
	std::string type; // Deposit, Withdraw, Interest, TransferIn, TransferOut
	double amount;
	double balanceAfter;
};

// ===== Базовый абстрактный класс счёта =====

class Account
{
protected:
	std::string number, owner;
	double balance;
	std::vector<Transaction> history;

	virtual double minBalance() const { return 0; }	 // нижняя граница баланса для снятия
	virtual double withdrawFee() const { return 0; } // комиссия за снятие в производном типе
	virtual void saveExtra(std::ostream &) const {}
	virtual void loadExtra(std::istream &) {}

public:
	Account(const std::string &n = "", const std::string &o = "", double b = 0)
		: number(n), owner(o), balance(b) {}
	virtual ~Account() {} // виртуальный деструктор обязателен

	// Чисто виртуальные методы определяют обязательный интерфейс производных типов.
	virtual std::string getType() const = 0;
	virtual double monthlyInterest() const = 0;

	// Методы доступа не позволяют внешнему коду изменять внутреннее состояние напрямую.
	std::string getNumber() const { return number; }
	std::string getOwner() const { return owner; }
	double getBalance() const { return balance; }
	const std::vector<Transaction> &getHistory() const { return history; }

	// Виртуальный метод с реализацией по умолчанию: вызов getType и monthlyInterest
	// происходит для фактического производного класса благодаря полиморфизму.
	virtual void printInfo() const
	{
		std::cout << std::fixed << std::setprecision(2)
				  << "[" << getType() << "] №" << number << ", владелец: " << owner
				  << ", баланс: " << balance << ", проценты/мес: " << monthlyInterest() << std::endl;
	}

	bool deposit(double a, const std::string &kind = "Deposit")
	{
		// Пополнение считается успешным только для положительной суммы.
		if (a <= 0)
			return false;
		balance += a;
		history.push_back({kind, a, balance});
		return true;
	}

	// Возвращает false, если сумма некорректна или не хватает средств
	bool withdraw(double a, const std::string &kind = "Withdraw")
	{
		if (a <= 0 || balance - a - withdrawFee() < minBalance())
			return false;
		balance -= a + withdrawFee();
		history.push_back({kind, a, balance});
		return true;
	}

	void applyInterest()
	{
		// Результат monthlyInterest вычисляется в зависимости от типа счёта.
		double i = monthlyInterest();
		if (i != 0)
		{
			balance += i;
			history.push_back({"Interest", i, balance});
		}
	}

	// Сохранить общий формат счёта, специфические поля и историю операций.
	void save(std::ostream &out) const
	{
		out << getType() << '\n'
			<< number << '\n'
			<< owner << '\n'
			<< balance << '\n';
		saveExtra(out);
		out << history.size() << '\n';
		for (const auto &t : history)
			out << t.type << ' ' << t.amount << ' ' << t.balanceAfter << '\n';
	}
	void load(std::istream &in)
	{
		// Прочитать базовые поля перед вызовом загрузки специфических параметров.
		std::getline(in, number);
		std::getline(in, owner);
		in >> balance;
		loadExtra(in);
		size_t n = 0;
		in >> n;
		history.clear();
		for (size_t i = 0; i < n; ++i)
		{
			Transaction t;
			in >> t.type >> t.amount >> t.balanceAfter;
			history.push_back(t);
		}
		in.ignore(10000, '\n');
	}
};

// ===== Сберегательный счёт =====
// Доход начисляется на положительный баланс по годовой ставке.
class SavingsAccount : public Account
{
	double rate; // годовая ставка, %
	void saveExtra(std::ostream &o) const override { o << rate << '\n'; }
	void loadExtra(std::istream &i) override { i >> rate; }

public:
	SavingsAccount(const std::string &n = "", const std::string &o = "", double b = 0, double r = 5)
		: Account(n, o, b), rate(r) {}
	std::string getType() const override { return "Savings"; }
	double monthlyInterest() const override { return balance > 0 ? balance * rate / 100 / 12 : 0; }
};

// ===== Расчётный счёт =====
// При снятии списывается фиксированная комиссия.
class CheckingAccount : public Account
{
	double fee; // комиссия за снятие
	double withdrawFee() const override { return fee; }
	void saveExtra(std::ostream &o) const override { o << fee << '\n'; }
	void loadExtra(std::istream &i) override { i >> fee; }

public:
	CheckingAccount(const std::string &n = "", const std::string &o = "", double b = 0, double f = 1)
		: Account(n, o, b), fee(f) {}
	std::string getType() const override { return "Checking"; }
	double monthlyInterest() const override { return 0; }
};

// ===== Кредитный счёт =====
// Баланс может быть отрицательным, но не ниже установленного лимита овердрафта.
class CreditAccount : public Account
{
	double limit, rate; // лимит овердрафта, ставка % годовых на долг
	double minBalance() const override { return -limit; }
	void saveExtra(std::ostream &o) const override { o << limit << ' ' << rate << '\n'; }
	void loadExtra(std::istream &i) override { i >> limit >> rate; }

public:
	CreditAccount(const std::string &n = "", const std::string &o = "", double b = 0,
				  double l = 10000, double r = 20)
		: Account(n, o, b), limit(l), rate(r) {}
	std::string getType() const override { return "Credit"; }
	double monthlyInterest() const override { return balance < 0 ? balance * rate / 100 / 12 : 0; }
};

// ===== Паттерн «Фабрика»: создание пустого счёта по имени типа =====
// Фабрика нужна при загрузке данных: по сохранённой строке создаётся нужный класс.
inline std::unique_ptr<Account> createAccount(const std::string &type)
{
	if (type == "Savings")
		return std::make_unique<SavingsAccount>();
	if (type == "Checking")
		return std::make_unique<CheckingAccount>();
	if (type == "Credit")
		return std::make_unique<CreditAccount>();
	return nullptr;
}

#endif