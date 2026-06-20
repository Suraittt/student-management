#pragma once

#include "Person.h"
#include "Student.h"
#include "Teacher.h"
#include <vector>
#include <memory>
#include <string>

class SystemManager {
private:
    std::vector<std::unique_ptr<Person>> m_persons;

    Person* findById(const std::string& id);

public:
    SystemManager() = default;

    // ---- 学生操作 ----
    bool addStudent(const std::string& id, const std::string& name, int age,
                    Gender gender, const std::string& className);
    bool addStudentScore(const std::string& id,
                         const std::string& course, double score);

    // ---- 教师操作 ----
    bool addTeacher(const std::string& id, const std::string& name, int age,
                    Gender gender,
                    const std::string& subject, const std::string& title);

    // ---- 通用操作 ----
    void displayAll() const;
    bool searchById(const std::string& id) const;
    bool deleteById(const std::string& id);
    bool updatePerson(const std::string& id, const std::string& name,
                      int age, Gender gender);
    void showStatistics() const;
    bool modifyStudentClass(const std::string& id, const std::string& newClass);

    size_t count() const { return m_persons.size(); }
};
