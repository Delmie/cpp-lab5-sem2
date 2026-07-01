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

NUMBERS* input()
{
	NUMBERS* head = nullptr;
	NUMBERS* tail = nullptr;

	int n, value;

	cout << "Сколько чисел вы хотите ввести?" << endl;

	cin >> n;
	
	if (n <= 0)
	{
		return nullptr;
	}

	cout << "Введите " << n << " чисел" << endl;

	for (int i = 0; i < n; i++)
	{
		cin >> value;

		NUMBERS* newNode = createNode(value);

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

void findMinAndMax(NUMBERS* head, int* currentPosition, int* min, int* max, int* minIndex, int* maxIndex)
{
	*currentPosition = 1;
	NUMBERS* current = head->next;
	*min = head->data;
	*max = head->data;
	*minIndex = 0;
	*maxIndex = 0;
	while (current != nullptr)
	{
		(*currentPosition)++;

		if (*min > current->data)
		{
			*min = current->data;
			*minIndex = *currentPosition;
		}

		if (*max < current->data)
		{
			*max = current->data;
			*maxIndex = *currentPosition;
		}

		current = current->next;
	}
}

NUMBERS* formNewStruct(NUMBERS* head, int min, int max, int minIndex, int maxIndex, int count)
{
	NUMBERS* current = head;
	NUMBERS* newHead = nullptr;
	NUMBERS* newTail = nullptr;

	int mode;
	if (maxIndex > minIndex)
	{
		mode = 1;
	}
	else
	{
		if (maxIndex < minIndex)
		{
			mode = 2;
		}
		else
		{
			mode = 3;
		}
	}

	if (mode == 1)
	{
		for (int i = 0; i < count; i++)
		{
			if (i + 1 < minIndex || i + 1 > maxIndex)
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
			}

			current = current->next;
		}
	}

	if (mode == 2)
	{
		for (int i = 0; i < count; i++)
		{
			if (i + 1 > minIndex || i + 1 < maxIndex)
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
			}

			current = current->next;
		}
	}

	if (mode == 3)
	{
		cout << "В списке 1 число" << endl;
		return nullptr;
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

	NUMBERS* myList = input();

	if (myList == nullptr)
	{
		cout << "Список пуст!" << endl;
		return 0;
	}

	int min, max, numbersCount, minIndex, maxIndex;

	findMinAndMax(myList, &numbersCount, &min, &max, &minIndex, &maxIndex);

	NUMBERS* newList = formNewStruct(myList, min, max, minIndex, maxIndex, numbersCount);

	if (newList != nullptr)
	{
		printList(newList);

		clearList(newList);
	}

	clearList(myList);

	return 0;
}
