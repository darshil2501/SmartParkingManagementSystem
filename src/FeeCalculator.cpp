#include "FeeCalculator.h"
#include <cmath>

namespace FeeCalculator {

long calculateDurationMinutes(std::time_t entry, std::time_t exit) {
    double seconds = std::difftime(exit, entry);
    if (seconds < 0) seconds = 0;
    return static_cast<long>(seconds / 60.0);
}

double calculateFee(const Vehicle& vehicle, long durationMinutes) {
    if (durationMinutes <= 60) {
        return vehicle.getFirstHourRate();
    }

    long remainingMinutes = durationMinutes - 60;
    // Round UP any partial hour, real-world parking billing convention
    long extraHours = static_cast<long>(std::ceil(remainingMinutes / 60.0));

    return vehicle.getFirstHourRate() + (extraHours * vehicle.getPerHourRate());
}

}
