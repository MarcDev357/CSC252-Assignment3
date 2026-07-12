/******************************************************************************
 * Project:      CSC252 Assignment 3 - Group Project
 * Program:      Person Class Hierarchy
 * Course:       CSC252 Programming in C++
 *
 * Team Members:
 *   - Marcus Wiggs
 *   - Malachi Uche
 *   - Eduardo Uribe
 *
 * Description:
 *   This program demonstrates inheritance, virtual functions, function
 *   overriding, and runtime polymorphism using a hierarchy of Person,
 *   Student, Employee, Faculty, and Staff classes.
 *
 * Date:         July 2026
 ******************************************************************************/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Base class
class Person
{
private:
    string name;
    string phoneNumber;
    string emailAddress;

public:
    Person(string personName, string phone, string email)
    {
        name = personName;
        phoneNumber = phone;
        emailAddress = email;
    }

    virtual string toString() const
    {
        return "Person named " + name +
               " has phone number " + phoneNumber +
               " and can be reached at " + emailAddress;
    }

    virtual ~Person()
    {
    }
};

// Student subclass
class Student : public Person
{
private:
    string yearInCollege;

public:
    Student(string name, string phone, string email, string year)
        : Person(name, phone, email)
    {
        yearInCollege = year;
    }

    string toString() const override
    {
        return Person::toString() + " is in the " + yearInCollege + " year";
    }
};

// Employee subclass
class Employee : public Person
{
private:
    double salary;

public:
    Employee(string name, string phone, string email, double employeeSalary)
        : Person(name, phone, email)
    {
        salary = employeeSalary;
    }

    string toString() const override
    {
        return Person::toString() + " earns " + to_string(salary) + " annually";
    }
};

// Faculty subclass
class Faculty : public Employee
{
private:
    string title;

public:
    Faculty(string name, string phone, string email, double salary, string facultyTitle)
        : Employee(name, phone, email, salary)
    {
        title = facultyTitle;
    }

    string toString() const override
    {
        return Employee::toString() + " is a/an " + title;
    }
};

// Staff subclass
class Staff : public Employee
{
private:
    string role;

public:
    Staff(string name, string phone, string email, double salary, string staffRole)
        : Employee(name, phone, email, salary)
    {
        role = staffRole;
    }

    string toString() const override
    {
        return Employee::toString() + " handles " + role;
    }
};

int main()
{
    vector<Person*> people;

    people.push_back(new Person("Susan", "800-555-1212", "susan@quirkymail.com"));
    people.push_back(new Student("Jerry", "123-456-7890", "jerjer@nat.edu", "sophomore"));
    people.push_back(new Employee("Larry", "333-444-5555", "larry@threestooges.org", 123456.00));
    people.push_back(new Faculty("Linda", "987-654-3210", "lindalou@whoknew.edu", 150000.00, "adjunct professor"));
    people.push_back(new Staff("Jane", "567-123-6565", "jane@whizkid.com", 100000.00, "registration"));

    cout << "Task 2 - Person Class Hierarchy Test" << endl;
    cout << "------------------------------------" << endl;

    for (Person* person : people)
    {
        cout << person->toString() << endl;
    }

    for (Person* person : people)
    {
        delete person;
    }

    return 0;
}
