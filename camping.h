#pragma once

#include "plot.h"
#include "booking.h"
#include "feature.h"
#include <vector>
#include <string>


class Camping {
    std::vector<Plot*> plots; // всі ділянки створюються динамічно
    std::string name;
    int nextId = 1; // автоматична генерація унікальних id

public:
    Camping() = default;
    Camping(const std::string& name_); // конструктор з іменем кемпінгу
    ~Camping(); // повинен видаляти усі динамічно створені Plot*

    void addPlot();           // зчитує дані (id ігнорується, генерується автоматично)
    void addPlot(Plot* p);    // зберігає переданий Plot*, але id буде перегенеровано

    // старий варіант: бронює ділянку з id=plotId на період [from,to) для гостей visitors
    // повертає true якщо бронювання пройшло успішно
    bool book(int plotId, int from, int to, const std::vector<std::string>& visitors);

    // новий варіант: бронює першу доступну ділянку на період [from,to) для гостей visitors
    // виводить підтвердження з id заброньованої ділянки, повертає true при успіху
    bool book(int from, int to, const std::vector<std::string>& visitors);

    // Додаємо новий варіант book з requiredFeatures
    bool book(int from, int to, const std::vector<std::string>& visitors, const std::vector<Feature>& requiredFeatures);

    // старий варіант виведення: огляд усіх ділянок: ID, розмір, кількість бронювань
    void display() const;

    // новий варіант виведення: вивести лише ділянки, які вільні в періоді [from,to)
    void display(int from, int to) const; // виводить інформацію про ділянки, які вільні в заданому періоді

    // створює нагадування про бронювання, що починаються сьогодні
    void createReminders(int today) const;
};