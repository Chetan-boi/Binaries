#include "colors.hpp"
#include "contents.hpp"
#include "utils.hpp"

#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fail("Missing project name.");
    printHelp();
    return 1;
  }

  std::string firstArg = argv[1];

  if (firstArg == "--help" || firstArg == "-h" || firstArg == "help") {
    printHelp();
    return 0;
  }
  if (firstArg == "--version" || firstArg == "-v") {
    printVersion();
    return 0;
  }
  if (firstArg.starts_with("-")) {
    return fail("Unknown option '" + firstArg + "'. Use --help for usage.");
  }

  const std::string &name = firstArg;
  fs::path root = name;
  std::string error;

  if (fs::exists(root)) {
    return fail(
        "'" + name +
        "' already exists. Choose a different name or remove it first.");
  }

  std::cout << Color::BOLD << Color::BRIGHT_CYAN
            << "[*] Initializing new C++ project: " << Color::BRIGHT_GREEN
            << "'" << name << "'" << Color::RESET << "\n\n";

  printStep("Creating directory structure...");
  for (const char *dir : {"src", "include"}) {
    if (!makeDirectory(root / dir, error))
      return fail(error);
  }

  printStep("Generating CMakeLists.txt...");
  if (!writeFile(root / "CMakeLists.txt",
                 replaceAll(cmakeTemplate, "@NAME@", name), error))
    return fail(error);

  printStep("Setting up CMake File API query...");
  fs::path queryDir = root / "build" / ".cmake" / "api" / "v1" / "query";
  if (!makeDirectory(queryDir, error) ||
      !writeFile(queryDir / "codemodel-v2", "", error))
    return fail(error);

  printStep("Generating starter source file...");
  if (!writeFile(root / "src" / "main.cpp", mainTemplate, error))
    return fail(error);

  std::cout << "\n"
            << Color::BOLD << Color::BRIGHT_GREEN << "[✓] Project '" << name
            << "' created successfully!" << Color::RESET << "\n";
  return 0;
}
