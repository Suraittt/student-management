#include "Teacher.h"

Teacher::Teacher(std::string id, std::string name, int age,
                 Gender gender, std::string subject, std::string title)
    : Person(std::move(id), std::move(name), age, gender)
    , m_subject(std::move(subject))
    , m_title(std::move(title))
{}

void Teacher::display() const {
    Person::display();
    std::cout << "  角色: " << m_title
              << "  科目: " << m_subject << '\n';
}

std::string Teacher::getRole() const { return m_title; }
