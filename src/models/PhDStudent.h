#ifndef PHDSTUDENT_H
#define PHDSTUDENT_H

#include "Student.h"

class PhDStudent : public Student {
private:
    std::string supervisor;
    int yearOfStudy;

public:
    PhDStudent(const std::string& name, int id, float gpa, const std::string& supervisor, int yearOfStudy);

    void display() const override;
    std::string getType() const override;
    std::string getDetails() const override;
    double computeScholarship() const override;

    std::string getSupervisor() const;
    int getYearOfStudy() const;
};

#endif