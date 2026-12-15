#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <iomanip>

// Собственное исключение для ситуации недостатка средств.
class InsufficientFundsError : public std::runtime_error
{
public:
	explicit InsufficientFundsError(const std::string &m) : std::runtime_error(m) {}
};

// Транзакция хранит тип операции, сумму и баланс после операции.
struct Transaction
{
	std::string type;
	double amount;
	double balanceAfter;
};

// ===== Базовый абстрактный класс =====
// Account содержит общую часть счёта и задаёт интерфейс производных типов.
class Account
{
protected:
	std::string number, owner;
	double balance;
	std::vector<Transaction> history;

	void record(const std::string &t, double a) { history.push_back({t, a, balance}); }
	virtual double minBalance() const { return 0; }	 // нижняя граница баланса
	virtual double withdrawFee() const { return 0; } // комиссия за снятие
	virtual void saveExtra(std::ostream &) const {}
	virtual void loadExtra(std::istream &) {}

public:
	Account(const std::string &n = "", const std::string &o = "", double b = 0)
		: number(n), owner(o), balance(b) {}
	virtual ~Account() {} // виртуальный деструктор

	// Чисто виртуальные методы делают Account абстрактным базовым классом.
	virtual std::string getType() const = 0;
	virtual double monthlyInterest() const = 0;

	std::string getNumber() const { return number; }
	std::string getOwner() const { return owner; }
	double getBalance() const { return balance; }
	const std::vector<Transaction> &getHistory() const { return history; }

	virtual void printInfo() const
	{
		std::cout << std::fixed << std::setprecision(2)
				  << "[" << getType() << "] №" << number << ", владелец: " << owner
				  << ", баланс: " << balance
				  << ", проценты/мес: " << monthlyInterest() << std::endl;
	}

	void deposit(double a, const std::string &kind = "Deposit")
	{
		// Неверная сумма передаётся обработчику через исключение.
		if (a <= 0)
			throw std::invalid_argument("Сумма должна быть положительной");
		balance += a;
		record(kind, a);
	}

	void withdraw(double a, const std::string &kind = "Withdraw")
	{
		// Сначала проверяются положительность суммы и допустимая граница баланса.
		if (a <= 0)
			throw std::invalid_argument("Сумма должна быть положительной");
		double total = a + withdrawFee();
		if (balance - total < minBalance())
			throw InsufficientFundsError("Недостаточно средств на счёте " + number);
		balance -= total;
		record(kind, a);
	}

	void applyInterest()
	{
		// Полиморфный вызов возвращает процент конкретного типа счёта.
		double i = monthlyInterest();
		if (i != 0)
		{
			balance += i;
			record("Interest", i);
		}
	}

	// Сериализация базовых и специфических полей (текстовый формат).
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
		// Загрузить базовые данные, затем прочитать параметры производного класса.
		std::getline(in, number);
		std::getline(in, owner);
		in >> balance;
		loadExtra(in);
		size_t n;
		in >> n;
		if (in.fail())
			throw std::runtime_error("Некорректный формат данных в файле");
		history.clear();
		for (size_t i = 0; i < n; ++i)
		{
			Transaction t;
			in >> t.type >> t.amount >> t.balanceAfter;
			if (in.fail())
				throw std::runtime_error("Некорректный формат данных в файле");
			history.push_back(t);
		}
		in.ignore(10000, '\n');
	}
};

// ===== Сберегательный счёт =====
// Начисляет годовой процент на положительный баланс.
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
// Списывает фиксированную комиссию при снятии.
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
// Позволяет баланс ниже нуля до установленного лимита овердрафта.
class CreditAccount : public Account
{
	double limit, rate; // кредитный лимит, ставка % годовых на долг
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

#endif