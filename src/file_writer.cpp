#include "file_writer.h"

#include <iostream>
#include <string>
#include <vector>
#include <regex>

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
}
