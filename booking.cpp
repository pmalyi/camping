#include "booking.h"

Booking::Booking(int from_, int to_, const std::vector<std::string>& visitors_, double costPerNight)
    : from(from_), to(to_), visitors(visitors_), cost((to_ - from_) * costPerNight), payed(false){}

