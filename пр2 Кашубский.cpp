#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <optional>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
class Lesson {
public:
    Lesson(std::string dateStr, std::string classroom, std::string teacher)
        : classroom_(std::move(classroom)), teacher_(std::move(teacher)) {
        ParseDate(dateStr);
        ValidateDate(dateStr);
    }
    std::string GetDate() const {
        std::ostringstream oss;
        oss << std::setw(2) << std::setfill('0') << day_ << "."
            << std::setw(2) << std::setfill('0') << month_ << "."
            << year_;
        return oss.str();
    }
    const std::string& GetClassroom() const { return classroom_; }
    const std::string& GetTeacher() const { return teacher_; }

    friend std::ostream& operator<<(std::ostream& os, const Lesson& l) {
        return os << "=== Учебное занятие ===\n"
            << "Дата: " << l.GetDate() << "\n"
            << "Аудитория: " << l.classroom_ << "\n"
            << "Преподаватель: " << l.teacher_ << "\n"
            << "=======================\n";
    }
private:
    int year_;
    int month_;
    int day_;
    std::string classroom_;
    std::string teacher_;
    void ParseDate(const std::string& dateStr) {
        static const std::regex kDatePartsRegex(
            "([0-9]{4})\\.([0-9]{1,2})\\.([0-9]{1,2})");
        std::smatch match;
        if (!std::regex_match(dateStr, match, kDatePartsRegex)) {
            throw std::invalid_argument(
                "Некорректный формат даты: " + dateStr);
        }
        year_ = std::stoi(match[1]);
        month_ = std::stoi(match[2]);
        day_ = std::stoi(match[3]);
    }
    void ValidateDate(const std::string& dateStr) {
        using namespace std::chrono;
        if (!year_month_day{
                year{ year_ },
                month{ static_cast<unsigned>(month_) },
                day{ static_cast<unsigned>(day_) } }.ok()) {
            throw std::invalid_argument(
                "Несуществующая дата: " + dateStr);
        }
    }
};
std::string RegSearch(const std::string& input,
    const std::string& regexp) {
    const std::regex pattern(regexp);
    std::smatch matches;
    if (!std::regex_search(input, matches, pattern)) {
        return "";
    }
    return matches[0].str();
}
std::optional<Lesson> ParseLesson(const std::string& input) {
    const std::string date =
        RegSearch(input, "[0-9]{4}\\.[0-9]{1,2}\\.[0-9]{1,2}");
    const std::string classroom =
        RegSearch(input, "\"[A-Za-z]{1,3}-[0-9]{1,3}\"");
    const std::string teacher =
        RegSearch(input, "\"[^\"]+\"$");
    if (date.empty() || classroom.empty() || teacher.empty()) {
        return std::nullopt;
    }
    try {
        return Lesson(date, classroom, teacher);
    }
    catch (const std::invalid_argument&) {
        return std::nullopt;
    }
}
std::vector<Lesson> LoadLessons(const std::string& filename) {
    std::ifstream inputFile(filename);
    if (!inputFile) {
        throw std::runtime_error(
            "Не удалось открыть файл: " + filename);
    }
    std::vector<Lesson> lessons;
    std::string line;
    while (std::getline(inputFile, line)) {
        if (line.empty()) continue;
        auto lesson = ParseLesson(line);
        if (lesson.has_value()) {
            lessons.push_back(lesson.value());
        }
    }
    return lessons;
}
void PrintLessons(const std::vector<Lesson>& lessons) {
    for (const auto& l : lessons) {
        std::cout << l;
    }
}
void SortLessonsByClassroom(std::vector<Lesson>& lessons) {
    std::sort(lessons.begin(), lessons.end(),
        [](const Lesson& a, const Lesson& b) {
            return a.GetClassroom() < b.GetClassroom();
        });
}
void ShowMenu() {
    std::cout << "\n========== МЕНЮ ==========\n"
        << "1. Показать все занятия\n"
        << "2. Сортировать по аудиториям\n"
        << "0. Выход\n"
        << "==========================\n"
        << "Выберите пункт: ";
}
int ReadChoice() {
    int choice;
    std::cin >> choice;
    std::cin.ignore(1000, '\n');
    return choice;
}
void ProcessChoice(int choice, std::vector<Lesson>& lessons) {
    switch (choice) {
    case 1:
        PrintLessons(lessons);
        break;
    case 2:
        SortLessonsByClassroom(lessons);
        std::cout << "Занятия отсортированы по аудиториям.\n";
        PrintLessons(lessons);
        break;
    case 0:
        std::cout << "До свидания!\n";
        break;
    default:
        std::cout << "Неверный выбор. Попробуйте снова.\n";
    }
}
void RunMenu(std::vector<Lesson>& lessons) {
    int choice = -1;
    while (choice != 0) {
        ShowMenu();
        choice = ReadChoice();
        ProcessChoice(choice, lessons);
    }
}
int main() {
    setlocale(0, "");
    try {
        std::vector<Lesson> lessons = LoadLessons("input.txt");
        RunMenu(lessons);
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }
    return 0;
}