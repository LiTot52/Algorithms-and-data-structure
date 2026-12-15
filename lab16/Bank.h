#ifndef BANK_H
#define BANK_H
#include "Account.h"

class Bank
{
	// Коллекция владеет объектами счётов через умные указатели.
	std::vector<std::unique_ptr<Account>> accounts;

public:
	bool add(std::unique_ptr<Account> a)
	{
		// Номер не может быть пустым или повторяться в системе.
		if (a->getNumber().empty() || find(a->getNumber()))
			return false;
		accounts.push_back(std::move(a));
		return true;
	}
	Account *find(const std::string &num)
	{
		// Последовательный поиск возвращает указатель на найденный счёт.
		for (auto &a : accounts)
			if (a->getNumber() == num)
				return a.get();
		return nullptr;
	}
	bool transfer(const std::string &from, const std::string &to, double amount)
	{
		Account *a = find(from);
		Account *b = find(to);
		// Списание выполняется первым: при ошибке зачисление не происходит.
		if (!a || !b || a == b || !a->withdraw(amount, "TransferOut"))
			return false;
		b->deposit(amount, "TransferIn");
		return true;
	}
	void applyInterestAll()
	{
		// Виртуальный вызов применяется ко всем фактическим типам счёта.
		for (auto &a : accounts)
			a->applyInterest();
	}
	void showAll() const
	{
		if (accounts.empty())
		{
			std::cout << "Счетов нет" << std::endl;
			return;
		}
		for (const auto &a : accounts)
			a->printInfo();
	}
	void showHistory(const std::string &num)
	{
		Account *a = find(num);
		if (!a)
		{
			std::cout << "Счёт не найден" << std::endl;
			return;
		}
		for (const auto &t : a->getHistory())
			std::cout << t.type << ": " << t.amount << " (баланс после: " << t.balanceAfter << ")\n";
	}
	// Сохранить количество счетов и данные каждого объекта в текстовом формате.
	bool save(const std::string &fn) const
	{
		std::ofstream out(fn);
		if (!out)
			return false;
		out << accounts.size() << '\n';
		for (const auto &a : accounts)
			a->save(out);
		return true;
	}
	bool load(const std::string &fn)
	{
		std::ifstream in(fn);
		if (!in)
			return false;
		size_t n = 0;
		in >> n;
		in.ignore(10000, '\n');
		std::vector<std::unique_ptr<Account>> tmp;
		for (size_t i = 0; i < n; ++i)
		{
			std::string type;
			std::getline(in, type);
			auto a = createAccount(type); // фабрика восстанавливает правильный тип счёта
			if (!a)
				return false;
			a->load(in);
			tmp.push_back(std::move(a));
		}
		accounts = std::move(tmp);
		return true;
	}
};

#endif