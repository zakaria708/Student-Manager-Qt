cmake_minimum_required(VERSION 3.20)
project(Student)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.11.0/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Student
        src/gui/main.cpp
        src/models/Student.cpp
        src/models/Student.h
        src/models/UndergraduateStudent.cpp
        src/models/UndergraduateStudent.h
        src/models/GraduateStudent.cpp
        src/models/GraduateStudent.h
        src/models/PhDStudent.cpp
        src/models/PhDStudent.h
        src/services/StudentManager.cpp
        src/services/StudentManager.h
        src/exceptions/Exceptions.h
        src/persistence/PersistenceManager.cpp
        src/persistence/PersistenceManager.h
        src/gui/mainwindow.cpp
        src/gui/mainwindow.h
)
target_include_directories(Student PRIVATE
        src/gui
        src/models
        src/services
        src/persistence
        src/exceptions
)

target_link_libraries(Student PRIVATE Qt6::Widgets)