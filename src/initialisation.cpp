#include "initialisation.h"

#include <vector>

#include "file_writer.h"

void init::create_build_directory() {
  make_directory("build");
}

void init::create_hello_world() {
  // Create the src directory
  make_directory("src");

  std::vector<std::string> hello_world_lines;

  std::string lines[] = {
    "#include <iostream>",
    "",
    "int main() {",
    "\tstd::cout << \"hello, world\";",
    "\treturn 0;",
    "}"
  };

  for (auto line : lines) {
    hello_world_lines.push_back(line);
  }

  FileWriter hello_file(hello_world_lines);
  hello_file.write_to_file("src/main.cpp");
}

void init::create_cmake_file(std::string project_name) {
  
  std::string lines[] = {
    "cmake_minimum_required(VERSION 3.10)",
    "project(PROJECTNAME)",
    "add_executable(PROJECTNAME src/main.cpp)"
  };

  std::vector<std::string> cmake_lines;

  
  for (auto line : lines) {
    cmake_lines.push_back(line);
  }

  FileWriter cmake_file(cmake_lines);
  cmake_file.replace(std::regex("PROJECTNAME"), project_name);
  cmake_file.write_to_file("CMakeLists.txt");
}
