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
    Node* prev;
};

struct Deque {
    Node* head = nullptr;
    Node* tail = nullptr;
};

void push_front(Deque& dq, const BOOK& book) {
    Node* newNode = new Node{ book, nullptr };
    if (dq.head == nullptr) {
        dq.head = dq.tail = newNode;
        return;
    }
    else
    {
        newNode->next = dq.head;
        dq.head->prev = newNode;
        dq.head = newNode;
    }
}

void push_back(Deque& dq, const BOOK& book) {
    Node* newNode = new Node{ book, nullptr, nullptr };

    if (dq.tail == nullptr) {
        dq.head = dq.tail = newNode;
    }
    else {
        newNode->prev = dq.tail;
        dq.tail->next = newNode;
        dq.tail = newNode;
    }

}

void pop_front(Deque& dq) {
    if (dq.head == nullptr)
    {
        cout << "Дэк пуст!" << endl;
        return;
    }

    Node* temp = dq.head;
    cout << "Удален " << dq.head->data.surname << "[pop_front]" << endl;
    dq.head = dq.head->next;
    if (dq.head == nullptr) {
        dq.tail = nullptr;
    }
    else {
        dq.head->prev = nullptr;
    }
    delete temp;
}

void pop_back(Deque& dq) {
    if (dq.tail == nullptr)
    {
        cout << "Дэк пуст!" << endl;
        return;
    }

    Node* temp = dq.tail;
    cout << "Удален " << dq.tail->data.surname << "[pop_back]" << endl;
    dq.tail = dq.tail->prev;
    if (dq.tail == nullptr) {
        dq.head = nullptr;
    }
    else {
        dq.tail->next = nullptr;
    }

    delete temp;
}

void printDeque(const Deque& q) {
    if (q.head == nullptr) {
        cout << "[Дек пуст]" << endl;
        return;
    }
    Node* current = q.head;
    while (current != nullptr) {
        cout << "[" << current->data.surname << " " << current->data.number << "]";
        current = current->next;
    }
    cout << endl;
}

void clearDeque(Deque& q) {
    BOOK temp;
    while (q.head != nullptr)
    {
        pop_back(q);
    }
}

void main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Deque myQueue;

    push_back(myQueue, { 11, "Грапов", 10, 5, 2024, 14, "Пушкин", "Евгений Онегин", 1833, 500 });
    push_back(myQueue, { 12, "Дюбченко", 15, 6, 2024, 21, "Толстой", "Война и мир", 1869, 800 });
    push_back(myQueue, { 13, "Блинов", 20, 7, 2024, 7, "Достоевский", "Преступление и наказание", 1866, 600 });
    push_front(myQueue, { 14, "Слободянюк", 25, 8, 2024, 10, "Гоголь", "Мёртвые души", 1842, 550 });
    push_front(myQueue, { 15, "Полторан", 5, 9, 2024, 30, "Булгаков", "Мастер и Маргарита", 1967, 750 });
    push_front(myQueue, { 16, "Бондарев", 12, 9, 2024, 7, "Чехов", "Вишнёвый сад", 1904, 350 });
    push_front(myQueue, { 17, "Михайлюк", 18, 9, 2024, 14, "Тургенев", "Отцы и дети", 1862, 480 });
    cout << "Содержимое созданной очереди:" << endl;
    printDeque(myQueue);
    pop_front(myQueue);
    pop_back(myQueue);
    printDeque(myQueue);
    cout << "Очистка списка:" << endl;
    clearDeque(myQueue);
}