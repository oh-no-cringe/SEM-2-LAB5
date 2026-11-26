#ifndef COMFORT_H
#define COMFORT_H

#include "taxi.h"

class Comfort : public Taxi {
public:
    std::string GetType() const override;
    int Price(int distance) const override;
};

#endif
