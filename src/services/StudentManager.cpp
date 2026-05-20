#include "StudentManager.h"
#include "Exceptions.h"

void StudentManager::add(std::shared_ptr<Student> s) {
    if (students.find(s->getId()) != students.end()) {
        throw DuplicateIDException(s->getId());
    }

    for (auto& p : students) {
        if (p.second->getName() == s->getName()) {
            throw DuplicateNameException(s->getName());
        }
    }

    students[s->getId()] = s;
}

void StudentManager::remove(int id) {
    if (students.find(id) == students.end()) {
        throw StudentNotFoundException(id);
    }

    students.erase(id);
}

std::shared_ptr<Student> StudentManager::findById(int id) const {
    auto it = students.find(id);

    if (it != students.end()) {
        return it->second;
    }

    throw StudentNotFoundException(id);
}

std::vector<std::shared_ptr<Student>> StudentManager::getAll() const {
    std::vector<std::shared_ptr<Student>> res;

    for (auto& p : students) {
        res.push_back(p.second);
    }

    return res;
}