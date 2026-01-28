#include "plot.h"
#include <algorithm>

Plot::Plot(int id_, int size_, double costPerNight_, const std::vector<Feature>& features_)
        : id(id_), size(size_), costPerNight(costPerNight_), features(features_) {}

bool Plot::bookingPossible(int from, int to, int visitors, const std::vector<Feature>& requiredFeatures) const {
    if (from >= to) return false; // Некоректний період бронювання
    if (visitors * 4 > size) return false; // Перевірка на кількість відвідувачів
    // Перевірка на перетин з існуючими бронюваннями
    for (const auto& b : bookings) {
        int bf = b.getFrom();
        int bt = b.getTo();
        if (!(to <= bf || from >= bt)) {
            return false;
        }
    }
    // Перевірка наявності всіх requiredFeatures
    for (const auto& req : requiredFeatures) {
        if (std::find(features.begin(), features.end(), req) == features.end())
            return false;
    }
    return true;
}

void Plot::book(const Booking& b) {
    if (bookingPossible(b.getFrom(), b.getTo(), b.getVisitorsCount())) {
        bookings.push_back(b);
    }
}

