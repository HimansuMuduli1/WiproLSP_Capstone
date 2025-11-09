#include <iostream>
#include <filesystem>
#include <fstream>
#include <unistd.h>
#include <sys/stat.h>
#include <cstdio>
#include <cstdlib>
namespace fs = std::filesystem;

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define RED     "\033[31m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"

void header(const std::string &title) {
    std::cout << BOLD << CYAN << "\n=========================================\n";
    std::cout << "           " << title << "\n";
    std::cout << "=========================================\n" << RESET;
}

void listFiles(const std::string &path) {
    header("Directory Listing");
    std::cout << "Path: " << YELLOW << path << RESET << "\n\n";
    for (const auto &entry : fs::directory_iterator(path)) {
        if (entry.is_directory())
            std::cout << BLUE << "[DIR]  " << RESET << entry.path().filename().string() << "\n";
        else
            std::cout << GREEN << "[FILE] " << RESET << entry.path().filename().string() << "\n";
    }
}

void changeDirectory(std::string &currentPath, const std::string &target) {
    fs::path newPath = fs::path(currentPath) / target;
    if (fs::exists(newPath) && fs::is_directory(newPath)) {
        currentPath = fs::canonical(newPath).string();
        chdir(currentPath.c_str());
        std::cout << GREEN << "Moved to: " << currentPath << RESET << "\n";
    } else {
        std::cout << RED << "Directory not found!\n" << RESET;
    }
}

void createFile(const std::string &filename) {
    std::ofstream file(filename);
    if (file)
        std::cout << GREEN << "File created: " << filename << RESET << "\n";
    else
        std::cout << RED << "Error creating file.\n" << RESET;
}

void deleteFile(const std::string &filename) {
    if (fs::remove(filename))
        std::cout << GREEN << "Deleted: " << filename << RESET << "\n";
    else
        std::cout << RED << "Could not delete file.\n" << RESET;
}

void copyFile(const std::string &src, const std::string &dest) {
    try {
        fs::copy(src, dest, fs::copy_options::overwrite_existing);
        std::cout << GREEN << "Copied " << src << " → " << dest << RESET << "\n";
    } catch (fs::filesystem_error &e) {
        std::cout << RED << "Error copying: " << e.what() << RESET << "\n";
    }
}

void moveFile(const std::string &src, const std::string &dest) {
    try {
        fs::rename(src, dest);
        std::cout << GREEN << "Moved " << src << " → " << dest << RESET << "\n";
    } catch (fs::filesystem_error &e) {
        std::cout << RED << "Error moving: " << e.what() << RESET << "\n";
    }
}

void searchFile(const std::string &path, const std::string &filename) {
    header("Searching Files");
    bool found = false;
    for (auto &p : fs::recursive_directory_iterator(path)) {
        if (p.path().filename() == filename) {
            std::cout << GREEN << "Found: " << p.path() << RESET << "\n";
            found = true;
        }
    }
    if (!found)
        std::cout << RED << "No match found.\n" << RESET;
}

void changePermissions(const std::string &filename, const std::string &perm) {
    mode_t mode = std::stoi(perm, nullptr, 8);
    if (chmod(filename.c_str(), mode) == 0)
        std::cout << GREEN << "Permissions changed for " << filename << RESET << "\n";
    else
        std::cout << RED << "Failed to change permissions.\n" << RESET;
}

int main() {
    std::string currentPath = fs::current_path().string();
    int choice;
    std::string src, dest, filename, perm;

    while (true) {
        header("FILE EXPLORER MENU");
        std::cout << YELLOW << "Current Path: " << CYAN << currentPath << "\n\n";
        std::cout << BOLD
                  << "1.List Files\n"
                  << "2.Change Directory\n"
                  << "3.Create File\n"
                  << "4.Delete File\n"
                  << "5.Copy File\n"
                  << "6.Move File\n"
                  << "7.Search File\n"
                  << "8.Change File Permissions\n"
                  << "9.Exit\n"
                  << RESET
                  << "\nEnter your choice: ";

        std::cin >> choice;
        system("clear");

        switch (choice) {
            case 1: listFiles(currentPath); break;
            case 2:
                std::cout << "Enter directory name: ";
                std::cin >> src;
                changeDirectory(currentPath, src);
                break;
            case 3:
                std::cout << "Enter filename to create: ";
                std::cin >> filename;
                createFile(filename);
                break;
            case 4:
                std::cout << "Enter filename to delete: ";
                std::cin >> filename;
                deleteFile(filename);
                break;
            case 5:
                std::cout << "Enter source filename: ";
                std::cin >> src;
                std::cout << "Enter destination filename: ";
                std::cin >> dest;
                copyFile(src, dest);
                break;
            case 6:
                std::cout << "Enter source filename: ";
                std::cin >> src;
                std::cout << "Enter destination filename: ";
                std::cin >> dest;
                moveFile(src, dest);
                break;
            case 7:
                std::cout << "Enter filename to search: ";
                std::cin >> filename;
                searchFile(currentPath, filename);
                break;
            case 8:
                std::cout << "Enter filename: ";
                std::cin >> filename;
                std::cout << "Enter permissions (e.g., 755): ";
                std::cin >> perm;
                changePermissions(filename, perm);
                break;
            case 9:
                std::cout << MAGENTA << "Exiting File Explorer. Goodbye!\n" << RESET;
                return 0;
            default:
                std::cout << RED << "Invalid option! Try again.\n" << RESET;
        }
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
        system("clear");
    }
}

