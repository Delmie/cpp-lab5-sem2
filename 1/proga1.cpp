#include <iostream>
#include <fstream>
#include <string>
#include <list>
#include <algorithm>

using namespace std;

// Структура AEROFLOT
struct AEROFLOT {
    string NAZN;    // название пункта назначения
    int NUMR;       // номер рейса
    string TIP;     // тип самолета

    // Конструктор
    AEROFLOT() : NUMR(0) {}

    AEROFLOT(string nazn, int numr, string tip)
        : NAZN(nazn), NUMR(numr), TIP(tip) {
    }

    // Оператор сравнения для сортировки по номеру рейса
    bool operator<(const AEROFLOT& other) const {
        return NUMR < other.NUMR;
    }
};

// Класс для работы со списком рейсов
class Airport {
private:
    list<AEROFLOT> flights;  // список рейсов

public:
    // Конструктор
    Airport() {}

    // Считывание данных из файла
    bool readFromFile(const string& filename) {
        ifstream file(filename);

        if (!file.is_open()) {
            cout << "Ошибка открытия файла " << filename << " для чтения!" << endl;
            return false;
        }

        string nazn, tip;
        int numr;

        flights.clear();

        while (file >> nazn >> numr >> tip) {
            flights.push_back(AEROFLOT(nazn, numr, tip));
        }

        file.close();

        // Сортировка списка по номеру рейса
        flights.sort();

        cout << "Данные успешно загружены из файла. Загружено "
            << flights.size() << " записей." << endl;

        return true;
    }

    // Добавление рейса с сохранением сортировки
    void addFlight(const AEROFLOT& flight) {
        flights.push_back(flight);
        flights.sort();
    }

    // Поиск рейсов по пункту назначения
    void findFlightsByDestination(const string& destination) const {
        bool found = false;

        cout << "\n=== Рейсы в пункт назначения '" << destination << "' ===" << endl;

        for (const auto& flight : flights) {
            if (flight.NAZN == destination) {
                cout << "Номер рейса: " << flight.NUMR
                    << ", Тип самолета: " << flight.TIP << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "Рейсов в пункт назначения '" << destination << "' не найдено." << endl;
        }
    }

    // Сохранение списка в файл
    bool saveToFile(const string& filename) const {
        ofstream file(filename);

        if (!file.is_open()) {
            cout << "Ошибка открытия файла " << filename << " для записи!" << endl;
            return false;
        }

        for (const auto& flight : flights) {
            file << flight.NAZN << " " << flight.NUMR << " " << flight.TIP << endl;
        }

        file.close();

        cout << "Список успешно сохранен в файл '" << filename
            << "' (всего " << flights.size() << " записей)." << endl;

        return true;
    }

    // Вывод всех рейсов на экран
    void printAllFlights() const {
        if (flights.empty()) {
            cout << "Список рейсов пуст." << endl;
            return;
        }

        cout << "\n=== Список всех рейсов (упорядочен по номерам) ===" << endl;
        int count = 1;

        for (const auto& flight : flights) {
            cout << count++ << ". "
                << flight.NAZN << ", рейс " << flight.NUMR
                << ", " << flight.TIP << endl;
        }
        cout << "=================================================" << endl;
    }

    // Получение количества рейсов
    size_t getSize() const {
        return flights.size();
    }

    // Проверка, пуст ли список
    bool isEmpty() const {
        return flights.empty();
    }
};

// Функция создания тестового файла
void createTestFile(const string& filename) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Ошибка создания тестового файла!" << endl;
        return;
    }

    file << "Москва 101 Boeing737" << endl;
    file << "Санкт-Петербург 205 AirbusA320" << endl;
    file << "Сочи 308 SukhoiSuperjet" << endl;
    file << "Москва 154 AirbusA330" << endl;
    file << "Казань 402 Boeing747" << endl;
    file << "Москва 89 Boeing777" << endl;
    file << "Новосибирск 253 AirbusA319" << endl;
    file << "Екатеринбург 167 Boeing737" << endl;

    file.close();

    cout << "Создан тестовый файл '" << filename << "'." << endl;
}

// Функция для очистки экрана (кросс-платформенная)
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Функция для паузы
void waitForEnter() {
    cout << "\nНажмите Enter для продолжения...";
    cin.ignore();
    cin.get();
}

int main() {
    Airport airport;
    string filename = "airport.txt";
    string searchNazn;
    int choice;

    clearScreen();
    cout << "=== Программа учета рейсов АЭРОФЛОТ ===\n" << endl;

    // Проверяем существование файла
    ifstream test(filename);
    if (!test.is_open()) {
        cout << "Файл " << filename << " не найден. Создаем тестовый файл..." << endl;
        createTestFile(filename);
    }
    else {
        test.close();
    }

    // Загружаем данные из файла
    if (!airport.readFromFile(filename)) {
        cout << "Не удалось загрузить данные. Будет создан пустой список." << endl;
    }

    // Выводим загруженный список
    airport.printAllFlights();

    // Основной цикл программы
    do {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1. Поиск рейсов по пункту назначения" << endl;
        cout << "2. Добавить новый рейс" << endl;
        cout << "3. Сохранить список в файл" << endl;
        cout << "4. Показать все рейсы" << endl;
        cout << "0. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            cout << "Введите пункт назначения: ";
            cin >> searchNazn;
            airport.findFlightsByDestination(searchNazn);
            break;
        }

        case 2: {
            string nazn, tip;
            int numr;

            cout << "Введите пункт назначения: ";
            cin >> nazn;
            cout << "Введите номер рейса: ";
            cin >> numr;
            cout << "Введите тип самолета: ";
            cin >> tip;

            airport.addFlight(AEROFLOT(nazn, numr, tip));
            cout << "Рейс успешно добавлен!" << endl;
            break;
        }

        case 3:
            airport.saveToFile(filename);
            break;

        case 4:
            airport.printAllFlights();
            break;

        case 0:
            cout << "\nЗавершение работы программы..." << endl;
            break;

        default:
            cout << "Неверный выбор. Попробуйте снова." << endl;
        }

        if (choice != 0) {
            waitForEnter();
            clearScreen();
        }

    } while (choice != 0);

    // Сохраняем данные перед выходом
    airport.saveToFile(filename);

    cout << "\nПрограмма завершена. До свидания!" << endl;

    return 0;
}