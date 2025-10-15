#pragma once

#include <string>
#include <vector>
#include <regex>

class FileWriter {
  public:
    std::vector<std::string> lines;

    FileWriter(std::vector<std::string> lines);

    // Replace elements in all lines, based on regex
    void replace(
      std::regex regex,
      std::string replacement
    );

    // Print the lines
    void debug_display();

    // Write the lines to a file
    void write_to_file(std::string filename);
};


void test();

void make_directory(std::string directory_name);
