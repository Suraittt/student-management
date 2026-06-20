#pragma once

#include <iostream>
#include <string>

enum class Gender { Male, Female };

class Person {
protected:
    std::string m_id;
    std::string m_name;
    int m_age;
    Gender m_gender;

public:
    Person(std::string id, std::string name, int age, Gender gender);
    virtual ~Person() = default;

    virtual void display() const;
    virtual std::string getRole() const = 0;

    const std::string& getId()    const { return m_id; }
    const std::string& getName()  const { return m_name; }
    int                getAge()   const { return m_age; }
    Gender             getGender()const { return m_gender; }

    void setName  (const std::string& name)   { m_name = name; }
    void setAge   (int age)                   { m_age = age; }
    void setGender(Gender g)                  { m_gender = g; }
};
