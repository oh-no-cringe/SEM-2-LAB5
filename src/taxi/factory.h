#ifndef TAXI_FACTORY_H
#define TAXI_FACTORY_H

#include "taxi.h"
#include <memory>

class TaxiFactory {
public:
    static std::unique_ptr<Taxi> Create(std::string type);
};

#endif
