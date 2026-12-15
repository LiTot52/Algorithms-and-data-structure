#include <iostream>
#include <string>
#include <limits>
#include "Bank.h"
using namespace std;

// Лабораторная работа №16. Проектирование иерархии классов.
// Программа демонстрирует наследование, полиморфизм и сохранение банковских данных.

// Безопасно считать число с клавиатуры и повторить ввод при ошибке.
double readNum(const string &prompt)
{
	double v;
	cout << prompt;
	while (!(cin >> v))
	{
		// Сбросить флаг ошибки ввода и удалить неверную строку.
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Нужно число, повторите: ";
	}
	// Удалить символ конца строки после числового ввода.
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return v;
}

// Считать строку целиком, чтобы пробелы входили в имя владельца.
string readStr(const string &prompt)
{
	string s;
	cout << prompt;
	getline(cin, s);
	return s;
}

int main()
{
	Bank bank;
	int choice;
	do
	{
		// Главное меню банка. Каждая ветка вызывает соответствующий метод системы.
		cout << "\n===== БАНКОВСКИЕ СЧЕТА =====\n"
				"1. Сберегательный счёт  2. Расчётный счёт  3. Кредитный счёт\n"
				"4. Показать все         5. Пополнить       6. Снять\n"
				"7. Перевод              8. Начислить проценты  9. История\n"
				"10. Сохранить           11. Загрузить      0. Выход\n";
		choice = (int)readNum("Выбор: ");

		// Задание 1-3. Открыть счёт выбранного производного типа.
		if (choice >= 1 && choice <= 3)
		{
			string num = readStr("Номер: "), owner = readStr("Владелец: ");
			double bal = readNum("Баланс: ");
			// Базовый указатель хранит объект конкретного производного класса.
			unique_ptr<Account> a;
			if (choice == 1)
				a = make_unique<SavingsAccount>(num, owner, bal, readNum("Ставка %: "));
			else if (choice == 2)
				a = make_unique<CheckingAccount>(num, owner, bal, readNum("Комиссия: "));
			else
			{
				double l = readNum("Лимит: ");
				a = make_unique<CreditAccount>(num, owner, bal, l, readNum("Ставка %: "));
			}
			cout << (bank.add(move(a)) ? "Счёт открыт" : "Не удалось (пустой или повторный номер)") << endl;
		}
		// Полиморфный вывод состояния всех счетов.
		else if (choice == 4)
			bank.showAll();
		// Пополнение или снятие средств по номеру счёта.
		else if (choice == 5 || choice == 6)
		{
			Account *a = bank.find(readStr("Номер счёта: "));
			if (!a)
			{
				cout << "Счёт не найден" << endl;
				continue;
			}
			double s = readNum("Сумма: ");
			bool ok = (choice == 5) ? a->deposit(s) : a->withdraw(s);
			cout << (ok ? "Готово" : "Операция отклонена") << endl;
		}
		// Перевод средств между двумя счетами.
		else if (choice == 7)
		{
			string f = readStr("Со счёта: "), t = readStr("На счёт: ");
			cout << (bank.transfer(f, t, readNum("Сумма: ")) ? "Перевод выполнен" : "Перевод отклонён") << endl;
		}
		// Начислить проценты всем счетам через виртуальный метод monthlyInterest.
		else if (choice == 8)
		{
			bank.applyInterestAll();
			cout << "Проценты начислены" << endl;
		}
		// Показать историю операций выбранного счёта.
		else if (choice == 9)
			bank.showHistory(readStr("Номер счёта: "));
		// Сериализация: сохранить текущее состояние в текстовый файл.
		else if (choice == 10)
			cout << (bank.save("accounts.txt") ? "Сохранено" : "Ошибка записи") << endl;
		// Сериализация: восстановить объекты из текстового файла.
		else if (choice == 11)
			cout << (bank.load("accounts.txt") ? "Загружено" : "Ошибка чтения") << endl;
		else if (choice != 0)
			cout << "Неверный выбор" << endl;
	} while (choice != 0);
	return 0;
}