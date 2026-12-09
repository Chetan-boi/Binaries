#pragma once

#include "colors.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

inline void printHelp() {
  std::cout << Color::BOLD << Color::BRIGHT_CYAN << "Cnew" << Color::RESET
            << " - " << Color::DIM << "Modern C++ Project Generator"
            << Color::RESET << "\n\n"
            << Color::BOLD << Color::BRIGHT_YELLOW << "Usage:" << Color::RESET
            << "\n"
            << "  " << Color::CYAN << "Cnew" << Color::RESET << " "
            << Color::GREEN << "<projectName>" << Color::RESET << "\n"
            << "  " << Color::CYAN << "Cnew" << Color::RESET << " "
            << Color::WHITE << "--help" << Color::RESET << " | " << Color::WHITE
            << "-h" << Color::RESET << "\n"
            << "  " << Color::CYAN << "Cnew" << Color::RESET << " "
            << Color::WHITE << "--version" << Color::RESET << " | "
            << Color::WHITE << "-v" << Color::RESET << "\n\n"
            << Color::BOLD << Color::BRIGHT_YELLOW
            << "Description:" << Color::RESET << "\n"
            << "  Scaffolds a modern C++20 project with a standard directory "
               "structure,\n"
            << "  pre-configured CMakeLists.txt, and CMake File API query "
               "support.\n\n"
            << Color::BOLD << Color::BRIGHT_YELLOW << "Options:" << Color::RESET
            << "\n"
            << "  " << Color::BRIGHT_CYAN << "-h, --help" << Color::RESET
            << "       Display this help message\n"
            << "  " << Color::BRIGHT_CYAN << "-v, --version" << Color::RESET
            << "    Display version information\n\n"
            << Color::BOLD << Color::BRIGHT_YELLOW << "Example:" << Color::RESET
            << "\n"
            << "  " << Color::CYAN << "Cnew " << Color::GREEN << "MyAwesomeApp"
            << Color::RESET << "\n";
}

inline void printVersion() {
  std::cout << Color::BOLD << Color::BRIGHT_CYAN << "Cnew" << Color::RESET
            << " version " << Color::BRIGHT_GREEN << CNEW_VERSION
            << Color::RESET << "\n";
}

inline void printStep(const std::string &message) {
  std::cout << Color::BOLD << Color::BLUE << "[+] " << Color::RESET << message
            << "\n";
}

inline int fail(const std::string &message) {
  std::cerr << Color::BOLD << Color::BRIGHT_RED << "[!] Error: " << Color::RESET
            << message << "\n";
  return 1;
}

inline bool makeDirectory(const std::filesystem::path &path,
                          std::string &error) {
  std::error_code ec;
  std::filesystem::create_directories(path, ec);
  if (ec) {
    error =
        "Failed to create directory '" + path.string() + "': " + ec.message();
    return false;
  }
  return true;
}

inline bool writeFile(const std::filesystem::path &path,
                      const std::string &contents, std::string &error) {
  std::ofstream file(path);
  if (!file) {
    error = "Failed to create " + path.string();
    return false;
  }
  if (!(file << contents)) {
    error = "Failed to write " + path.string();
    return false;
  }
  return true;
}

inline std::string replaceAll(std::string text, const std::string &from,
                              const std::string &to) {
  for (size_t pos = 0; (pos = text.find(from, pos)) != std::string::npos;
       pos += to.size()) {
    text.replace(pos, from.size(), to);
  }
  return text;
}
