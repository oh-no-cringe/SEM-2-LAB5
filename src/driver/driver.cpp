#include "driver.h"
#include "../passenger/passenger.h"
#include <iostream>
#include <utility>

using namespace std;

Driver::Driver(string n, string car, double r, unique_ptr<Taxi> t, ITaxiDispatcher& disp)
    : Colleague(n, disp), model(car), rating(r), taxi(std::move(t)) {
}


double Driver::GetRating() const {
    return rating;
}

string Driver::GetType() const {
    return taxi->GetType();
}

Request Driver::GetRequest() const {
    return current;
}

void Driver::AcceptRide(const Request& request) {
    current = request;
    status = "OnRide";
    cout << "Заказ: " << request.to << ", тариф: " << request.Type << endl;
    current.passenger->OnTaxiAssigned(name, model, taxi->Price(request.distance));
}

void Driver::FinishOrder() {
    dispatcher->CompleteRide(this);
}

void Driver::ClearOrder() {
    current = Request{};
    status = "Free";
}

void Driver::Print() const {
    cout << name << " | " << model << " | " << GetType()
         << " | рейтинг: " << rating << " | " << status;
    if (status == "OnRide") {
        cout << " | пассажир: " << current.passenger->GetName()
             << " | адрес: " << current.to;
    }
    cout << endl;
}
