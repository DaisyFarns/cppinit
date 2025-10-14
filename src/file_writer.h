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

   void debug_display();
};


void test();
