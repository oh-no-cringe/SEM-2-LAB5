#ifndef COLLEAGUE_H
#define COLLEAGUE_H

#include <string>
#include "../dispatcher/dispatcher.h"

class Colleague {
protected:
    std::string name;
    std::string status = "Free";
    ITaxiDispatcher* dispatcher;

public:
    Colleague(std::string n, ITaxiDispatcher& disp) : name(n), dispatcher(&disp) {
    }

    std::string GetName() const {
        return name;
    }

    std::string GetStatus() const {
        return status;
    }

    virtual ~Colleague() = default;
};

#endif
