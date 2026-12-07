#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <regex>
#include <string>
#include <vector>
#include <windows.h>

class File {
private:
    std::string name;
    int year, month, day;
    long long size;

public:
    File(const std::string& name, int year, int month, int day, long long size)
        : name(name), year(year), month(month), day(day), size(size) {}

    int GetYear() const { return year; }
    int GetMonth() const { return month; }
    int GetDay() const { return day; }

    bool HasDate() const { return year != 0; }

    void print(std::ostream& out) const {
        if (name.empty()) {
            out << "неправильно указано название";
        } else {
            out << "Название файла: " << name;
        }
        out << ", ";
        if (year == 0) {
            out << "неправильно указана дата";
        } else {
            out << "Дата создания: " << std::setfill('0') << std::setw(2) << day << "."
                << std::setw(2) << month << "." << std::setw(4) << year;
        }
        out << ", ";
        if (size < 0) {
            out << "неправильно указан размер";
        } else {
            out << "Размер: " << size << " байт";
        }
        out << std::endl;
    }
};

bool RegSearch(std::string& text, const std::regex& re, std::vector<std::string>& groups) {
    std::smatch match;
    if (!std::regex_search(text, match, re)) {
        return false;
    }
    groups.clear();
    for (size_t i = 1; i < match.size(); ++i) {
        groups.push_back(match[i].str());
    }
    text.erase(match.position(0), match.length(0));
    return true;
}

std::list<File> LoadFiles(const std::string& filename) {
    namespace ch = std::chrono;

    std::ifstream fin(filename);
    if (!fin) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    const std::regex nameRe(R"re("([^"]+\.[A-Za-z0-9]+)")re");
    const std::regex dateRe(R"re(([0-9]{4})[./-]([0-9]{1,2})[./-]([0-9]{1,2}))re");
    const std::regex sizeRe(R"re((?:^|\s)([0-9]{1,18})(?:\s|$))re");

    std::list<File> files;
    std::string line;
    int lineNumber = 0;

    while (std::getline(fin, line)) {
        ++lineNumber;
        if (line.empty()) continue;

        std::string name;
        int y = 0, m = 0, d = 0;
        long long size = -1;
        std::vector<std::string> parts;

        if (RegSearch(line, nameRe, parts)) {
            name = parts[0];
        } else {
            std::cout << "Строка " << lineNumber << ": не найдено имя" << std::endl;
        }

        if (RegSearch(line, dateRe, parts)) {
            y = std::stoi(parts[0]);
            m = std::stoi(parts[1]);
            d = std::stoi(parts[2]);

            if (!ch::year_month_day{
                    ch::year{y},
                    ch::month{static_cast<unsigned>(m)},
                    ch::day{static_cast<unsigned>(d)}}.ok()) {
                y = m = d = 0;
                std::cout << "Строка " << lineNumber
                          << ": такой даты не существует" << std::endl;
            }
        } else {
            std::cout << "Строка " << lineNumber
                      << ": неверный формат даты" << std::endl;
        }

        if (RegSearch(line, sizeRe, parts)) {
            size = std::stoll(parts[0]);
        } else {
            std::cout << "Строка " << lineNumber
                      << ": не найден размер" << std::endl;
        }

        if (name.empty() && y == 0 && size < 0) {
            continue;
        }
        files.emplace_back(name, y, m, d, size);
    }

    return files;
}

void PrintFiles(const std::list<File>& files, std::ostream& out) {
    for (const File& file : files) {
        file.print(out);
    }
}

void FilterByDate(const std::list<File>& files, int y, int m, int d) {
    namespace ch = std::chrono;

    if (!ch::year_month_day{
            ch::year{y},
            ch::month{static_cast<unsigned>(m)},
            ch::day{static_cast<unsigned>(d)}}.ok()) {
        std::cout << "Указанной даты не существует.\n";
        return;
    }

    bool found = false;
    for (const File& file : files) {
        if (file.GetYear() == y && file.GetMonth() == m && file.GetDay() == d) {
            file.print(std::cout);
            found = true;
        }
    }

    if (!found) {
        std::cout << "Файлы за " << std::setfill('0') << std::setw(2) << d << "."
                  << std::setw(2) << m << "." << y << " не найдены.\n";
    }
}

void ShowMenu() {
    std::cout << "\n========== МЕНЮ ==========\n"
              << "1. Показать все файлы\n"
              << "2. Фильтр по дате\n"
              << "0. Выход\n"
              << "==========================\n"
              << "Выберите пункт: ";
}

void SaveToFile(const std::list<File>& files, const std::string& filename) {
    std::ofstream fout(filename);
    if (!fout) {
        std::cout << "Не удалось открыть файл для записи.\n";
        return;
    }
    fout << "файлов прочитано: " << files.size() << "\n";
    PrintFiles(files, fout);
    std::cout << "Данные сохранены в " << filename << "\n";
}

void ProcessChoice(int choice, const std::list<File>& files) {
    switch (choice) {
        case 1: {
            std::cout << "\nфайлов прочитано: " << files.size() << "\n";
            PrintFiles(files, std::cout);
            break;
        }
        case 2: {
            int y, m, d;
            std::cout << "Введите дату (ГГГГ ММ ДД): ";
            std::cin >> y >> m >> d;
            std::cin.ignore(1000, '\n');
            FilterByDate(files, y, m, d);
            break;
        }
        case 0:
            std::cout << "До свидания!\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
    }
}

void RunMenu(const std::list<File>& files) {
    int choice = -1;
    while (choice != 0) {
        ShowMenu();
        std::cin >> choice;
        std::cin.ignore(1000, '\n');
        ProcessChoice(choice, files);
    }
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    try {
        std::list<File> files = LoadFiles("input.txt");
        SaveToFile(files, "input1.txt");
        RunMenu(files);
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
