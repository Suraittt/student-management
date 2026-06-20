#include "SystemManager.h"
#include <windows.h>
#include <iostream>
#include <limits>
#include <string>

// ========== 辅助输入函数 ==========

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readInt(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) { clearInput(); return val; }
        std::cout << "输入无效，请输入整数。\n";
        clearInput();
    }
}

static double readDouble(const std::string& prompt) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) { clearInput(); return val; }
        std::cout << "输入无效，请输入数字。\n";
        clearInput();
    }
}

static std::string readLine(const std::string& prompt) {
    std::string val;
    std::cout << prompt;
    std::getline(std::cin, val);
    return val;
}

static Gender readGender() {
    while (true) {
        std::cout << "性别 (0-男, 1-女): ";
        int g;
        if (std::cin >> g) {
            clearInput();
            if (g == 0) return Gender::Male;
            if (g == 1) return Gender::Female;
        } else {
            clearInput();
        }
        std::cout << "请输入 0 或 1。\n";
    }
}

// ========== 菜单操作 ==========

static void doAddStudent(SystemManager& sm) {
    std::cout << "\n----- 添加学生 -----\n";
    auto id   = readLine("学号: ");
    auto name = readLine("姓名: ");
    int  age  = readInt("年龄: ");
    auto g    = readGender();
    auto cls  = readLine("班级: ");

    if (sm.addStudent(id, name, age, g, cls))
        std::cout << "✓ 学生添加成功。\n";
    else
        std::cout << "✗ 学号已存在，添加失败。\n";
}

static void doAddTeacher(SystemManager& sm) {
    std::cout << "\n----- 添加教师 -----\n";
    auto id      = readLine("工号: ");
    auto name    = readLine("姓名: ");
    int  age     = readInt("年龄: ");
    auto g       = readGender();
    auto subject = readLine("所教科目: ");
    auto title   = readLine("职称（如 教授/讲师/助教）: ");

    if (sm.addTeacher(id, name, age, g, subject, title))
        std::cout << "✓ 教师添加成功。\n";
    else
        std::cout << "✗ 工号已存在，添加失败。\n";
}

static void doDisplayAll(const SystemManager& sm) {
    sm.displayAll();
}

static void doSearch(const SystemManager& sm) {
    auto id = readLine("请输入要查询的 ID: ");
    if (!sm.searchById(id))
        std::cout << "未找到 ID 为 \"" << id << "\" 的人员。\n";
}

static void doModify(SystemManager& sm) {
    auto id = readLine("请输入要修改的人员 ID: ");
    if (!sm.searchById(id)) {
        std::cout << "未找到该人员。\n";
        return;
    }
    auto name = readLine("新姓名（直接回车保持不变）: ");
    if (name.empty()) return;

    int age = readInt("新年龄: ");
    auto g  = readGender();

    if (sm.updatePerson(id, name, age, g))
        std::cout << "✓ 修改成功。\n";
    else
        std::cout << "✗ 修改失败。\n";
}

static void doDelete(SystemManager& sm) {
    auto id = readLine("请输入要删除的人员 ID: ");
    if (sm.deleteById(id))
        std::cout << "✓ 删除成功。\n";
    else
        std::cout << "✗ 未找到该 ID。\n";
}

static void doAddScore(SystemManager& sm) {
    auto id     = readLine("学生学号: ");
    auto course = readLine("课程名称: ");
    double score = readDouble("成绩: ");

    if (sm.addStudentScore(id, course, score))
        std::cout << "✓ 成绩添加成功。\n";
    else
        std::cout << "✗ 未找到该学生，请确认学号正确。\n";
}

static void doModifyClass(SystemManager& sm) {
    auto id  = readLine("学生学号: ");
    auto cls = readLine("新班级: ");

    if (sm.modifyStudentClass(id, cls))
        std::cout << "✓ 班级修改成功。\n";
    else
        std::cout << "✗ 未找到该学生。\n";
}

static void doStatistics(const SystemManager& sm) {
    sm.showStatistics();
}

// ========== 主菜单 ==========

int main() {
    SetConsoleOutputCP(CP_UTF8);  
    SetConsoleCP(CP_UTF8);       
    SystemManager sm;
   
    sm.addStudent("S001", "张三", 20, Gender::Male,   "计算机2101");
    sm.addStudent("S002", "李四", 19, Gender::Female, "计算机2101");
    sm.addStudent("S003", "王五", 21, Gender::Male,   "软件2102");
    sm.addTeacher("T001", "陈教授", 45, Gender::Male,   "数据结构", "教授");
    sm.addTeacher("T002", "刘老师", 38, Gender::Female, "高等数学", "讲师");
    sm.addStudentScore("S001", "C++程序设计", 92.5);
    sm.addStudentScore("S001", "数据结构",   88.0);
    sm.addStudentScore("S002", "C++程序设计", 95.0);

    while (true) {
        std::cout << "\n"
                  << "╔══════════════════════════════╗\n"
                  << "║    学 生 管 理 系 统         ║\n"
                  << "╠══════════════════════════════╣\n"
                  << "║ 1. 添加学生                  ║\n"
                  << "║ 2. 添加教师                  ║\n"
                  << "║ 3. 显示全部人员              ║\n"
                  << "║ 4. 按 ID 查找                ║\n"
                  << "║ 5. 修改人员信息              ║\n"
                  << "║ 6. 删除人员                  ║\n"
                  << "║ 7. 录入学生成绩              ║\n"
                  << "║ 8. 修改学生班级              ║\n"
                  << "║ 9. 统计信息                  ║\n"
                  << "║ 0. 退出系统                  ║\n"
                  << "╚══════════════════════════════╝\n"
                  << "请选择: ";

        int choice;
        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "请输入数字。\n";
            continue;
        }
        clearInput();

        switch (choice) {
        case 1:  doAddStudent(sm);    break;
        case 2:  doAddTeacher(sm);    break;
        case 3:  doDisplayAll(sm);    break;
        case 4:  doSearch(sm);        break;
        case 5:  doModify(sm);        break;
        case 6:  doDelete(sm);        break;
        case 7:  doAddScore(sm);      break;
        case 8:  doModifyClass(sm);   break;
        case 9:  doStatistics(sm);    break;
        case 0:
            std::cout << "再见！\n";
            return 0;
        default:
            std::cout << "无效选项，请重新选择。\n";
        }
    }
}
