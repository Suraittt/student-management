#pragma once

#include "Person.h"

class Teacher : public Person {
private:
    std::string m_subject;
    std::string m_title;

public:
    Teacher(std::string id, std::string name, int age,
            Gender gender, std::string subject, std::string title);

    void display() const override;
    std::string getRole() const override;

    const std::string& getSubject() const { return m_subject; }
    const std::string& getTitle()   const { return m_title; }
    void setSubject(const std::string& s) { m_subject = s; }
    void setTitle  (const std::string& t) { m_title = t; }
};
