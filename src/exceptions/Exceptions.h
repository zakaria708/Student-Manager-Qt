#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class DuplicateNameException : public std::exception {
    std::string msg;
public:
    DuplicateNameException(const std::string& name) {
        msg = "Duplicate name: " + name;
    }
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

class DuplicateIDException : public std::exception {
    std::string msg;
public:
    DuplicateIDException(int id) {
        msg = "Duplicate ID: " + std::to_string(id);
    }
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

class StudentNotFoundException : public std::exception {
    std::string msg;
public:
    StudentNotFoundException(int id) {
        msg = "Student not found: " + std::to_string(id);
    }
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

class InvalidIDException : public std::exception {
    std::string msg;
public:
    InvalidIDException(int id) {
        msg = "Invalid ID: " + std::to_string(id);
    }
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

class InvalidGradeException : public std::exception {
    std::string msg;
public:
    InvalidGradeException(float gpa) {
        msg = "Invalid GPA: " + std::to_string(gpa);
    }
    const char* what() const noexcept override {
        return msg.c_str();
    }
};

#endif