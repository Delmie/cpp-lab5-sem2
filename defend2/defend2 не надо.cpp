#include <iostream>
#include <string>
#include <windows.h>
#include <cstring>

using namespace std;

struct BOOK
{
    int number;
    char surname[100];           
    int dateOfIssue_day;
    int dateOfIssue_month;
    int dateOfIssue_year;
    int ownership_days;
    char author[100];            
    char nameOfTheBook[100];     
    int yearOfPublication;
    int price;

    struct BOOK* next;
};

struct Node {
    BOOK data;
    Node* next;
};

struct Queue {
    Node* head = nullptr;
    Node* tail = nullptr;
};

void enqueue(Queue& q, const BOOK& book) {
    Node* newNode = new Node{ book, nullptr };
    if (q.tail == nullptr) {
        q.head = q.tail = newNode;
        return;
    }
    q.tail->next = newNode;
    q.tail = newNode;
}

void dequeue(Queue& q) {
    if (q.head == nullptr)
    {
        cout << "Очередь пуста!" << endl;
        return;
    }

    cout << "Удален " << q.head->data.surname << endl;
    q.head = q.head->next;
    if (q.head == nullptr) {
        q.tail = nullptr;
    }
}

void printQueue(const Queue& q) {
    if (q.head == nullptr) {
        cout << "[Очередь пуста]" << endl;
        return;
    }
    Node* current = q.head;
    while (current != nullptr) {
        cout << "[" << current->data.surname << " " << current->data.number << "]";
        current = current->next;
    }
    cout << endl;
}

void clearQueue(Queue& q) {
    BOOK temp;
    while (q.head != nullptr)
    {
        dequeue(q);
    }
}

void main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Queue myQueue;

    enqueue(myQueue, { 13, "Грапов", 10, 5, 2024, 14, "Пушкин", "Евгений Онегин", 1833, 500 });
    enqueue(myQueue, {11, "Дюбченко", 15, 6, 2024, 21, "Толстой", "Война и мир", 1869, 800});
    enqueue(myQueue, { 12, "Блинов", 20, 7, 2024, 7, "Достоевский", "Преступление и наказание", 1866, 600 });
    cout << "Содержимое созданной очереди:" << endl;
    printQueue(myQueue);
    dequeue(myQueue);
    printQueue(myQueue);
    cout << "Очистка списка:" << endl;
    clearQueue(myQueue);
}