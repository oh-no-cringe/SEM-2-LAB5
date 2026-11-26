#include "factory.h"
#include "economy.h"
#include "comfort.h"
#include "business.h"

using namespace std;

unique_ptr<Taxi> TaxiFactory::Create(string type) {
    if (type == "Economy") {
        return make_unique<Economy>();
    }
    if (type == "Comfort") {
        return make_unique<Comfort>();
    }
    if (type == "Business") {
        return make_unique<Business>();
    }
    return nullptr;
}
