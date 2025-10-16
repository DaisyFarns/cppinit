#include <cstring>
#include <exception>
#include <iostream>
#include <string>
#include <stdexcept>

#include "initialisation.h"

auto version = "0.1.0";

class ArgumentParser {
  private:

    std::string project_name;
    
    int print_help() {
      std::cout << "cppinit PROJECT: Initalise C++ CMake project" << std::endl;
      std::cout << "Use a project name as a argument to make a C++ project" << std::endl;
      std::cout << "that can be easily managed" << std::endl;
      return 0;
    }

    int print_version() {
      std::cout << "cppinit: " << version << std::endl;
      return 0;
    }

    int create_project() {
      std::cout << "Making project: " << this->project_name  << "..." << std::endl;

      init::create_hello_world();
      init::create_build_directory();
      init::create_cmake_file(this->project_name);

      return 0;
    }

  public:
    int parse_args(int argc, char* argv[]) {
      
      // Print help
      if (argc <= 1) {
        int rnt = print_help();

        if (rnt == 0) {
          return 1;
        } else {
          return rnt;
        }
      }

      this->project_name = "";
      bool help = false;
      bool version = false;

      for (int var = 1; var < argc; var++) {
        char* this_arg = argv[var];

        if (strcmp(this_arg, "--help") == 0 || strcmp(this_arg, "-h") == 0) {
          return print_help();
        }

        else if (
          strcmp(this_arg, "--version") == 0 ||
          strcmp(this_arg, "-v") == 0
        ) {
          return print_version();
        }

        else if (strncmp(this_arg, "-", 1) == 0) {
          std::string error_string = "Unregonised argument: ";
          error_string.append(this_arg);
          
          throw std::runtime_error(error_string);
        }

        // If project name has already been specifed
        else if (!this->project_name.empty()) {
          throw std::runtime_error(
            "Only one project name can be specifed at a time"
          );
        }

        else {
          this->project_name = this_arg;
        }

        
      }

      this->create_project();
      
      return 0;
    }

};

int main(int argc, char* argv[]) {
  try {
    return ArgumentParser().parse_args(argc, argv);
  }

  catch (const std::exception& e) {
    std::cout << "cppinit: " << e.what() << std::endl;
  }
}
