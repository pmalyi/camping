#pragma once
#include "booking.h"
#include "feature.h"
#include <vector>
#include <string>

class Plot {
    int id;
    int size; // в квадратних метрах
    double costPerNight;
    std::vector<Booking> bookings;
    std::vector<Feature> features; // вектор особливостей ділянки

public:
    Plot(int id_, int size_, double costPerNight_, const std::vector<Feature>& features_);

    bool bookingPossible(int from, int to, int visitors, const std::vector<Feature>& requiredFeatures = {}) const;

    void book(const Booking& b);

    // Додаткові допоміжні методи
    int getId() const { return id; }
    int getSize() const { return size; }
    double getCostPerNight() const { return costPerNight; }
    const std::vector<Booking>& getBookings() const { return bookings; }
    const std::vector<Feature>& getFeatures() const { return features; }
};