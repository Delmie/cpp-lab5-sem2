namespace using std;

struct AEROFLOT {
    char NAZN[20];
    int NUMR;
    char TIP[20];
    AEROFLOT* next;

    AEROFLOT(int val) : data(val), next(nullptr) {} // Конструктор
};

// Функция для вывода списка
void printList(AEROFLOT* head) {
    AEROFLOT* current = head;
    while (current != nullptr) {
        cout << current->data << " -> ";
        current = current->next;
    }
    cout << "nullptr" << endl;
}

int main() {
    // Создание узлов
    AEROFLOT* head = new Node(1);
    AEROFLOT* second = new Node(2);
    AEROFLOT* third = new Node(3);

    // Связывание узлов
    head->next = second;
    second->next = third;

    printList(head); // Вывод: 1 -> 2 -> 3 -> nullptr

    // Очистка памяти
    delete third;
    delete second;
    delete head;

    return 0;
}