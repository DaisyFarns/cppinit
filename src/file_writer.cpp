#include "file_writer.h"

#include <iostream>
#include <string>
#include <type_traits>
#include <vector>
#include <regex>
#include <fstream>
#include <filesystem>

FileWriter::FileWriter(std::vector<std::string> lines) {
  this->lines = lines;
};

void FileWriter::replace(std::regex regex, std::string replacement) {
  for (int line_index = 0; line_index < this->lines.size(); line_index++) {


    std::string new_line = std::regex_replace(
      this->lines[line_index],
      regex,
      replacement
    );

    this->lines[line_index] = new_line;
  }
}

void FileWriter::debug_display() {
  for (int line_index = 0; line_index < this->lines.size(); line_index++) {
    std::cout << this->lines[line_index] << std::endl;
  }
}

void FileWriter::write_to_file(std::string filename) {
  std::ofstream file(filename);

  for (int i = 0; i < this->lines.size(); i++) {
    file << this->lines[i] << std::endl;
  }
}

void test() {
  std::vector<std::string> vec;
  vec.push_back("Hello world!");
  vec.push_back("This contains a [TEMPLATE] element");
  vec.push_back("Which is lovely :3");

  FileWriter f = FileWriter(vec);

  f.debug_display();

  f.replace(std::regex(R"(\[TEMPLATE\])"), "Alice");

  std::cout << std::endl;

  f.debug_display();

  f.write_to_file("alice.txt");

  make_directory("myepicdir");
}

void make_directory(std::string directory_name) {
  std::filesystem::create_directory(directory_name);
}
