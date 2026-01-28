#include "camping.h"
#include "plot.h"
#include "booking.h"
#include "feature.h"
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
    int n;
    std::vector<Feature> features;

    std::cout << "Enter plot size (sqm): ";
    std::cin >> size;
    std::cout << "Enter cost per night: ";
    std::cin >> costPerNight;

    std::cout << "Enter number of features: ";
    std::cin >> n; // кількість особливостей
    for (int i = 0; i < n; ++i) {
        int f; // тимчасова змінна для введення особливості
        std::cout << "Enter feature (0=Power, 1=Water, 2=Riverside): ";
        std::cin >> f;
        features.push_back(static_cast<Feature>(f)); // додаємо особливість до вектора
    }
    // Створюємо ділянку з автоматично згенерованим id
    Plot* p = new Plot(nextId++, size, costPerNight, features);
    addPlot(p);
}

// Новий варіант додавання ділянки з переданим вказівником

void Camping::addPlot(Plot* p) {
    // створюємо нову ділянку з автоматично згенерованим id на основі переданого об'єкта
    Plot* newP = new Plot(nextId++, p->getSize(), p->getCostPerNight(), p->getFeatures());
    delete p; // видаляємо переданий об'єкт, оскільки Camping повинен створювати ділянки динамічно
    plots.push_back(newP);
}


// Новий варіант бронювання ділянки з вказаним id
bool Camping::book(int from, int to, const std::vector<std::string>& visitors, const std::vector<Feature>& requiredFeatures) {
    for (Plot* p : plots) {
        if (p->bookingPossible(from, to, static_cast<int>(visitors.size()), requiredFeatures)) {
            Booking b(from, to, visitors, p->getCostPerNight());
            p->book(b);
            std::cout << "Booking confirmed. Plot ID: " << p->getId() << "\n";
            return true;
        }
    }
    return false;  // не знайдено підходящу ділянку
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
    return false;  //ділянки з таким ID не знайдено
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
                      << " | Features: ";
            // Вивід особливостей
            const auto& features = p->getFeatures();
            for (size_t i = 0; i < features.size(); ++i) {
                switch (features[i]) {
                    case Feature::Power: std::cout << "Power"; break;  
                    case Feature::Water: std::cout << "Water"; break;
                    case Feature::Riverside: std::cout << "Riverside"; break;
                }
                if (i + 1 < features.size()) std::cout << ", "; // кома між особливостями
            }
            std::cout << "\n";

        }
    }
}

// Створення нагадувань про неоплачені бронювання, що вже завершилися
void Camping::createReminders(int today) const {
    for (const Plot* p : plots) {  // ітеруємося по всіх ділянках
        for (const Booking& b : p->getBookings()) { // ітеруємося по всіх бронюваннях ділянки
            if (!b.isPayed() && b.getTo() < today) { // перевіряємо умови нагадування
                std::cout << "Reminder: Plot ID: " << p->getId()
                          << " | Cost: " << b.getCost()
                          << " | Guest: ";
                if (!b.getVisitors().empty())
                    std::cout << b.getVisitors()[0];
                else
                    std::cout << "(no guest)";
                std::cout << std::endl;
            }
        }
    }
}