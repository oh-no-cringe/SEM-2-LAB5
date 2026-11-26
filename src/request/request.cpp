#include "request.h"
#include "../passenger/passenger.h"

using namespace std;

ostream& operator<<(ostream& output, const Request& request) {
    if (request.passenger != nullptr) {
        output << request.passenger->GetName() << ": ";
    }
    output << request.to
           << ", " << request.Type << ", " << request.distance << " км";
    return output;
}
