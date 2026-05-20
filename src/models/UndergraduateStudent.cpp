#include "UndergraduateStudent.h"
#include <iostream>

UndergraduateStudent::UndergraduateStudent(const std::string& name, int id, float gpa, const std::string& major)
    : Student(name, id, gpa), major(major) {
}

void UndergraduateStudent::display() const {
    std::cout << "[Licence] ID: " << id
              << " | Nom: " << name
              << " | GPA: " << gpa
              << " | Filiere: " << major
              << " | Bourse: " << computeScholarship()
              << " EUR\n";
}

std::string UndergraduateStudent::getType() const {
    return "Licence";
}

std::string UndergraduateStudent::getDetails() const {
    return major;
}

double UndergraduateStudent::computeScholarship() const {
    return 500;
}