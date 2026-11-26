#include "business.h"

using namespace std;

string Business::GetType() const {
    return "Business";
}

int Business::Price(int distance) const {
    return 250 + distance * 50;
}
