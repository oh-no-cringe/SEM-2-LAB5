#include "app.h"
#include "../dispatcher/central.h"
#include "../passenger/passenger.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

static string ReadText(string message) {
    cout << message;
    string text;
    if (!getline(cin, text)) {
        throw runtime_error("Ввод завершён.");
    }
    if (text.find_first_not_of(" \t\r") == string::npos) {
        throw runtime_error("Строка не должна быть пустой.");
    }
    return text;
}

static int ReadNumber(string message) {
    string text = ReadText(message);
    istringstream input(text);
    int number;
    string extra;
    if (!(input >> number) || input >> extra) {
        throw runtime_error("Нужно целое число.");
    }
    return number;
}

static double ReadRating() {
    string text = ReadText("Рейтинг от 0 до 5: ");
    istringstream input(text);
    double rating;
    string extra;
    if (!(input >> rating) || input >> extra) {
        throw runtime_error("Нужно число, например 4.8.");
    }
    return rating;
}

static void PrintPassengers(const Array<Passenger*>& passengers) {
    for (int i = 0; i < passengers.length(); ++i) {
        Passenger* passenger = passengers.get(i);
        cout << i + 1 << ". " << passenger->GetName()
             << " | " << passenger->GetStatus() << endl;
    }
}

static void MakeRequest(const Array<Passenger*>& passengers) {
    PrintPassengers(passengers);
    int number = ReadNumber("Номер пассажира: ");
    if (number < 1 || number > passengers.length()) {
        throw runtime_error("Нет такого пассажира.");
    }
    string type = ReadText("Тариф (Economy, Comfort, Business): ");
    string destination = ReadText("Куда ехать: ");
    int distance = ReadNumber("Расстояние в км (1..1000): ");
    passengers.get(number - 1)->CallTaxi(type, destination, distance);
}

static void AddDriver(TaxiCentralDispatcher& dispatcher) {
    string name = ReadText("Имя водителя: ");
    string model = ReadText("Модель машины: ");
    string type = ReadText("Тариф (Economy, Comfort, Business): ");
    double rating = ReadRating();
    if (dispatcher.AddDriver(name, model, type, rating)) {
        cout << "Водитель добавлен." << endl;
    }
}

static void FinishRide(TaxiCentralDispatcher& dispatcher) {
    dispatcher.PrintDrivers();
    int number = ReadNumber("Номер водителя: ");
    if (number < 1 || number > dispatcher.DriverCount()) {
        throw runtime_error("Нет такого водителя.");
    }
    dispatcher.GetDriver(number - 1)->FinishOrder();
}

void RunDemo() {
    TaxiCentralDispatcher dispatcher;
    dispatcher.AddDriver("Иван", "Lada Vesta", "Economy", 4.7);
    dispatcher.AddDriver("Пётр", "Kia Rio", "Economy", 4.9);
    Passenger anna("Анна", dispatcher);
    Passenger oleg("Олег", dispatcher);
    Passenger maria("Мария", dispatcher);

    cout << "Три пассажира и два водителя. Сначала выбирается рейтинг 4.9." << endl;
    anna.CallTaxi("Economy", "Вокзал", 5);
    oleg.CallTaxi("Economy", "Университет", 3);
    maria.CallTaxi("Economy", "Аэропорт", 20);
    dispatcher.PrintDrivers();
    dispatcher.PrintQueue();
    cout << "Пётр завершает поездку и получает ожидающий заказ Марии." << endl;
    dispatcher.GetDriver(1)->FinishOrder();
    dispatcher.PrintDrivers();
    dispatcher.PrintQueue();
}

int RunApp() {
    TaxiCentralDispatcher dispatcher;
    dispatcher.AddDriver("Иван", "Lada Vesta", "Economy", 4.7);
    dispatcher.AddDriver("Пётр", "Kia Rio", "Economy", 4.9);
    Passenger anna("Анна", dispatcher);
    Passenger oleg("Олег", dispatcher);
    Passenger maria("Мария", dispatcher);
    Array<Passenger*> passengers;
    passengers.push_back(&anna);
    passengers.push_back(&oleg);
    passengers.push_back(&maria);

    while (true) {
        cout << "\n1. Вызвать такси\n2. Завершить поездку\n3. Водители\n"
             << "4. Очередь запросов\n5. Добавить водителя\n6. Пассажиры\n"
             << "7. Отдельная демонстрация\n0. Выход\n";
        try {
            if (cin.peek() == char_traits<char>::eof()) {
                return 0;
            }
            int command = ReadNumber("Выбор: ");
            if (command == 0) {
                return 0;
            }
            if (command == 1) {
                MakeRequest(passengers);
            } else if (command == 2) {
                FinishRide(dispatcher);
            } else if (command == 3) {
                dispatcher.PrintDrivers();
            } else if (command == 4) {
                dispatcher.PrintQueue();
            } else if (command == 5) {
                AddDriver(dispatcher);
            } else if (command == 6) {
                PrintPassengers(passengers);
            } else if (command == 7) {
                RunDemo();
            } else {
                cout << "Нужен номер от 0 до 7." << endl;
            }
        } catch (const exception& error) {
            cout << "Ошибка: " << error.what() << endl;
            if (cin.eof()) {
                return 0;
            }
        }
    }
}
