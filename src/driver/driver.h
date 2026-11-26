#ifndef DRIVER_H
#define DRIVER_H

#include <memory>

#include "../colleague/colleague.h"
#include "../taxi/taxi.h"
#include "../request/request.h"

class Driver : public Colleague {
private:
    std::string model;
    double rating;
    std::unique_ptr<Taxi> taxi;
    Request current;

public:
    Driver(std::string n, std::string car, double r, std::unique_ptr<Taxi> t, ITaxiDispatcher& disp);
    ~Driver() override = default;
    Driver(const Driver&) = delete;
    Driver& operator=(const Driver&) = delete;

    double GetRating() const;
    std::string GetType() const;
    Request GetRequest() const;
    void AcceptRide(const Request& request);
    void FinishOrder();
    void ClearOrder();
    void Print() const;
};

#endif
