#include "central.h"
#include "../passenger/passenger.h"
#include "../taxi/factory.h"
#include <cmath>
#include <memory>
#include <utility>
#include <iostream>

using namespace std;

TaxiCentralDispatcher::~TaxiCentralDispatcher() {
    for (int i = 0; i < drivers.length(); ++i) {
        Driver* temp = drivers.get(i);
        delete temp;
    }
}

bool TaxiCentralDispatcher::AddDriver(string name, string model, string type, double rating) {
    if (name.find_first_not_of(" \t\r\n") == string::npos ||
        model.find_first_not_of(" \t\r\n") == string::npos ||
        !isfinite(rating) || rating < 0 || rating > 5) {
        cout << "Нужны имя, модель и рейтинг от 0 до 5." << endl;
        return false;
    }
    for (int i = 0; i < drivers.length(); ++i) {
        if (drivers.get(i)->GetName() == name) {
            cout << "Водитель с таким именем уже есть." << endl;
            return false;
        }
    }
    unique_ptr<Taxi> taxi = TaxiFactory::Create(type);
    if (taxi == nullptr) {
        cout << "Тарифы: Economy, Comfort, Business." << endl;
        return false;
    }
    unique_ptr<Driver> new_driver = make_unique<Driver>(name, model, rating, std::move(taxi), *this);
    drivers.push_back(new_driver.get());
    new_driver.release();
    CheckQueue();
    return true;
}

Driver* TaxiCentralDispatcher::FindDriver(string type) const {
    Driver* best = nullptr;
    for (int i = 0; i < drivers.length(); ++i) {
        Driver* driver = drivers.get(i);
        if (driver->GetStatus() == "Free" && driver->GetType() == type) {
            if (best == nullptr || driver->GetRating() > best->GetRating()) {
                best = driver;
            }
        }
    }
    return best;
}

bool TaxiCentralDispatcher::HasDriver(Driver* driver) const {
    for (int i = 0; i < drivers.length(); ++i) {
        if (drivers.get(i) == driver) {
            return true;
        }
    }
    return false;
}

void TaxiCentralDispatcher::RequestRide(const Request& request) {
    if (request.passenger == nullptr) {
        cout << "В запросе не указан пассажир." << endl;
        return;
    }
    if (request.passenger->GetStatus() != "Free") {
        cout << "У пассажира уже есть активный запрос или поездка." << endl;
        return;
    }
    if (request.to.find_first_not_of(" \t\r\n") == string::npos ||
        request.distance < 1 || request.distance > 1000) {
        cout << "Укажи адрес и расстояние от 1 до 1000 км." << endl;
        return;
    }
    if (request.Type != "Economy" && request.Type != "Comfort" && request.Type != "Business") {
        cout << "Тарифы: Economy, Comfort, Business." << endl;
        return;
    }
    CheckQueue();
    Driver* driver = FindDriver(request.Type);
    if (driver != nullptr) {
        driver->AcceptRide(request);
    } else {
        waiting.push(request);
        ++waiting_count;
        request.passenger->OnWait();
    }
}

void TaxiCentralDispatcher::CheckQueue() {
    int count = waiting_count;
    for (int i = 0; i < count; ++i) {
        Request request = waiting.pop();
        --waiting_count;
        Driver* driver = FindDriver(request.Type);
        if (driver != nullptr) {
            driver->AcceptRide(request);
        } else {
            waiting.push(request);
            ++waiting_count;
        }
    }
}

void TaxiCentralDispatcher::CompleteRide(Driver* driver) {
    if (!HasDriver(driver) || driver->GetStatus() != "OnRide") {
        cout << "У водителя нет активной поездки." << endl;
        return;
    }
    Request request = driver->GetRequest();
    request.passenger->OnFinish();
    driver->ClearOrder();
    NotifyDriverFree(driver);
}

void TaxiCentralDispatcher::NotifyDriverFree(Driver* driver) {
    if (HasDriver(driver) && driver->GetStatus() == "Free") {
        CheckQueue();
    }
}

Driver* TaxiCentralDispatcher::GetDriver(int index) const {
    return drivers.get(index);
}

int TaxiCentralDispatcher::DriverCount() const {
    return drivers.length();
}

int TaxiCentralDispatcher::WaitingCount() const {
    return waiting_count;
}

void TaxiCentralDispatcher::PrintDrivers() const {
    for (int i = 0; i < drivers.length(); ++i) {
        cout << i + 1 << ". ";
        drivers.get(i)->Print();
    }
}

void TaxiCentralDispatcher::PrintQueue() const {
    cout << "Ожидающих запросов: " << waiting_count << endl;
    waiting.print();
}
