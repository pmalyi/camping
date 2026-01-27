#include "camping.h"
#include "plot.h"
#include "booking.h"
#include <iostream>

Camping::Camping(const std::string& name_) : name(name_) {}

Camping::~Camping() {
    for (Plot* p : plots) {
        delete p;
    }
    plots.clear();
}

// Старий варіант (без параметрів) додавання ділянки
/*
void Camping::addPlot() {
    int id;
    int size;
    double costPerNight;

    std::cout << "Enter plot id: ";
    std::cin >> id;
    std::cout << "Enter plot size (sqm): ";
    std::cin >> size;
    std::cout << "Enter cost per night: ";
    std::cin >> costPerNight;

    Plot* p = new Plot(id, size, costPerNight);
    addPlot(p);
}*/


// Старий варіант додавання ділянки з переданим вказівником
/*
void Camping::addPlot(Plot* p) {
    plots.push_back(p);
}
*/

// Новий варіант додавання ділянки з автоматично згенерованим id
void Camping::addPlot() {
    int size;
    double costPerNight;

    std::cout << "Enter plot size (sqm): ";
    std::cin >> size;
    std::cout << "Enter cost per night: ";
    std::cin >> costPerNight;

    // id генерується автоматично
    Plot* p = new Plot(nextId++, size, costPerNight);
    addPlot(p);
}

// Новий варіант додавання ділянки з переданим вказівником

void Camping::addPlot(Plot* p) {
    // Ідентифікатор переданого об'єкта ігнорується — створюємо новий Plot з тим самим розміром і ціною
    Plot* newP = new Plot(nextId++, p->getSize(), p->getCostPerNight());
    delete p; // видаляємо переданий об'єкт, оскільки Camping повинен створювати ділянки динамічно
    plots.push_back(newP);
}


// Новий варіант бронювання ділянки з вказаним id
bool Camping::book(int from, int to, const std::vector<std::string>& visitors) {
    for (Plot* p : plots) {
        if (p->bookingPossible(from, to, static_cast<int>(visitors.size()))) {
            Booking b(from, to, visitors, p->getCostPerNight());
            p->book(b);
            std::cout << "Booking confirmed. Plot ID: " << p->getId() << "\n";
            return true;
        }
    }
    return false; //ділянки з таким ID не знайдено
}

// Старий варіант бронювання ділянки з вказаним id
bool Camping::book(int plotId, int from, int to, const std::vector<std::string>& visitors) {
    for (Plot* p : plots) {
        if (p->getId() == plotId) {
            if (!p->bookingPossible(from, to, static_cast<int>(visitors.size()))) {
                return false;
            }
            Booking b(from, to, visitors, p->getCostPerNight());
            p->book(b);
            return true;
        }
    }
    return false; // не знайдено підходящу ділянку
}



void Camping::display() const {
    std::cout << "Camping: " << name << "\n";
    for (const Plot* p : plots) {
        std::cout << "Plot ID: " << p->getId()
                  << " | Size: " << p->getSize()
                  << " | Bookings: " << p->getBookings().size()
                  << "\n";
    }
}


// Новий (розширений) варіант виведення: вивести лише ділянки, які вільні в періоді [from,to)
void Camping::display(int from, int to) const {
    std::cout << "Camping: " << name << " | free plots for period [" << from << "," << to << "):\n";
    for (const Plot* p : plots) {
        // перевіряємо вільність за періодом (перевірка кількості гостей не потрібна — передаємо 0)
        if (p->bookingPossible(from, to, 0)) {
            std::cout << "Plot ID: " << p->getId()
                      << " | Size: " << p->getSize()
                      << " | Bookings: " << p->getBookings().size()
                      << "\n";;
                      
        }
    }
}