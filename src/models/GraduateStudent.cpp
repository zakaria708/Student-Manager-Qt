#include "GraduateStudent.h"
#include <iostream>

GraduateStudent::GraduateStudent(const std::string& name, int id, float gpa, const std::string& researchTopic)
    : Student(name, id, gpa), researchTopic(researchTopic) {
}

void GraduateStudent::display() const {
    std::cout << "[Master] ID: " << id
              << " | Nom: " << name
              << " | GPA: " << gpa
              << " | Sujet: " << researchTopic
              << " | Bourse: " << computeScholarship()
              << " EUR\n";
}

std::string GraduateStudent::getType() const {
    return "Master";
}

std::string GraduateStudent::getDetails() const {
    return researchTopic;
}

double GraduateStudent::computeScholarship() const {
    return 800;
}