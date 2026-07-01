#include <iostream>
#include <string>
#include <windows.h>
#include <cstring>
#include <chrono>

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


bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool isValidDate(int year, int month, int day) {
    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (month == 2 && isLeapYear(year)) {
        daysInMonth[1] = 29;
    }

    return day <= daysInMonth[month - 1];
}

long long daysSinceEpoch(int year, int month, int day) {
    int daysBefore[] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 }; //сумма дней: январь + февраль + ...

    long long leapDays = (year - 1) / 4 - (year - 1) / 100 + (year - 1) / 400; //формула подсчета високосных дней с начала эпохи.

    long long total = (year - 1) * 365 + leapDays + daysBefore[month - 1] + day; //суммарное количество дней: дни в полных годах + високосные дни + дни в полрных месяцах

    if (month > 2 && isLeapYear(year)) total++; //если этот год является високосным, то total++;

    return total;
}

long long dateDifference(int day1, int month1, int year1, int day2, int month2, int year2) {
    long long days1 = daysSinceEpoch(year1, month1, day1);
    long long days2 = daysSinceEpoch(year2, month2, day2);
    return days2 - days1;
}


BOOK* createNode(int number, const char surname[100], int dateOfIssue_day, int dateOfIssue_month,
    int dateOfIssue_year, int ownership_days, const char author[100],
    const char nameOfTheBook[100], int yearOfPublication, int price)
{
    BOOK* newNode = new BOOK;

    newNode->number = number;
    strcpy_s(newNode->surname, surname);
    newNode->dateOfIssue_day = dateOfIssue_day;
    newNode->dateOfIssue_month = dateOfIssue_month;
    newNode->dateOfIssue_year = dateOfIssue_year;
    newNode->ownership_days = ownership_days;
    strcpy_s(newNode->author, author);
    strcpy_s(newNode->nameOfTheBook, nameOfTheBook);
    newNode->yearOfPublication = yearOfPublication;
    newNode->price = price;
    newNode->next = NULL;
    return newNode;
}

void addToEnd(BOOK** head, BOOK** tail, BOOK* newNode)
{
    if (*head == nullptr)
    {
        *head = newNode;
        *tail = newNode;
    }
    else
    {
        (*tail)->next = newNode;
        *tail = newNode;
    }
    newNode->next = nullptr;
}

void printList(BOOK* head)
{
    if (head == nullptr)
    {
        cout << "Список пуст!" << endl;
        return;
    }

    int count = 1;
    BOOK* current = head;

    cout << "\n═══════════════════════════════════════════════════════════" << endl;
    cout << "                  СПИСОК КНИГ" << endl;
    cout << "═══════════════════════════════════════════════════════════" << endl;

    while (current != nullptr)
    {
        cout << "\n КНИГА " << count << endl;
        cout << "───────────────────────────────────────────────────────" << endl;
        cout << "  Номер билета:   " << current->number << endl;
        cout << "  Читатель:       " << current->surname << endl;
        cout << "  Дата выдачи:    " << current->dateOfIssue_day << "."
            << current->dateOfIssue_month << "." << current->dateOfIssue_year << endl;
        cout << "  Дней владения:  " << current->ownership_days << endl;
        cout << "  Автор:          " << current->author << endl;
        cout << "  Название:       " << current->nameOfTheBook << endl;
        cout << "  Год издания:    " << current->yearOfPublication << endl;
        cout << "  Цена:           " << current->price << " руб." << endl;

        current = current->next;
        count++;
    }
    cout << "\n═══════════════════════════════════════════════════════════" << endl;
}

void sortList(BOOK* head, int criterion)
{
    if (head == nullptr || head->next == nullptr)
    {
        cout << "Список пуст или содержит один элемент" << endl;
        return;
    }

    for (BOOK* i = head; i != nullptr; i = i->next)
    {
        for (BOOK* j = head; j->next != nullptr; j = j->next)
        {
            bool needSwap = false;

            if (criterion == 1 && j->number > j->next->number)
                needSwap = true;
            else if (criterion == 2 && strcmp(j->author, j->next->author) > 0)
                needSwap = true;

            if (needSwap)
            {
                swap(j->number, j->next->number);
                swap(j->dateOfIssue_day, j->next->dateOfIssue_day);
                swap(j->dateOfIssue_month, j->next->dateOfIssue_month);
                swap(j->dateOfIssue_year, j->next->dateOfIssue_year);
                swap(j->ownership_days, j->next->ownership_days);
                swap(j->yearOfPublication, j->next->yearOfPublication);
                swap(j->price, j->next->price);

                char tempSurname[100];
                strcpy_s(tempSurname, j->surname);
                strcpy_s(j->surname, j->next->surname);
                strcpy_s(j->next->surname, tempSurname);

                char tempAuthor[100];
                strcpy_s(tempAuthor, j->author);
                strcpy_s(j->author, j->next->author);
                strcpy_s(j->next->author, tempAuthor);

                char tempName[100];
                strcpy_s(tempName, j->nameOfTheBook);
                strcpy_s(j->nameOfTheBook, j->next->nameOfTheBook);
                strcpy_s(j->next->nameOfTheBook, tempName);
            }
        }
    }

    if (criterion == 1)
        cout << "Список отсортирован по номеру читательского билета" << endl;
    else if (criterion == 2)
        cout << "Список отсортирован по автору" << endl;
}

void searchByAccountNumber(BOOK* head, int searchNum)
{
    BOOK* current = head;
    bool found = false;
    int pos = 1;

    while (current != nullptr)
    {
        if (current->number == searchNum)
        {
            cout << "\n НАЙДЕНА КНИГА (позиция " << pos << "):" << endl;
            cout << "───────────────────────────────────────────────────────" << endl;
            cout << "  Номер билета:   " << current->number << endl;
            cout << "  Читатель:       " << current->surname << endl;
            cout << "  Дата выдачи:    " << current->dateOfIssue_day << "."
                << current->dateOfIssue_month << "." << current->dateOfIssue_year << endl;
            cout << "  Дней владения:  " << current->ownership_days << endl;
            cout << "  Автор:          " << current->author << endl;
            cout << "  Название:       " << current->nameOfTheBook << endl;
            cout << "  Год издания:    " << current->yearOfPublication << endl;
            cout << "  Цена:           " << current->price << " руб." << endl;
            found = true;
            break;
        }
        current = current->next;
        pos++;
    }

    if (!found)
    {
        cout << "\nКнига с номером билета " << searchNum << " не найдена!" << endl;
    }
}

BOOK* filterByAuthor(BOOK* head, char sorted_author[100])
{
    if (head == nullptr)
        return nullptr;

    BOOK* current = head;
    BOOK* newHead = nullptr;
    BOOK* newTail = nullptr;

    while (current != nullptr)
    {
        if (strcmp(current->author, sorted_author) == 0)
        {
            BOOK* newNode = createNode(
                current->number,
                current->surname,
                current->dateOfIssue_day,
                current->dateOfIssue_month,
                current->dateOfIssue_year,
                current->ownership_days,
                current->author,
                current->nameOfTheBook,
                current->yearOfPublication,
                current->price
            );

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

    return newHead;
}

void printExpiredBooks(BOOK* head, int nowDay, int nowMonth, int nowYear)
{
    if (head == nullptr) {
        cout << "Список книг пуст" << endl;
        return;
    }

    BOOK* current = head;
    bool foundExpired = false;
    int expiredCount = 0;

    cout << "Просроченные книги" << endl;
    cout << "Текущая дата: " << nowDay << "." << nowMonth << "." << nowYear << endl;

    while (current != nullptr)
    {
        if (isValidDate(current->dateOfIssue_year, current->dateOfIssue_month, current->dateOfIssue_day))
        {
            long long daysSinceIssue = dateDifference(current->dateOfIssue_day, current->dateOfIssue_month, current->dateOfIssue_year, nowDay, nowMonth, nowYear);

            if (daysSinceIssue > current->ownership_days)
            {
                int overdue = daysSinceIssue - current->ownership_days;
                foundExpired = true;
                expiredCount++;

                cout << "\nКНИГА #" << expiredCount << endl;
                cout << "  Читатель:     " << current->surname << endl;
                cout << "  Книга:        " << current->nameOfTheBook << endl;
                cout << "  Автор:        " << current->author << endl;
                cout << "  Дата выдачи:  " << current->dateOfIssue_day << "."
                    << current->dateOfIssue_month << "." << current->dateOfIssue_year << endl;
                cout << "  Дней у читателя: " << daysSinceIssue << endl;
                cout << "  Разрешено дней: " << current->ownership_days << endl;
                cout << "  ПРОСРОЧКА: " << overdue << " дней" << endl;
            }
        }
        else
        {
            cout << "\nОшибка: некорректная дата выдачи для пользователя \""
                << current->surname << "\"" << endl;
        }

        current = current->next;
    }

    if (foundExpired == false) {
        cout << "Просроченных книг нет!" << endl;
    }
    else {
        cout << "Всего просроченных книг: " << expiredCount << endl;
    }
    cout << "════════════════════════════════════════════════════════════\n" << endl;
}

void clearList(BOOK*& head)
{
    while (head != nullptr)
    {
        BOOK* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "Список очищен" << endl;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    BOOK* listHead = nullptr;
    BOOK* listTail = nullptr;

    BOOK* book1 = createNode(13, "Грапов", 29, 2, 2026, 14, "Пушкин", "Евгений Онегин", 1833, 500);
    BOOK* book2 = createNode(11, "Дюбченко", 15, 6, 2024, 21, "Толстой", "Война и мир", 1869, 800);
    BOOK* book3 = createNode(12, "Блинов", 20, 7, 2024, 7, "Достоевский", "Преступление и наказание", 1866, 600);

    addToEnd(&listHead, &listTail, book1);
    addToEnd(&listHead, &listTail, book2);
    addToEnd(&listHead, &listTail, book3);

    cout << "Исходный список:" << endl;
    printList(listHead);

    cout << "\nСортировка по номеру билета" << endl;
    sortList(listHead, 1);
    printList(listHead);

    cout << "\nСортировка по автору" << endl;
    sortList(listHead, 2);
    printList(listHead);

    auto now = chrono::system_clock::now();
    auto today = chrono::floor<chrono::days>(now);
    chrono::year_month_day ymd = today;

    unsigned int day = (unsigned int)ymd.day();
    unsigned int month = (unsigned int)ymd.month();
    int year = (int)ymd.year();

    printExpiredBooks(listHead, day, month, year);

    cout << "\nПоиск по номеру билета" << endl;
    int userSearchNum;
    cout << "Введите номер билета для поиска информации о пользователе: ";
    cin >> userSearchNum;
    searchByAccountNumber(listHead, userSearchNum);

    cout << "\nПоиск по автору" << endl;
    char AuthorName[100];
    cout << "Введите автора для поиска информации о пользователе: ";
    cin.ignore();
    cin.getline(AuthorName, 100);
    BOOK* filterAuthor = nullptr;
    filterAuthor = filterByAuthor(listHead, AuthorName);

    if (filterAuthor == nullptr) {
        cout << "Книг автора " << AuthorName << " не найдено!" << endl;
    }
    else {
        printList(filterAuthor);
    }

    clearList(listHead);
    clearList(filterAuthor);

    return 0;
}