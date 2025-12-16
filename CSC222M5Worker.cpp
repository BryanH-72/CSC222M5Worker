// Custom Exception Classes
#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// Custom exception for invalid employee number
class InvalidEmployeeNumber : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Employee number must be between 0 and 9999.";
    }
};

// Custom exception for invalid shift
class InvalidShift : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Shift must be 1 (day) or 2 (night).";
    }
};

// Custom exception for invalid pay rate
class InvalidPayRate : public exception {
public:
    const char* what() const noexcept override {
        return "Error: Pay rate cannot be negative.";
    }
};

// Employee Class
class Employee {
protected:
    string name;
    int empNumber;
    string hireDate;

public:
    Employee() : name(""), empNumber(0), hireDate("") {}

    Employee(string n, int num, string date) {
        name = n;
        setEmpNumber(num);
        hireDate = date;
    }

    void setEmpNumber(int num) {
        if (num < 0 || num > 9999) {
            throw InvalidEmployeeNumber();
        }
        empNumber = num;
    }

    void setName(string n) { name = n; }
    void setHireDate(string date) { hireDate = date; }

    string getName() const { return name; }
    int getEmpNumber() const { return empNumber; }
    string getHireDate() const { return hireDate; }

    virtual void printInfo() const {
        cout << "Name: " << name << endl;
        cout << "Employee Number: " << empNumber << endl;
        cout << "Hire Date: " << hireDate << endl;
    }
};

// ProductionWorker Class
class ProductionWorker : public Employee {
private:
    int shift;
    double hourlyPayRate;

public:
    ProductionWorker() : Employee(), shift(1), hourlyPayRate(0.0) {}

    ProductionWorker(string n, int num, string date, int sh, double rate)
        : Employee(n, num, date) {
        setShift(sh);
        setHourlyPayRate(rate);
    }

    void setShift(int sh) {
        if (sh != 1 && sh != 2) {
            throw InvalidShift();
        }
        shift = sh;
    }

    void setHourlyPayRate(double rate) {
        if (rate < 0) {
            throw InvalidPayRate();
        }
        hourlyPayRate = rate;
    }

    int getShift() const { return shift; }
    double getHourlyPayRate() const { return hourlyPayRate; }

    void printInfo() const override {
        Employee::printInfo();
        cout << "Shift: " << (shift == 1 ? "Day" : "Night") << endl;
        cout << "Hourly Pay Rate: $" << hourlyPayRate << endl;
    }
};

// ShiftSupervisor Class
class ShiftSupervisor : public Employee {
private:
    double annualSalary;
    double annualBonus;

public:
    ShiftSupervisor() : Employee(), annualSalary(0.0), annualBonus(0.0) {}

    ShiftSupervisor(string n, int num, string date, double salary, double bonus)
        : Employee(n, num, date) {
        setAnnualSalary(salary);
        setAnnualBonus(bonus);
    }

    void setAnnualSalary(double salary) {
        if (salary < 0) throw runtime_error("Salary cannot be negative");
        annualSalary = salary;
    }

    void setAnnualBonus(double bonus) {
        if (bonus < 0) throw runtime_error("Bonus cannot be negative");
        annualBonus = bonus;
    }

    void printInfo() const override {
        Employee::printInfo();
        cout << "Annual Salary: $" << annualSalary << endl;
        cout << "Annual Bonus: $" << annualBonus << endl;
    }
};

// TeamLeader Class
class TeamLeader : public ProductionWorker {
private:
    double monthlyBonus;
    int requiredTrainingHours;
    int attendedTrainingHours;

public:
    TeamLeader() : ProductionWorker(), monthlyBonus(0.0),
        requiredTrainingHours(0), attendedTrainingHours(0) {
    }

    TeamLeader(string n, int num, string date, int sh, double rate,
        double bonus, int reqHours, int attHours)
        : ProductionWorker(n, num, date, sh, rate) {
        setMonthlyBonus(bonus);
        setRequiredTrainingHours(reqHours);
        setAttendedTrainingHours(attHours);
    }

    void setMonthlyBonus(double bonus) {
        if (bonus < 0) throw runtime_error("Bonus cannot be negative");
        monthlyBonus = bonus;
    }

    void setRequiredTrainingHours(int hours) {
        if (hours < 0) throw runtime_error("Training hours cannot be negative");
        requiredTrainingHours = hours;
    }

    void setAttendedTrainingHours(int hours) {
        if (hours < 0) throw runtime_error("Attended hours cannot be negative");
        attendedTrainingHours = hours;
    }

    void printInfo() const override {
        ProductionWorker::printInfo();
        cout << "Monthly Bonus: $" << monthlyBonus << endl;
        cout << "Required Training Hours: " << requiredTrainingHours << endl;
        cout << "Attended Training Hours: " << attendedTrainingHours << endl;
    }
};

// Client Program
#include <limits>

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void addProductionWorker() {
    string name, hireDate;
    int empNumber, shift;
    double payRate;

    cout << "\n=== Add Production Worker ===" << endl;

    // Get name
    cout << "Enter name: ";
    getline(cin, name);

    // Get employee number with validation
    while (true) {
        try {
            cout << "Enter employee number (0-9999): ";
            cin >> empNumber;
            if (cin.fail()) {
                clearInput();
                throw runtime_error("Invalid input. Please enter a number.");
            }
            clearInput();

            // Test employee number validation
            Employee testEmp;
            testEmp.setEmpNumber(empNumber);
            break;
        }
        catch (const InvalidEmployeeNumber& e) {
            cout << e.what() << endl;
        }
        catch (const runtime_error& e) {
            cout << e.what() << endl;
        }
    }

    // Get hire date
    cout << "Enter hire date (MM/DD/YYYY): ";
    getline(cin, hireDate);

    // Get shift with validation
    while (true) {
        try {
            cout << "Enter shift (1=Day, 2=Night): ";
            cin >> shift;
            if (cin.fail()) {
                clearInput();
                throw runtime_error("Invalid input. Please enter 1 or 2.");
            }
            clearInput();

            // Test shift validation
            ProductionWorker testWorker;
            testWorker.setShift(shift);
            break;
        }
        catch (const InvalidShift& e) {
            cout << e.what() << endl;
        }
        catch (const runtime_error& e) {
            cout << e.what() << endl;
        }
    }

    // Get pay rate with validation
    while (true) {
        try {
            cout << "Enter hourly pay rate: $";
            cin >> payRate;
            if (cin.fail()) {
                clearInput();
                throw runtime_error("Invalid input. Please enter a number.");
            }
            clearInput();

            // Test pay rate validation
            ProductionWorker testWorker;
            testWorker.setHourlyPayRate(payRate);
            break;
        }
        catch (const InvalidPayRate& e) {
            cout << e.what() << endl;
        }
        catch (const runtime_error& e) {
            cout << e.what() << endl;
        }
    }

    // Create and display worker
    ProductionWorker worker(name, empNumber, hireDate, shift, payRate);
    cout << "\n=== Production Worker Record ===" << endl;
    worker.printInfo();
}

void addShiftSupervisor() {
    string name, hireDate;
    int empNumber;
    double salary, bonus;

    cout << "\n=== Add Shift Supervisor ===" << endl;

    cout << "Enter name: ";
    getline(cin, name);

    while (true) {
        try {
            cout << "Enter employee number (0-9999): ";
            cin >> empNumber;
            if (cin.fail()) {
                clearInput();
                throw runtime_error("Invalid input.");
            }
            clearInput();

            Employee testEmp;
            testEmp.setEmpNumber(empNumber);
            break;
        }
        catch (const InvalidEmployeeNumber& e) {
            cout << e.what() << endl;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    cout << "Enter hire date: ";
    getline(cin, hireDate);

    while (true) {
        try {
            cout << "Enter annual salary: $";
            cin >> salary;
            if (cin.fail() || salary < 0) {
                clearInput();
                throw runtime_error("Salary must be non-negative.");
            }
            clearInput();
            break;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    while (true) {
        try {
            cout << "Enter annual bonus: $";
            cin >> bonus;
            if (cin.fail() || bonus < 0) {
                clearInput();
                throw runtime_error("Bonus must be non-negative.");
            }
            clearInput();
            break;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    ShiftSupervisor supervisor(name, empNumber, hireDate, salary, bonus);
    cout << "\n=== Shift Supervisor Record ===" << endl;
    supervisor.printInfo();
}

void addTeamLeader() {
    string name, hireDate;
    int empNumber, shift, reqHours, attHours;
    double payRate, bonus;

    cout << "\n=== Add Team Leader ===" << endl;

    cout << "Enter name: ";
    getline(cin, name);

    while (true) {
        try {
            cout << "Enter employee number (0-9999): ";
            cin >> empNumber;
            if (cin.fail()) {
                clearInput();
                throw runtime_error("Invalid input.");
            }
            clearInput();

            Employee testEmp;
            testEmp.setEmpNumber(empNumber);
            break;
        }
        catch (const InvalidEmployeeNumber& e) {
            cout << e.what() << endl;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    cout << "Enter hire date: ";
    getline(cin, hireDate);

    while (true) {
        try {
            cout << "Enter shift (1=Day, 2=Night): ";
            cin >> shift;
            if (cin.fail()) {
                clearInput();
                throw runtime_error("Invalid input.");
            }
            clearInput();

            ProductionWorker testWorker;
            testWorker.setShift(shift);
            break;
        }
        catch (const InvalidShift& e) {
            cout << e.what() << endl;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    while (true) {
        try {
            cout << "Enter hourly pay rate: $";
            cin >> payRate;
            if (cin.fail()) {
                clearInput();
                throw runtime_error("Invalid input.");
            }
            clearInput();

            ProductionWorker testWorker;
            testWorker.setHourlyPayRate(payRate);
            break;
        }
        catch (const InvalidPayRate& e) {
            cout << e.what() << endl;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    while (true) {
        try {
            cout << "Enter monthly bonus: $";
            cin >> bonus;
            if (cin.fail() || bonus < 0) {
                clearInput();
                throw runtime_error("Bonus must be non-negative.");
            }
            clearInput();
            break;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    while (true) {
        try {
            cout << "Enter required training hours: ";
            cin >> reqHours;
            if (cin.fail() || reqHours < 0) {
                clearInput();
                throw runtime_error("Hours must be non-negative.");
            }
            clearInput();
            break;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    while (true) {
        try {
            cout << "Enter attended training hours: ";
            cin >> attHours;
            if (cin.fail() || attHours < 0) {
                clearInput();
                throw runtime_error("Hours must be non-negative.");
            }
            clearInput();
            break;
        }
        catch (...) {
            cout << "Invalid input. Please try again." << endl;
        }
    }

    TeamLeader leader(name, empNumber, hireDate, shift, payRate,
        bonus, reqHours, attHours);
    cout << "\n=== Team Leader Record ===" << endl;
    leader.printInfo();
}

int main() {
    int choice;

    do {
        cout << "\n=== Factory Employee Management System ===" << endl;
        cout << "1. Add Production Worker" << endl;
        cout << "2. Add Shift Supervisor" << endl;
        cout << "3. Add Team Leader" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter choice: ";

        cin >> choice;
        clearInput();

        try {
            switch (choice) {
            case 1:
                addProductionWorker();
                break;
            case 2:
                addShiftSupervisor();
                break;
            case 3:
                addTeamLeader();
                break;
            case 4:
                cout << "Exiting program. Goodbye!" << endl;
                break;
            default:
                throw runtime_error("Invalid choice. Please enter 1-4.");
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 4);

    return 0;
}