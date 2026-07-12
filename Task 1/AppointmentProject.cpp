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
 *   This program demonstrates inheritance, abstract classes, pure virtual
 *   functions, runtime polymorphism, and vectors of base-class pointers.
 *
 *   The user enters a date, and the program displays all appointments that
 *   occur on that date.
 *
 * Date:         July 12, 2026
 ******************************************************************************/

#include <iostream>
#include <string>
#include <vector>

// =========================================================
// Abstract Base Class: Appointment
// =========================================================
class Appointment {
protected:
    // Protected access allows derived classes to access these variables directly if needed
    std::string description;
    int year;
    int month;
    int day;

public:
    // Base constructor to initialize appointment details
    Appointment(std::string desc, int y, int m, int d)
        : description(desc), year(y), month(m), day(d) {
    }

    // Virtual destructor ensures proper cleanup of derived objects 
    // when deleted via a base class pointer
    virtual ~Appointment() = default;

    // Pure virtual function makes Appointment an abstract class
    virtual bool occurs_on(int y, int m, int d) const = 0;

    // Getter to retrieve the appointment description
    std::string get_description() const {
        return description;
    }
};

// =========================================================
// Derived Class: Day
// =========================================================
class Day : public Appointment {
public:
    // Constructor delegates initialization to the base class constructor
    Day(std::string desc, int y, int m, int d)
        : Appointment(desc, y, m, d) {
    }

    // Override occurs_on: for a 'Day' appointment, all three fields must match
    bool occurs_on(int y, int m, int d) const override {
        return (year == y && month == m && day == d);
    }
};

// =========================================================
// Derived Class: Monthly
// =========================================================
class Monthly : public Appointment {
public:
    // Constructor delegates initialization to the base class constructor
    Monthly(std::string desc, int y, int m, int d)
        : Appointment(desc, y, m, d) {
    }

    // Override occurs_on: per instructions, only day and year must match
    bool occurs_on(int y, int m, int d) const override {
        return (day == d && year == y);
    }
};

// =========================================================
// Main Function: Testing the Hierarchy (Problem 1 Requirement)
// =========================================================
int main() {
    // Fill in a vector of Appointment pointers
    std::vector<Appointment*> appointments;

    // Populate with a mixture of Day and Monthly appointments
    appointments.push_back(new Day("See the dentist", 2026, 7, 12));
    appointments.push_back(new Day("Team coding session", 2026, 7, 15));
    appointments.push_back(new Monthly("Pay utility bill", 2026, 5, 12));
    appointments.push_back(new Monthly("Monthly software review", 2026, 7, 12));

    int input_year, input_month, input_day;

    // Have the user enter a date
    std::cout << "Enter a date to check appointments (YYYY MM DD): ";
    if (std::cin >> input_year >> input_month >> input_day) {
        std::cout << "\nAppointments for " << input_month << "/" << input_day << "/" << input_year << ":\n";
        std::cout << "----------------------------------------\n";

        bool found = false;

        // Iterate through the vector and print appointments that happen on that date
        for (const auto& appt : appointments) {
            if (appt->occurs_on(input_year, input_month, input_day)) {
                std::cout << "- " << appt->get_description() << "\n";
                found = true;
            }
        }

        if (!found) {
            std::cout << "No appointments scheduled for this date.\n";
        }
    }
    else {
        std::cout << "Invalid input. Please enter integers for Year Month Day.\n";
    }

    // Free the dynamically allocated memory to prevent memory leaks
    for (auto& appt : appointments) {
        delete appt;
    }
    appointments.clear();

    return 0;
}