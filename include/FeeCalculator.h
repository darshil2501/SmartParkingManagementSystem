#ifndef FEECALCULATOR_H
#define FEECALCULATOR_H

#include <ctime>
#include "Vehicle.h"

namespace FeeCalculator {
    // Returns duration in whole minutes between entry and exit
    long calculateDurationMinutes(std::time_t entry, std::time_t exit);

    // Calculates fee given the vehicle (for its rate) and duration in minutes.
    // Billing rule: first hour flat rate, every subsequent partial hour
    // is rounded UP and billed at the per-hour rate.
    double calculateFee(const Vehicle& vehicle, long durationMinutes);
}

#endif
