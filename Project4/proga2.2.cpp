#include <iostream>
#include <string>
#include <windows.h>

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

	for (int i = 0; i < count; i++)
	{
		int range_num = min + rand() % (max - min + 1);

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

	return head;
}

void findMinAndMax(NUMBERS* head, int* min, int* max)
{
	NUMBERS* current = head->next;
	*min = head->data;
	*max = head->data;
	while (current != nullptr)
	{

		if (*min > current->data)
		{
			*min = current->data;
		}

		if (*max < current->data)
		{
			*max = current->data;
		}

		current = current->next;
	}
}

NUMBERS* formNewStruct(NUMBERS* head, int min, int max, int count)
{
	NUMBERS* current = head;
	NUMBERS* newNode = nullptr;
	
	while (current->data != min)
	{
		current = current->next;
	}

	current = current->next;

	NUMBERS* newHead = nullptr;
	NUMBERS* newTail = nullptr;


	while (current != nullptr && current->data != max)
	{
		NUMBERS* newNode = createNode(current->data);

		if (newHead == nullptr)
		{
			newHead = newNode;
			newTail = newNode;
		}
		else
		{
			newTail->next = newNode;
			newTail = newNode;
		}

		current = current->next;
	}

	return newHead;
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

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int count, min, max;
	cout << "Введите количество чисел" << endl;
	cin >> count;
	cout << "Введите минимальное число" << endl;
	cin >> min;
	cout << "Введите максимальное число" << endl;
	cin >> max;

	NUMBERS* MyList = generateNumbers(count, min, max);

	printList(MyList);

	findMinAndMax(MyList, &min, &max);

	NUMBERS* newList = formNewStruct(MyList, min, max, count);

	printList(newList);

	clearList(MyList);

	clearList(newList);

	return 0;
}
