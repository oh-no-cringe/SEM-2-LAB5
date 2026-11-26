#ifndef REQUEST_H
#define REQUEST_H

#include <iostream>
#include <string>

class Passenger;

struct Request {
    std::string to;
    std::string Type;
    int distance = 0;
    Passenger* passenger = nullptr;
};

std::ostream& operator<<(std::ostream& output, const Request& request);

#endif
