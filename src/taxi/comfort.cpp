#include "comfort.h"

using namespace std;

string Comfort::GetType() const {
    return "Comfort";
}

int Comfort::Price(int distance) const {
    return 150 + distance * 30;
}
