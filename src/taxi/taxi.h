#ifndef TAXI_H
#define TAXI_H

#include <string>

class Taxi {
public:
    virtual std::string GetType() const = 0;
    virtual int Price(int distance) const = 0;
    virtual ~Taxi();
};

#endif
