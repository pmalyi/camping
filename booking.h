#pragma once

#include <string>
#include <vector>

class Booking {

    int from;
    int to;
    std::vector<std::string> visitors;
    double cost;
    bool payed;

public:
    Booking(int from_, int to_, const std::vector<std::string>& visitors_, double costPerNight);

    void setPayed(bool value) { payed = value; };

    // Geters для перевірок бронювань
    int getFrom() const { return from; }
    int getTo() const { return to; }
    int getVisitorsCount() const { return static_cast<int>(visitors.size()); }
    const std::vector<std::string>& getVisitors() const { return visitors; }
    double getCost() const { return cost; }
    bool isPayed() const { return payed; }
};
