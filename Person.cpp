#include "Person.h"

Person::Person(std::string id, std::string name, int age, Gender gender)
    : m_id(std::move(id))
    , m_name(std::move(name))
    , m_age(age)
    , m_gender(gender)
{}

void Person::display() const {
    std::cout << "ID: " << m_id
              << "  姓名: " << m_name
              << "  年龄: " << m_age
              << "  性别: " << (m_gender == Gender::Male ? "男" : "女");
}
