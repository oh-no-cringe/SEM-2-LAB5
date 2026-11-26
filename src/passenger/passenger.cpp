#include "passenger.h"
#include <iostream>

using namespace std;

void Passenger::CallTaxi(string type, string destination, int distance) {
    Request request;
    request.to = destination;
    request.Type = type;
    request.distance = distance;
    request.passenger = this;
    dispatcher->RequestRide(request);
}

void Passenger::OnTaxiAssigned(string driver, string model, int price) {
    status = "OnRide";
    cout << "Пассажир: " << name << endl;
    cout << "Водитель: " << driver << ", машина: " << model << endl;
    cout << "Стоимость: " << price << " руб." << endl;
}

void Passenger::OnWait() {
    status = "Waiting";
    cout << name << ": свободной машины нужного тарифа нет. Запрос в очереди." << endl;
}

void Passenger::OnFinish() {
    status = "Free";
    cout << name << ": поездка завершена." << endl;
}
