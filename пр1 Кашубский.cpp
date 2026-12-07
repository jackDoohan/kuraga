#include <chrono>
#include <clocale>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <regex>
#include <string>
#include <vector>

class Lesson {
private:
    int year, month, day;
    std::string classroom;
    std::string teacher;

public:
    Lesson(int year, int month, int day, const std::string& classroom, const std::string& teacher)
        : year(year), month(month), day(day), classroom(classroom), teacher(teacher) {}

    const std::string& GetClassroom() const { return classroom; }
    const std::string& GetTeacher() const { return teacher; }

    void print() const {
        std::cout << "=== Учебное занятие ===\n"
                  << "Дата: " << std::setfill('0') << std::setw(2) << day << "."
                  << std::setw(2) << month << "." << year << std::setfill(' ') << "\n"
                  << "Аудитория: " << classroom << "\n"
                  << "Преподаватель: " << teacher << "\n"
                  << "=======================\n";
    }
};

// Ищет шаблон в строке. Возвращает все найденные группы
// (элемент 0 - всё совпадение). Если ничего не нашла - пустой вектор.
std::vector<std::string> RegSearch(const std::string& input, const std::string& pattern) {
    std::vector<std::string> groups;
    std::smatch match;
    if (std::regex_search(input, match, std::regex(pattern))) {
        for (const auto& group : match) {
            groups.push_back(group.str());
        }
    }
    return groups;
}

// Разбирает строку и, если всё верно, добавляет занятие в список
bool ParseLesson(const std::string& line, std::list<Lesson>& lessons) {
    namespace ch = std::chrono;

    auto date = RegSearch(line, "([0-9]{4})\\.([0-9]{1,2})\\.([0-9]{1,2})");  // 1 - год, 2 - месяц, 3 - день
    auto room = RegSearch(line, "\"([A-Za-z]{1,3}-[0-9]{1,3})\"");           // 1 - аудитория
    auto teacher = RegSearch(line, "\"([^\"]+)\"$");                          // 1 - преподаватель
    if (date.empty() || room.empty() || teacher.empty()) {
        return false;
    }

    int y = std::stoi(date[1]);
    int m = std::stoi(date[2]);
    int d = std::stoi(date[3]);

    // regex проверил формат, а chrono проверяет, что такая дата существует
    if (!ch::year_month_day{ch::year{y}, ch::month{static_cast<unsigned>(m)},
                            ch::day{static_cast<unsigned>(d)}}.ok()) {
        return false;
    }

    lessons.push_back(Lesson(y, m, d, room[1], teacher[1]));
    return true;
}

void PrintLessons(const std::list<Lesson>& lessons) {
    if (lessons.empty()) {
        std::cout << "Ничего не найдено\n";
        return;
    }
    for (const auto& lesson : lessons) {
        lesson.print();
    }
}

int main() {
    setlocale(0, "");
    std::ifstream inputFile("input.txt");
    if (!inputFile) {
        std::cout << "Ошибка: не удалось открыть input.txt\n";
        return 1;
    }

    std::list<Lesson> lessons;
    std::string line;
    while (std::getline(inputFile, line)) {
        if (line.empty()) continue;
        ParseLesson(line, lessons);
    }

    // Меню
    std::string choice;
    while (true) {
        std::cout << "\n    Меню    \n"
                  << "1 - Показать все занятия\n"
                  << "2 - Сортировать по преподавателю\n"
                  << "3 - Фильтр по аудитории\n"
                  << "0 - Выход\n"
                  << "Выбор: ";
        if (!std::getline(std::cin, choice) || choice == "0") {
            break;
        }

        if (choice == "1") {
            PrintLessons(lessons);
        }
        else if (choice == "2") {
            lessons.sort([](const Lesson& a, const Lesson& b) {
                return a.GetTeacher() < b.GetTeacher();
            });
            PrintLessons(lessons);
        }
        else if (choice == "3") {
            std::cout << "Введите аудиторию (например A-101): ";
            std::string room;
            std::getline(std::cin, room);
            std::list<Lesson> filtered;
            for (const auto& lesson : lessons) {
                if (lesson.GetClassroom() == room) {
                    filtered.push_back(lesson);
                }
            }
            PrintLessons(filtered);
        }
        else {
            std::cout << "Неверный пункт меню\n";
        }
    }
    return 0;
}
