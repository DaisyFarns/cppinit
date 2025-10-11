#include <iostream>
#include <string>

using namespace std;

string version = "0.1.0";

int print_version() {
  cout << "cppinit: " << version << endl;
  return 0;
}

int print_help() {
  cout << "demo help" << endl;
  return 0;
}

class ArgumentParser {};

int main(int argc, char* argv[]) {
  cout << "argc: " << argc << endl;

  // Print help
  if (argc <= 1) {
    int rnt = print_help();

    if (rnt == 0) {
      return 1;
    } else {
      return rnt;
    }
  }

  for (int var = 1; var < argc; var++) {
    cout << "Arg: " << argv[var] << endl;
  }
  
  return 0;
}
