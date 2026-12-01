#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct Task {
    int id;
    std::string title;
    std::string priority;
    bool completed;
};

constexpr const char* kDataFile = "tasks.txt";

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::vector<Task> loadTasks(int& nextId) {
    std::vector<Task> tasks;
    std::ifstream in(kDataFile);
    if (!in.is_open()) {
        return tasks;
    }

    std::string line;
    int maxId = 0;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, doneStr, priority, title;
        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, doneStr, '|') &&
            std::getline(ss, priority, '|') &&
            std::getline(ss, title)) {
            Task t{std::stoi(idStr), title, priority, doneStr == "1"};
            maxId = std::max(maxId, t.id);
            tasks.push_back(t);
        }
    }
    nextId = maxId + 1;
    return tasks;
}

void saveTasks(const std::vector<Task>& tasks) {
    std::ofstream out(kDataFile);
    if (!out.is_open()) {
        std::cout << "Khong the luu file " << kDataFile << ".\n";
        return;
    }
    for (const auto& t : tasks) {
        out << t.id << '|' << (t.completed ? '1' : '0') << '|'
            << t.priority << '|' << t.title << '\n';
    }
}

void listTasks(const std::vector<Task>& tasks) {
    if (tasks.empty()) {
        std::cout << "Danh sach cong viec dang trong.\n";
        return;
    }

    std::cout << '\n'
              << std::left << std::setw(5) << "ID"
              << std::setw(8) << "Trang"
              << std::setw(10) << "Uu tien"
              << "Noi dung\n";
    std::cout << std::string(55, '-') << '\n';

    for (const auto& t : tasks) {
        std::cout << std::left << std::setw(5) << t.id
                  << std::setw(8) << (t.completed ? "[x]" : "[ ]")
                  << std::setw(10) << t.priority
                  << t.title << '\n';
    }
}

std::string choosePriority() {
    std::cout << "Chon muc do uu tien (1: Thap, 2: Trung binh, 3: Cao): ";
    int p = 2;
    if (!(std::cin >> p)) {
        clearInput();
        return "Medium";
    }
    clearInput();
    switch (p) {
        case 1: return "Low";
        case 3: return "High";
        default: return "Medium";
    }
}

void addTask(std::vector<Task>& tasks, int& nextId) {
    std::cout << "Nhap ten cong viec: ";
    std::string title;
    std::getline(std::cin, title);
    if (title.empty()) {
        std::cout << "Ten cong viec khong duoc de trong.\n";
        return;
    }
    std::string priority = choosePriority();
    tasks.push_back(Task{nextId++, title, priority, false});
    saveTasks(tasks);
    std::cout << "Da them cong viec moi!\n";
}

void toggleTask(std::vector<Task>& tasks) {
    std::cout << "Nhap ID cong viec can doi trang thai: ";
    int id = 0;
    if (!(std::cin >> id)) {
        clearInput();
        std::cout << "ID khong hop le.\n";
        return;
    }
    clearInput();

    for (auto& t : tasks) {
        if (t.id == id) {
            t.completed = !t.completed;
            saveTasks(tasks);
            std::cout << "Da cap nhat trang thai cho ID " << id << ".\n";
            return;
        }
    }
    std::cout << "Khong tim thay cong viec co ID " << id << ".\n";
}

void deleteTask(std::vector<Task>& tasks) {
    std::cout << "Nhap ID cong viec can xoa: ";
    int id = 0;
    if (!(std::cin >> id)) {
        clearInput();
        std::cout << "ID khong hop le.\n";
        return;
    }
    clearInput();

    auto it = std::remove_if(tasks.begin(), tasks.end(),
                             [id](const Task& t) { return t.id == id; });
    if (it == tasks.end()) {
        std::cout << "Khong tim thay cong viec co ID " << id << ".\n";
        return;
    }
    tasks.erase(it, tasks.end());
    saveTasks(tasks);
    std::cout << "Da xoa cong viec ID " << id << ".\n";
}

int main() {
    int nextId = 1;
    std::vector<Task> tasks = loadTasks(nextId);
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n=== QUAN LY CONG VIEC (C++17) ===\n"
                  << "1. Xem danh sach\n"
                  << "2. Them cong viec\n"
                  << "3. Danh dau hoan thanh / chua xong\n"
                  << "4. Xoa cong viec\n"
                  << "0. Thoat\n"
                  << "Lua chon: ";

        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "Vui long nhap so.\n";
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                listTasks(tasks);
                break;
            case 2:
                addTask(tasks, nextId);
                break;
            case 3:
                toggleTask(tasks);
                break;
            case 4:
                deleteTask(tasks);
                break;
            case 0:
                std::cout << "Tam biet!\n";
                break;
            default:
                std::cout << "Lua chon khong hop le.\n";
        }
    }
    return 0;
}
