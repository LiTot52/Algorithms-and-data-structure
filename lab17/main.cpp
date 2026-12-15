#include <iostream>
#include <string>
#include "Bank.h"
using namespace std;

// Лабораторная работа №17. Мини-проект банковских счетов:
// наследование, STL-контейнер, сортировка, поиск, сериализация и исключения.

// Считать строку; исключение сработает, если поток ввода завершён.
string readLine(const string &prompt)
{
	string s;
	cout << prompt;
	getline(cin, s);
	if (!cin)
		throw runtime_error("Ввод завершён");
	return s;
}

// Преобразовать введённую строку в double и проверить нижнюю границу.
double readDouble(const string &prompt, double lo)
{
	while (true)
	{
		try
		{
			string s = readLine(prompt);
			size_t p = 0;
			double v;
			try
			{
				v = stod(s, &p);
			}
			catch (...)
			{
				throw invalid_argument("Введено не число");
			}
			// Проверить, что stod обработал всю строку без лишних символов.
			if (p != s.size())
				throw invalid_argument("Введено не число");
			if (v < lo)
				throw out_of_range("Значение должно быть не меньше " + to_string((int)lo));
			return v;
		}
		catch (const runtime_error &)
		{
			throw;
		}
		catch (const exception &e)
		{
			cerr << "Ошибка: " << e.what() << ". Повторите ввод." << endl;
		}
	}
}

// Числовой ввод меню ограничен целым значением.
int readInt(const string &prompt)
{
	return (int)readDouble(prompt, 0);
}

// Задание 1. Открыть счёт выбранного производного класса.
void openAccount(Bank &bank, int kind)
{
	string num = readLine("Номер счёта: ");
	string owner = readLine("Владелец: ");
	double bal = readDouble("Начальный баланс: ", 0);
	if (kind == 1)
		bank.add(make_unique<SavingsAccount>(num, owner, bal, readDouble("Ставка, % годовых: ", 0)));
	else if (kind == 2)
		bank.add(make_unique<CheckingAccount>(num, owner, bal, readDouble("Комиссия за снятие: ", 0)));
	else
	{
		double lim = readDouble("Кредитный лимит: ", 0);
		bank.add(make_unique<CreditAccount>(num, owner, bal, lim, readDouble("Ставка, % годовых: ", 0)));
	}
	cout << "Счёт открыт" << endl;
}

void showMenu()
{
	// Меню объединяет операции с иерархией, STL-поиск, сортировку и файл.
	cout << "\n===== БАНКОВСКИЕ СЧЕТА =====\n"
			" 1. Открыть сберегательный счёт\n 2. Открыть расчётный счёт\n 3. Открыть кредитный счёт\n"
			" 4. Показать все счета\n 5. Пополнить\n 6. Снять\n 7. Перевод\n"
			" 8. Начислить проценты (все счета)\n 9. История операций\n10. Закрыть счёт\n"
			"11. Сортировка по балансу\n12. Сортировка по номеру\n13. Сортировка по владельцу\n"
			"14. Поиск по владельцу\n15. Поиск по типу (Savings/Checking/Credit)\n16. Поиск по диапазону баланса\n"
			"17. Сохранить в файл\n18. Загрузить из файла\n 0. Выход\n"
			"----------------------------\n";
}

int main()
{
	Bank bank;
	const string FILE = "accounts.txt";
	int choice = -1;

	while (choice != 0)
	{
		showMenu();
		// Обработка действий главного меню и исключений выполняется централизованно.
		try
		{
			choice = readInt("Выберите действие: ");
			switch (choice)
			{
			case 1:
			case 2:
			case 3:
				openAccount(bank, choice);
				break;
			case 4:
				bank.showAll();
				break;
			case 5:
			{
				string n = readLine("Номер счёта: ");
				bank.get(n).deposit(readDouble("Сумма: ", 0));
				cout << "Готово" << endl;
				break;
			}
			case 6:
			{
				string n = readLine("Номер счёта: ");
				bank.get(n).withdraw(readDouble("Сумма: ", 0));
				cout << "Готово" << endl;
				break;
			}
			case 7:
			{
				string a = readLine("Со счёта: "), b = readLine("На счёт: ");
				bank.transfer(a, b, readDouble("Сумма: ", 0));
				cout << "Перевод выполнен" << endl;
				break;
			}
			case 8:
				bank.applyInterestAll();
				cout << "Проценты начислены" << endl;
				break;
			case 9:
				bank.showHistory(readLine("Номер счёта: "));
				break;
			case 10:
				bank.remove(readLine("Номер счёта: "));
				cout << "Счёт закрыт" << endl;
				break;
			case 11:
			case 12:
			case 13:
				// Номер пункта меню определяет критерий std::sort в классе Bank.
				bank.sortBy(choice - 10);
				bank.showAll();
				break;
			case 14:
				bank.findByOwner(readLine("Часть имени: "));
				break;
			case 15:
				bank.findByType(readLine("Тип: "));
				break;
			case 16:
			{
				double lo = readDouble("Мин. баланс: ", -1e12);
				bank.findByBalance(lo, readDouble("Макс. баланс: ", -1e12));
				break;
			}
			case 17:
				try
				{
					bank.saveToFile(FILE);
					cout << "Сохранено в " << FILE << endl;
				}
				catch (const runtime_error &e)
				{
					cerr << "Ошибка сохранения: " << e.what() << endl;
					string alt = readLine("Другое имя файла (Enter - пропустить): ");
					if (!alt.empty())
						bank.saveToFile(alt);
				}
				break;
			case 18:
				try
				{
					bank.loadFromFile(FILE);
					cout << "Загружено счетов: " << bank.size() << endl;
				}
				catch (const runtime_error &e)
				{
					cerr << "Ошибка загрузки: " << e.what() << "\nРабота продолжается с текущими данными" << endl;
				}
				break;
			case 0:
				cout << "До свидания!" << endl;
				break;
			default:
				cout << "Неверный выбор" << endl;
			}
		}
		catch (const InsufficientFundsError &e)
		{
			cerr << "Отказ: " << e.what() << endl;
		}
		catch (const out_of_range &e)
		{
			cerr << "Ошибка: " << e.what() << endl;
		}
		catch (const logic_error &e)
		{
			cerr << "Ошибка: " << e.what() << endl;
		}
		catch (const exception &e)
		{
			cerr << "Ошибка: " << e.what() << endl;
			if (!cin)
				break; // конец ввода
		}
	}
	return 0;
}