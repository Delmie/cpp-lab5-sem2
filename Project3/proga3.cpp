#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <cmath>

using namespace std;

struct NUMBERS
{
	int data;
	struct NUMBERS* next;
};

NUMBERS* createNode(int data)
{
	NUMBERS* newNode = new NUMBERS;

	newNode->data = data;
	newNode->next = NULL;

	return newNode;
}

NUMBERS* generateNumbers(int count, int min, int max)
{
	srand(time(0));

	NUMBERS* head = nullptr;
	NUMBERS* tail = nullptr;
	
	int* usedModules = new int[count];
	int usedCount = 0;

	for (int i = 0; i < count; i++)
	{
		int flag = 0;
		int range_num;

		while (flag == 0)
		{
			flag = 1;
			range_num = min + rand() % (max - min + 1);
			
			for (int j = 0; j < usedCount; j++)
			{
				if (abs(usedModules[j]) == abs(range_num))
				{
					flag = 0;
					break;
				}
			}
		}

		usedModules[usedCount] = range_num;
		usedCount++;

		NUMBERS* newNode = createNode(range_num);

		if (head == nullptr)
		{
			head = newNode;
			tail = newNode;
		}
		else
		{
			tail->next = newNode;
			tail = newNode;
		}
	}

	delete[] usedModules;
	return head;
}



void printList(NUMBERS* head)
{

	NUMBERS* current = head;
	while (current != nullptr)
	{
		cout << current->data << " ";
		current = current->next;
	}

	cout << endl;
}

void clearList(NUMBERS* head)
{
	NUMBERS* current = head;
	while (current != nullptr)
	{
		NUMBERS* temp = current;
		current = current->next;
		delete temp;
	}
}

int input_int_count()
{
	int number;
	int int_test = 1;

	while (int_test)
	{
		if (!(cin >> number) || number < 1)
		{
			cin.clear();
			while (cin.get() != '\n');
			cout << "Ошибка, введите число заново" << endl;
		}
		else
			int_test = 0;
	}
	while (cin.get() != '\n');
	return number;
}

int input_int()
{
	int number;
	int int_test = 1;

	while (int_test)
	{
		if (!(cin >> number))
		{
			cin.clear();
			while (cin.get() != '\n');
			cout << "Ошибка, введите число заново" << endl;
		}
		else
			int_test = 0;
	}
	while (cin.get() != '\n');
	return number;
}

void printAfterMax(NUMBERS* head)
{
	NUMBERS* current = head;
	NUMBERS* maxNode = head;
	int maxNumber = head->data;

	while (current != nullptr)
	{
		if (abs(current->data) > abs(maxNumber))
		{
			maxNumber = current->data;
			maxNode = current;
		}
		current = current->next;
	}

	cout << "Максимальное число: " << maxNumber << endl;

	if (maxNode->next == nullptr)
	{
		cout << "После максимального числа нет элементов" << endl;

	}
	else
	{
		cout << "Числа после максимального: ";
		NUMBERS* afterMax = maxNode->next;
		while (afterMax != nullptr)
		{
			cout << afterMax->data << " ";
			afterMax = afterMax->next;
		}
		cout << endl;
	}
}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	cout << "Сколько чисел вы хотите ввести?" << endl;
	int count;
	count = input_int_count();

	cout << "Введите минимальное число" << endl;
	int min;
	min = input_int();
	
	cout << "Введите максимальное число" << endl;
	int max;
	max = input_int();

	NUMBERS* List = generateNumbers(count, min, max);

	printList(List);

	printAfterMax(List);

	clearList(List);

}


