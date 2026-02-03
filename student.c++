#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>

class Student {
private:
    // Properties (data/state)
    std::string id;
    std::string fullName;
    std::string program;
    std::vector<std::string> units;
    bool isActive;

public:
    // Constructor
    Student(std::string id,
            std::string fullName,
            std::string program,
            std::vector<std::string> units,
            bool isActive)
        : id(std::move(id)),
          fullName(std::move(fullName)),
          program(std::move(program)),
          units(std::move(units)),
          isActive(isActive) {}

    // Method to enroll a unit
    std::string enrollUnit(const std::string& unitName) {
        if (unitName.empty()) {
            throw std::invalid_argument("Unit name must be a non-empty string.");
        }

        auto it = std::find(units.begin(), units.end(), unitName);
        if (it != units.end()) {
            return fullName + " is already enrolled in " + unitName + ".";
        }

        units.push_back(unitName);
        return fullName + " has been enrolled in " + unitName + ".";
    }

    // Method to drop a unit
    std::string dropUnit(const std::string& unitName) {
        auto it = std::find(units.begin(), units.end(), unitName);
        if (it == units.end()) {
            return unitName + " not found in enrolled units.";
        }

        units.erase(it);
        return fullName + " has dropped " + unitName + ".";
    }

    // Method to get a profile summary
    void getProfile() const {
        std::cout << "ID: " << id << "\n";
        std::cout << "Full Name: " << fullName << "\n";
        std::cout << "Program: " << program << "\n";
        std::cout << "Units: ";
        for (size_t i = 0; i < units.size(); i++) {
            std::cout << units[i];
            if (i < units.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
        std::cout << "Status: " << (isActive ? "Active" : "Inactive") << "\n";
    }
};

int main() {
    // Create a Student object
    Student student(
        "SMA/IT/02573/024",
        "LIVINGSTONE ODUOR",
        "BSc Computer Science",
        {"OOP", "Data Communication", "Statistics"},
        true
    );

    // Example usage
    try {
        std::cout << student.enrollUnit("System Analysis") << "\n";
        std::cout << student.dropUnit("OOP") << "\n";
        student.getProfile();
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
    }

    return 0;
}
