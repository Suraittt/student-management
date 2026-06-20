#include "SystemManager.h"
#include <algorithm>
#include <iomanip>

// ---------- 内部辅助 ----------

Person* SystemManager::findById(const std::string& id) {
    for (auto& p : m_persons) {
        if (p->getId() == id) return p.get();
    }
    return nullptr;
}

// ---------- 学生 ----------

bool SystemManager::addStudent(const std::string& id, const std::string& name,
                                int age, Gender gender,
                                const std::string& className) {
    if (findById(id)) return false;
    m_persons.push_back(std::make_unique<Student>(id, name, age, gender, className));
    return true;
}

bool SystemManager::addStudentScore(const std::string& id,
                                     const std::string& course, double score) {
    auto* p = findById(id);
    if (!p) return false;
    auto* stu = dynamic_cast<Student*>(p);
    if (!stu) return false;
    stu->addScore(course, score);
    return true;
}

bool SystemManager::modifyStudentClass(const std::string& id,
                                        const std::string& newClass) {
    auto* p = findById(id);
    if (!p) return false;
    auto* stu = dynamic_cast<Student*>(p);
    if (!stu) return false;
    stu->setClassName(newClass);
    return true;
}

// ---------- 教师 ----------

bool SystemManager::addTeacher(const std::string& id, const std::string& name,
                                int age, Gender gender,
                                const std::string& subject,
                                const std::string& title) {
    if (findById(id)) return false;
    m_persons.push_back(std::make_unique<Teacher>(id, name, age, gender, subject, title));
    return true;
}

// ---------- 通用 ----------

void SystemManager::displayAll() const {
    if (m_persons.empty()) {
        std::cout << "（暂无人员记录）\n";
        return;
    }
    std::cout << "\n========== 人员列表（共 " << m_persons.size()
              << " 人）==========\n";
    for (const auto& p : m_persons) {
        p->display();
    }
    std::cout << "========================================\n\n";
}

bool SystemManager::searchById(const std::string& id) const {
    for (const auto& p : m_persons) {
        if (p->getId() == id) {
            std::cout << "\n---------- 查询结果 ----------\n";
            p->display();
            std::cout << "------------------------------\n\n";
            return true;
        }
    }
    return false;
}

bool SystemManager::deleteById(const std::string& id) {
    auto it = std::find_if(m_persons.begin(), m_persons.end(),
        [&id](const auto& p) { return p->getId() == id; });

    if (it == m_persons.end()) return false;
    m_persons.erase(it);   // unique_ptr 自动 delete
    return true;
}

bool SystemManager::updatePerson(const std::string& id,
                                  const std::string& name,
                                  int age, Gender gender) {
    auto* p = findById(id);
    if (!p) return false;
    p->setName(name);
    p->setAge(age);
    p->setGender(gender);
    return true;
}

void SystemManager::showStatistics() const {
    int stuCount = 0, teaCount = 0;
    for (const auto& p : m_persons) {
        if (dynamic_cast<Student*>(p.get()))
            ++stuCount;
        else if (dynamic_cast<Teacher*>(p.get()))
            ++teaCount;
    }
    std::cout << "\n========== 统计信息 ==========\n";
    std::cout << "学生人数: " << stuCount
              << "\n教师人数: " << teaCount
              << "\n总人数:   " << m_persons.size()
              << "\n==============================\n\n";
}
