#pragma once

#include "Person.h"
#include <vector>
#include <string>
#include <utility>

class Student : public Person {
private:
    std::string m_className;
    std::vector<std::pair<std::string, double>> m_scores;

public:
    Student(std::string id, std::string name, int age,
            Gender gender, std::string className);

    void display() const override;
    std::string getRole() const override;

    void addScore(const std::string& course, double score);
    double getAverageScore() const;
    const auto& getScores() const { return m_scores; }

    const std::string& getClassName()  const { return m_className; }
    void setClassName(const std::string& c) { m_className = c; }
};
