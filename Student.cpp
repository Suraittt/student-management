#include "Student.h"
#include <iomanip>
#include <numeric>

Student::Student(std::string id, std::string name, int age,
                 Gender gender, std::string className)
    : Person(std::move(id), std::move(name), age, gender)
    , m_className(std::move(className))
{}

void Student::display() const {
    Person::display();
    std::cout << "  角色: 学生"
              << "  班级: " << m_className
              << "  成绩数: " << m_scores.size();

    if (!m_scores.empty()) {
        std::cout << "  平均分: " << std::fixed
                  << std::setprecision(1) << getAverageScore();
    }
    std::cout << '\n';
}

std::string Student::getRole() const { return "学生"; }

void Student::addScore(const std::string& course, double score) {
    m_scores.emplace_back(course, score);
}

double Student::getAverageScore() const {
    if (m_scores.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& [course, score] : m_scores) {
        sum += score;
    }
    return sum / static_cast<double>(m_scores.size());
}
