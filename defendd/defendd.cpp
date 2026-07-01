#include <iostream>
#include <windows.h>
#include <string>
using namespace std;
struct BankAccount {
    int accountNumber;
    string accountCode;
    string ownerLastName;
    double balance;
    string openDate;
    double yearProsent;
};

struct Node {
    BankAccount data;
    Node* next;
};

void insertFirst(Node*& head, const BankAccount& account) {
    Node* newNode = new Node;
    newNode->data = account;
    newNode->next = head;
    head = newNode;
}
void printList(Node* head) {
    Node* current = head;
    while (current != nullptr) {
        cout << "Счет: " << current->data.accountNumber
            << " | Владелец: " << current->data.ownerLastName
            << " | Дата: " << current->data.openDate << endl;
        current = current->next;
    }

}
void searchAccounts(Node* head, int searchNum, const string& searchDate, const string& searchName) {
    Node* current = head;
    bool found = false;
    while (current != nullptr) {
        if (current->data.accountNumber == searchNum ||
            current->data.openDate == searchDate ||
            current->data.ownerLastName == searchName) {
            cout << "[Найдено] Счет №" << current->data.accountNumber
                << ", Владелец: " << current->data.ownerLastName
                << ", Дата: " << current->data.openDate << endl;
            found = true;
        }
        current = current->next;
    }
    if (!found) cout << "Совпадений не найдено." << endl;
}
void swapAccounts(BankAccount& a, BankAccount& b) {
    BankAccount temp = a;
    a = b;
    b = temp;
}

void sortList(Node* head, int criterion) {
    if (head == nullptr || head->next == nullptr) return;

    bool swapped;
    Node* ptr1;
    Node* lptr = nullptr;

    do {
        swapped = false;
        ptr1 = head;

        while (ptr1->next != lptr) {
            bool condition = false;
            if (criterion == 1)
                condition = ptr1->data.accountNumber > ptr1->next->data.accountNumber;
            else if (criterion == 2)
                condition = ptr1->data.openDate > ptr1->next->data.openDate;
            else if (criterion == 3)
                condition = ptr1->data.ownerLastName > ptr1->next->data.ownerLastName;

            if (condition) {
                swapAccounts(ptr1->data, ptr1->next->data);
                swapped = true;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
}
void clearList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
void searchByAccountNumber(Node* head, int searchNum) {
    Node* current = head;
    bool found = false;
    while (current != nullptr) {
        if (current->data.accountNumber == searchNum) {
            cout << "Номер счета: " << current->data.accountNumber << endl;
            cout << "Код счета: " << current->data.accountCode << endl;
            cout << "Фамилия владельца: " << current->data.ownerLastName << endl;
            cout << "Баланс: " << current->data.balance << " руб." << endl;
            cout << "Дата " << current->data.openDate << endl;
            cout << "Годовой процент:  " << current->data.yearProsent << endl;
            found = true;
        }
        current = current->next;
    }
    if (!found) {
        cout << "\nПользователь со счетом №" << searchNum << " не найден.\n" << endl;
    }
}
//2 часть
struct Queue {
    Node* head = nullptr;
    Node* tail = nullptr;
};
void enqueue(Queue& q, const BankAccount& account) {
    Node* newNode = new Node{ account, nullptr };
    if (q.tail == nullptr) {
        q.head = q.tail = newNode;
        return;
    }
    q.tail->next = newNode;
    q.tail = newNode;
}

bool dequeue(Queue& q, BankAccount& result) {
    if (q.head == nullptr) return false;

    Node* temp = q.head;
    result = temp->data;
    q.head = q.head->next;


    if (q.head == nullptr) {
        q.tail = nullptr;
    }
    delete temp;
    return true;
}

void printQueue(const Queue& q) {
    if (q.head == nullptr) {
        cout << "[Очередь пуста]" << endl;
        return;
    }
    Node* current = q.head;
    while (current != nullptr) {
        cout << "[" << current->data.ownerLastName << current->data.accountNumber << "]";
        current = current->next;
    }
    cout << endl;
}
void clearQueue(Queue& q) {
    BankAccount temp;
    while (dequeue(q, temp));
}
//3 часть
struct DequeNode {
    BankAccount data;
    DequeNode* next = nullptr;
    DequeNode* prev = nullptr;
};

struct Deque {
    DequeNode* head = nullptr;
    DequeNode* tail = nullptr;
};

void pushFront(Deque& d, const BankAccount& account) {
    DequeNode* newNode = new DequeNode{ account, d.head, nullptr };
    if (d.head != nullptr) {
        d.head->prev = newNode;
    }
    else {
        d.tail = newNode;
    }
    d.head = newNode;
}

void pushBack(Deque& d, const BankAccount& account) {
    DequeNode* newNode = new DequeNode{ account, nullptr, d.tail };
    if (d.tail != nullptr) {
        d.tail->next = newNode;
    }
    else {
        d.head = newNode;
    }
    d.tail = newNode;
}

bool popFront(Deque& d, BankAccount& result) {
    if (d.head == nullptr) return false;

    DequeNode* temp = d.head;
    result = temp->data;
    d.head = d.head->next;

    if (d.head != nullptr) {
        d.head->prev = nullptr;
    }
    else {
        d.tail = nullptr;
    }
    delete temp;
    return true;
}

bool popBack(Deque& d, BankAccount& result) {
    if (d.tail == nullptr) return false;

    DequeNode* temp = d.tail;
    result = temp->data;
    d.tail = d.tail->prev;

    if (d.tail != nullptr) {
        d.tail->next = nullptr;
    }
    else {
        d.head = nullptr;
    }
    delete temp;
    return true;
}

void printDeque(const Deque& d) {
    if (d.head == nullptr) {
        cout << "Дек пуст" << endl;
        return;
    }
    DequeNode* current = d.head;
    while (current != nullptr) {
        cout << current->data.ownerLastName << " (%" << current->data.accountNumber << ") ";
        current = current->next;
    }
}

void clearDeque(Deque& d) {
    BankAccount temp;
    while (popFront(d, temp));
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    Node* listHead = nullptr;

    insertFirst(listHead, { 13, "A1", "Блинов", 50.50, "2024-05-10", 4.5 });
    insertFirst(listHead, { 11, "B2", "Дюбченко", 120.00, "2025-01-15", 5.0 });
    insertFirst(listHead, { 12, "C3", "Грапов", 75.00, "2026-11-20", 3.8 });

    cout << "Исходный список:" << endl;
    printList(listHead);
    cout << "\nСортировка по номеру счета:" << endl;
    int userSearchNum;
    cout << "\nВведите номер счета для поиска информации о пользователе: ";
    cin >> userSearchNum;
    searchByAccountNumber(listHead, userSearchNum);
    sortList(listHead, 1);
    printList(listHead);
    clearList(listHead);

    //Часть 2 фЦУЯыкчвесганшмпгщиршзтощхьлзъбдхзльхщотзширнщмепнскчуяцчускемнигтшьщбзюхзбщь шгнес5кч4
    cout << "\nЧАСТЬ 2:" << endl;
    Queue myQueue;
    enqueue(myQueue, { 11, "Q1", "Бондарев", 100.0, "2026-01-05", 5.0 });
    enqueue(myQueue, { 12, "Q2", "Попов", 200.0, "2026-02-05", 4.5 });
    enqueue(myQueue, { 13, "Q3", "Слободянюк", 250.0, "2024-01-03", 2.5 });
    cout << "Содержимое созданной очереди:" << endl;
    printQueue(myQueue);
    BankAccount removedItem;
    if (dequeue(myQueue, removedItem)) {
        cout << "Извлечен из начала очереди: " << removedItem.ownerLastName << endl;
    }
    cout << "Очередь после извлечения одного элемента:" << endl;
    printQueue(myQueue);
    clearQueue(myQueue);

    //Часть 3 йнфце6чкысеш7мщни8згштщхьзбхьтшхигзшнщмгеш7с6кгчуя5ксге6н6мшгщишзтщхь
    cout << "\nЧАСТЬ 3:" << endl;
    Deque myDeque;

    pushBack(myDeque, { 22, "D2", "Копыльцов", 400.0, "2025-04-01", 5.5 });
    pushFront(myDeque, { 21, "D1", "Целковиков", 300.0, "2025-03-01", 6.0 });
    pushBack(myDeque, { 23, "D2", "Карпенко", 200.0, "2022-01-01", 7.5 });

    cout << "Содержимое созданного дека:" << endl;
    printDeque(myDeque);
    if (popFront(myDeque, removedItem)) {
        cout << "\nИзвлечен из начала дека: " << removedItem.ownerLastName << endl;
    }
    if (popBack(myDeque, removedItem)) {
        cout << "\nИзвлечен из конца дека: " << removedItem.ownerLastName << endl;
    }
    cout << "Дек после извлечения из начала:" << endl;
    printDeque(myDeque);
    clearDeque(myDeque);
    return 0;
}
