/******************************************************************************
 * Project:      CSC252 Assignment 3 - Group Project
 * Program:      Appointment Class Hierarchy
 * Course:       CSC252 Programming in C++
 *
 * Team Members:
 *   - Marcus Wiggs
 *   - Malachi Uche
 *   - Eduardo Uribe
 *
 * Description:
 *   Implements an abstract Appointment base class and the derived Day and
 *   Monthly classes. The program demonstrates inheritance, pure virtual
 *   functions, overriding, runtime polymorphism, and a vector of base-class
 *   pointers. The user enters a date and the program displays all matching
 *   appointments.
 *
 * Date:         July 2026
 ******************************************************************************/

#include <iostream>
#include <string>
#include <vector>

// =========================================================
// Abstract Base Class: Appointment
// =========================================================
class Appointment {
protected:
    std::string description;
    int year;
    int month;
    int day;

public:
    Appointment(std::string desc, int y, int m, int d)
        : description(desc), year(y), month(m), day(d) {
    }

    virtual ~Appointment() = default;

    // Pure virtual function makes Appointment an abstract class.
    virtual bool occurs_on(int y, int m, int d) const = 0;

    std::string get_description() const {
        return description;
    }
};

// =========================================================
// Derived Class: Day
// =========================================================
class Day : public Appointment {
public:
    Day(std::string desc, int y, int m, int d)
        : Appointment(desc, y, m, d) {
    }

    // A Day appointment requires the year, month, and day to match.
    bool occurs_on(int y, int m, int d) const override {
        return year == y && month == m && day == d;
    }
};

// =========================================================
// Derived Class: Monthly
// =========================================================
class Monthly : public Appointment {
public:
    Monthly(std::string desc, int y, int m, int d)
        : Appointment(desc, y, m, d) {
    }

    // Per the assignment, a Monthly appointment matches by year and day.
    bool occurs_on(int y, int m, int d) const override {
        return year == y && day == d;
    }
};

// =========================================================
// Main Program
// =========================================================
int main() {
    std::vector<Appointment*> appointments;

    appointments.push_back(new Day("See the dentist", 2026, 7, 12));
    appointments.push_back(new Day("Team coding session", 2026, 7, 15));
    appointments.push_back(new Monthly("Pay utility bill", 2026, 5, 12));
    appointments.push_back(new Monthly("Monthly software review", 2026, 7, 12));

    int inputYear;
    int inputMonth;
    int inputDay;

    std::cout << "Enter a date to check appointments (YYYY MM DD): ";

    if (std::cin >> inputYear >> inputMonth >> inputDay) {
        std::cout << "\nAppointments for " << inputMonth << "/"
                  << inputDay << "/" << inputYear << ":\n";
        std::cout << "----------------------------------------\n";

        bool found = false;

        for (const Appointment* appointment : appointments) {
            if (appointment->occurs_on(inputYear, inputMonth, inputDay)) {
                std::cout << "- " << appointment->get_description() << "\n";
                found = true;
            }
        }

        if (!found) {
            std::cout << "No appointments scheduled for this date.\n";
        }
    }
    else {
        std::cout << "Invalid input. Please enter integers for year, month, and day.\n";
    }

    for (Appointment* appointment : appointments) {
        delete appointment;
    }

    return 0;
}
