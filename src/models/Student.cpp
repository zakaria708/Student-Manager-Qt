#include "Student.h"
#include "Exceptions.h"

Student::Student(const std::string& name, int id, float gpa) {
    if (id < 1000) {
        throw InvalidIDException(id);
    }

    if (gpa < 0 || gpa > 4) {
        throw InvalidGradeException(gpa);
    }

    this->name = name;
    this->id = id;
    this->gpa = gpa;
}

std::string Student::getName() const {
    return name;
}

int Student::getId() const {
    return id;
}

float Student::getGpa() const {
    return gpa;
}

void Student::setName(const std::string& n) {
    name = n;
}

void Student::setGpa(float g) {
    if (g < 0 || g > 4) {
        throw InvalidGradeException(g);
    }

    gpa = g;
}