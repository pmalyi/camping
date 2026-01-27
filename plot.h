#pragma once
#include "booking.h"
#include <vector>
#include <string>

class Plot {
    int id;
    int size; // квадратні метри
    double costPerNight;
    std::vector<Booking> bookings;
    std::vector<std::string> features; // для завдання 3

public:
    Plot(int id_, int size_, double costPerNight_);

    bool bookingPossible(int from, int to, int visitors) const;

    void book(const Booking& b);

    // Додаткові допоміжні методи (за потреби)
    int getId() const { return id; }
    int getSize() const { return size; }
    double getCostPerNight() const { return costPerNight; }
    const std::vector<Booking>& getBookings() const { return bookings; }
};