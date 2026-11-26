#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "../request/request.h"

class Driver;

class ITaxiDispatcher {
public:
    virtual void RequestRide(const Request& request) = 0;
    virtual void NotifyDriverFree(Driver* driver) = 0;
    virtual void CompleteRide(Driver* driver) = 0;
    virtual ~ITaxiDispatcher() = default;
};

#endif
