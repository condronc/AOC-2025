#include <fstream>
#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> readInput(const std::string& input) {
  std::vector<std::string> lines;
  std::ifstream file(input);

  if (!file) {
    std::cerr << "Error" << std::endl;
    return lines;
  }

  std::string line;
  while (std::getline(file, line)) {
    if (!line.empty()) {
      lines.push_back(line);
    }
  }
  return lines;
}

int main() {
  std::vector<std::string> lines = readInput("day1-part1-input.txt");
  int val = 50;
  int res = 0;

  for (const auto& line : lines) {
    char dir = line[0];
    int mv = std::stoi(line.substr(1));
    (dir == 'R') ? val += mv : val -= mv;
    val %= 100;
    if (val == 0) {
      res++;
    }
  }

  std::cout << "Result: " << res << std::endl;
  return 0;
}