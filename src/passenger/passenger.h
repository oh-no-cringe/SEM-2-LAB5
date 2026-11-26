#ifndef PASSENGER_H
#define PASSENGER_H

#include "../colleague/colleague.h"
#include "../request/request.h"

class Passenger : public Colleague {
public:
    Passenger(std::string n, ITaxiDispatcher& disp) : Colleague(n, disp) {
    }

    void CallTaxi(std::string type, std::string destination, int distance);
    void OnTaxiAssigned(std::string driver, std::string model, int price);
    void OnWait();
    void OnFinish();
};

#endif
