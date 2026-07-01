#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

struct AEROFLOT
{
	string NAZN;
	int NUMR;
	string TIP;

	struct AEROFLOT* next;
};

AEROFLOT* createNode(string nazn, int numr, string tip)
{
	AEROFLOT* newNode = new AEROFLOT;

	newNode->NAZN = nazn;
	newNode->NUMR = numr;
	newNode->TIP = tip;
	newNode->next = NULL;

	return(newNode);
}

AEROFLOT* addSorted(AEROFLOT* head, string nazn, int numr, string tip)
{
	AEROFLOT* newNode = createNode(nazn, numr, tip);

	if (head == NULL || head->NUMR > numr)
	{
		newNode->next = head;
		return newNode;
	}

	AEROFLOT* current = head;
	while (current->next != NULL && current->next->NUMR < numr)
	{
		current = current->next;
	}

	newNode->next = current->next;
	current->next = newNode;

	return head;
}

AEROFLOT* readFromFile(const string& filename)
{
	ifstream file(filename);
	if (!file.is_open())
	{
		cout << "Не удалось открыть файл " << filename << "для чтения.\n";
		return NULL;
	}

	AEROFLOT* head = NULL;
	string nazn, tip;
	int numr;

	while (file >> nazn >> numr >> tip)
	{
		head = addSorted(head, nazn, numr, tip);
	}

	file.close();
	return head;
}

void saveToFile(AEROFLOT* head, const string& filename)
{
	ofstream file(filename);
	if (!file.is_open())
	{
		cout << "Не удалось открыть файл " << filename << "для чтения.\n";
		return;
	}

	AEROFLOT* current = head;
	while (current != NULL)
	{
		file << current->NAZN << " " << current->NUMR << " " << current->TIP << endl;
		current = current->next;
	}

	file.close();
}

int countNodes(AEROFLOT* head)
{
	int count = 0;
	AEROFLOT* current = head;
	while (current != NULL)
	{
		count++;
		current = current->next;
	}
	return count;
}

AEROFLOT* findFlightsByDestination(AEROFLOT* head, string destination)
{
	AEROFLOT* foundHead = NULL;
	AEROFLOT* current = head;

	cout << "Рейсы до пункта назначения " << destination << ":\n";
	cout << "----------------------------------------\n";

	while (current != NULL)
	{
		if (current->NAZN == destination)
		{
			foundHead = addSorted(foundHead, current->NAZN, current->NUMR, current->TIP);
			cout << " Пункт назначения: " << current->NAZN << ", Номер рейса: " << current->NUMR << ", Тип самолета: " << current->TIP << endl;
		}
		current = current->next;
	}

	cout << "----------------------------------------\n";

	if (foundHead == NULL)
	{
		cout << "Рейсы в пункт назначения " << destination << " не найдены.\n";
	}
	else
	{
		cout << "\nНайдено " << countNodes(foundHead) << " рейсов.\n";
		saveToFile(foundHead, "output.txt");
	}

	return foundHead;
}

void printList(AEROFLOT* head)
{
	if (head == NULL)
	{
		cout << "Список пуст.\n";
		return;
	}

	AEROFLOT* current = head;
	int count = 1;

	cout << "Список всех рейсов:\n";

	while (current != NULL)
	{
		cout << count++ << " Пункт назначения: " << current->NAZN << ", Номер рейса: " << current->NUMR << ", Тип самолета: " << current->TIP << endl;
		current = current->next;
	}

}

void clearList(AEROFLOT* head)
{
	while (head != NULL)
	{
		AEROFLOT* temp = head;
		head = head->next;
		delete temp;
	}
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	string filename = "airport.txt";
	AEROFLOT* head = NULL;

	ifstream testFile(filename);
	if (!testFile.is_open())
	{
		cout << "Файл " << filename << "не найден.\n";
		return 1;
	}

	cout << "\nЗагрузка данных из файла " << filename << endl;
	head = readFromFile(filename);

	if (head == NULL)
	{
		cout << "Ошибка чтения с файла!" << endl;
		return 1;
	}

	printList(head);

	string destination;
	cout << "\nВведите пункт назначения для поиска рейсов: ";
	cin >> destination;

	findFlightsByDestination(head, destination);

	clearList(head);

	return 0;
}