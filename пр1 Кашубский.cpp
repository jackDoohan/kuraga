#include <iostream>
#include <string>
#include <regex>
#include <fstream>
#include <chrono>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>
#include <iomanip>
#include <sstream>
class Lesson {
public:
    Lesson(std::string dateStr, std::string classroom, std::string teacher)
        : classroom_(std::move(classroom)), teacher_(std::move(teacher)) {
        // Разбираем строку даты на компоненты
        static const std::regex kDatePartsRegex("([0-9]{4})\\.([0-9]{1,2})\\.([0-9]{1,2})");
        std::smatch match;
        if (!std::regex_match(dateStr, match, kDatePartsRegex)) {
            throw std::invalid_argument("Некорректный формат даты: " + dateStr);
        }
        year_ = std::stoi(match[1]);
        month_ = std::stoi(match[2]);
        day_ = std::stoi(match[3]);
        using namespace std::chrono;
        if (!year_month_day{ year{ year_ }, month{ static_cast<unsigned>(month_) },
                            day{ static_cast<unsigned>(day_) } }.ok()) {
            throw std::invalid_argument("Несуществующая дата: " + dateStr);
        }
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
};
std::string regSerch(const std::string& input, const std::string& regexp) {
    const std::regex pattern(regexp);
    std::smatch matches;
    if (!std::regex_search(input, matches, pattern)) {
        return "";
    }
    return matches[0].str();
}
std::optional<Lesson> ParseLesson(const std::string& input) {
    const std::string date = regSerch(input, "[0-9]{4}\\.[0-9]{1,2}\\.[0-9]{1,2}");
    const std::string classroom = regSerch(input, "\"[A-Za-z]{1,3}-[0-9]{1,3}\"");
    const std::string teacher = regSerch(input, "\"[^\"]+\"$");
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
int main() {
    setlocale(0, "");
    std::ifstream inputFile("input.txt");
    std::vector<Lesson> lessons; 
    std::string line;
    while (std::getline(inputFile, line)) {
        if (line.empty()) continue;
        auto lesson = ParseLesson(line);
        if (lesson.has_value()) {
            lessons.push_back(lesson.value()); 
        }
    }
    for (const auto& l : lessons) {
        std::cout << l;
    }
    return 0;
}