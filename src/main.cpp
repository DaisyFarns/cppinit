#include <cstring>
#include <exception>
#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

auto version = "0.1.0";

class ArgumentParser {
  private:
    int print_help() {
      cout << "demo help" << endl;
      return 0;
    }

    int print_version() {
      cout << "cppinit: " << version << endl;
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

      cout << "argc: " << argc << endl;

      string project_name = "";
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
          string error_string = "Unregonised argument: ";
          error_string.append(this_arg);
          
          throw runtime_error(error_string);
        }

        // If project name has already been specifed
        else if (!project_name.empty()) {
          throw runtime_error(
            "Only one project name can be specifed at a time"
          );
        }

        else {
          project_name = this_arg;
        }
      }

      return 0;
    }
};

int main(int argc, char* argv[]) {
  try {
    return ArgumentParser().parse_args(argc, argv);
  }

  catch (const exception& e) {
    cout << "cppinit: " << e.what() << endl;
  }
}
