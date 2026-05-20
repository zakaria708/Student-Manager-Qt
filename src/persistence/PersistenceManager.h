#ifndef PERSISTENCEMANAGER_H
#define PERSISTENCEMANAGER_H

#include <string>
#include "../services/StudentManager.h"

class PersistenceManager {
public:
    static void save(const StudentManager& manager, const std::string& filename);
    static void load(StudentManager& manager, const std::string& filename);
};

#endif