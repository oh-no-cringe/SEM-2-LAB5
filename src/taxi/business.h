#ifndef BUSINESS_H
#define BUSINESS_H

#include "taxi.h"

class Business : public Taxi {
public:
    std::string GetType() const override;
    int Price(int distance) const override;
};

#endif
