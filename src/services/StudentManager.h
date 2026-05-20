#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include <map>
#include <memory>
#include <vector>
#include <string>
#include "../models/Student.h"

class StudentManager {
private:
    std::map<int, std::shared_ptr<Student>> students;

public:
    void add(std::shared_ptr<Student> s);
    void remove(int id);

    std::shared_ptr<Student> findById(int id) const;
    std::vector<std::shared_ptr<Student>> getAll() const;

    std::vector<std::shared_ptr<Student>> findByName(const std::string& name) const;
    std::vector<std::shared_ptr<Student>> sortByGpa() const;
    std::vector<std::shared_ptr<Student>> sortByName() const;

    double averageGpa() const;
};

#endif