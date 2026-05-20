#include "PhDStudent.h"
#include <iostream>

PhDStudent::PhDStudent(const std::string& name, int id, float gpa, const std::string& supervisor, int yearOfStudy)
    : Student(name, id, gpa), supervisor(supervisor), yearOfStudy(yearOfStudy) {
}

void PhDStudent::display() const {
    std::cout << "[Doctorat] ID: " << id
              << " | Nom: " << name
              << " | GPA: " << gpa
              << " | Encadrant: " << supervisor
              << " | Annee: " << yearOfStudy
              << " | Bourse: " << computeScholarship()
              << " EUR\n";
}

std::string PhDStudent::getType() const {
    return "Doctorat";
}

std::string PhDStudent::getDetails() const {
    return supervisor + " | Annee " + std::to_string(yearOfStudy);
}

double PhDStudent::computeScholarship() const {
    return 1200;
}

std::string PhDStudent::getSupervisor() const {
    return supervisor;
}

int PhDStudent::getYearOfStudy() const {
    return yearOfStudy;
}