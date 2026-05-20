#include "PersistenceManager.h"
#include "UndergraduateStudent.h"
#include "GraduateStudent.h"
#include "PhDStudent.h"

#include <fstream>
#include <sstream>
#include <vector>
#include <memory>

static std::vector<std::string> splitLine(const std::string& line, char separator) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;

    while (std::getline(ss, item, separator)) {
        parts.push_back(item);
    }

    return parts;
}

void PersistenceManager::save(const StudentManager& manager, const std::string& file) {
    std::ofstream out(file);

    if (!out.is_open()) {
        return;
    }

    for (auto& s : manager.getAll()) {
        out << s->getType() << "|"
            << s->getId() << "|"
            << s->getName() << "|"
            << s->getGpa();

        if (s->getType() == "Doctorat") {
            auto phd = std::dynamic_pointer_cast<PhDStudent>(s);

            if (phd) {
                out << "|" << phd->getSupervisor()
                    << "|" << phd->getYearOfStudy();
            }
        } else {
            out << "|" << s->getDetails();
        }

        out << "\n";
    }

    out.close();
}

void PersistenceManager::load(StudentManager& manager, const std::string& file) {
    std::ifstream in(file);

    if (!in.is_open()) {
        return;
    }

    std::string line;

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::vector<std::string> parts = splitLine(line, '|');

        if (parts.size() < 4) {
            continue;
        }

        try {
            std::string type = parts[0];
            int id = std::stoi(parts[1]);
            std::string name = parts[2];
            float gpa = std::stof(parts[3]);

            if (id < 1000 || gpa < 0 || gpa > 4) {
                continue;
            }

            if (type == "Licence") {
                std::string major = parts.size() >= 5 ? parts[4] : "Informatique";
                manager.add(std::make_shared<UndergraduateStudent>(name, id, gpa, major));
            }
            else if (type == "Master") {
                std::string topic = parts.size() >= 5 ? parts[4] : "Recherche";
                manager.add(std::make_shared<GraduateStudent>(name, id, gpa, topic));
            }
            else if (type == "Doctorat") {
                std::string supervisor = parts.size() >= 5 ? parts[4] : "Encadrant";
                int year = parts.size() >= 6 ? std::stoi(parts[5]) : 1;

                manager.add(std::make_shared<PhDStudent>(name, id, gpa, supervisor, year));
            }
        }
        catch (...) {
            continue;
        }
    }

    in.close();
}