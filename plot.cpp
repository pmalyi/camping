#include "plot.h"

Plot::Plot(int id_, int size_, double costPerNight_)
        : id(id_), size(size_), costPerNight(costPerNight_) {}

bool Plot::bookingPossible(int from, int to, int visitors) const {
        if (from >= to) return false;
        // Кожному гостю потрібно 4 кв.м.
        if (visitors * 4 > size) return false;

        // Перевірка на перетин з існуючими бронями.
        for (const auto& b : bookings) {
            int bf = b.getFrom();
            int bt = b.getTo();
            // Перетин, якщо проміжки не є неперекриваючими:
            // немає перетину коли to <= bf або from >= bt
            if (!(to <= bf || from >= bt)) {
                return false;
            }
        }
        return true;
    }

    void Plot::book(const Booking& b) {
        if (bookingPossible(b.getFrom(), b.getTo(), b.getVisitorsCount())) {
            bookings.push_back(b);
        }
    }

    