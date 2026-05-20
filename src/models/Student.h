#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
protected:
    std::string name;
    int id;
    float gpa;

public:
    Student(const std::string& name, int id, float gpa);
    virtual ~Student() = default;

    std::string getName() const;
    int getId() const;
    float getGpa() const;

    void setName(const std::string& n);
    void setGpa(float g);

    virtual void display() const = 0;
    virtual std::string getType() const = 0;
    virtual std::string getDetails() const { return ""; }
    virtual double computeScholarship() const = 0;
};

#endif