#include "economy.h"

using namespace std;

string Economy::GetType() const {
    return "Economy";
}

int Economy::Price(int distance) const {
    return 100 + distance * 20;
}
