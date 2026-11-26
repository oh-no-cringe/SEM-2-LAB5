#ifndef ECONOMY_H
#define ECONOMY_H

#include "taxi.h"

class Economy : public Taxi {
public:
    std::string GetType() const override;
    int Price(int distance) const override;
};

#endif
