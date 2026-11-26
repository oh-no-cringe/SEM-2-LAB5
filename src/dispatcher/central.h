#ifndef CENTRAL_DISPATCHER_H
#define CENTRAL_DISPATCHER_H

#include "dispatcher.h"
#include "../driver/driver.h"
#include "../structures/array.h"
#include "../structures/queue.h"

class TaxiCentralDispatcher : public ITaxiDispatcher {
private:
    Array<Driver*> drivers;
    Queue<Request> waiting;
    int waiting_count = 0;

    Driver* FindDriver(std::string type) const;
    bool HasDriver(Driver* driver) const;
    void CheckQueue();

public:
    ~TaxiCentralDispatcher();
    bool AddDriver(std::string name, std::string model, std::string type, double rating);
    Driver* GetDriver(int index) const;
    int DriverCount() const;
    int WaitingCount() const;
    void PrintDrivers() const;
    void PrintQueue() const;

    void RequestRide(const Request& request) override;
    void NotifyDriverFree(Driver* driver) override;
    void CompleteRide(Driver* driver) override;
};

#endif
