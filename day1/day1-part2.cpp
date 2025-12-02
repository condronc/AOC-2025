#include <cmath>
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

int countZeroCrossings(int start, int mv) {
  int direction = (mv > 0) ? 1 : -1;
  int crossings = 0;
  int delta = start;

  for (int i = 1; i <= std::abs(mv); ++i) {
    delta += direction;
    if (delta >= 100) delta -= 100;
    if (delta < 0) delta += 100;
    if (delta == 0) crossings++;
  }

  return crossings;
}

int main() {
  std::vector<std::string> lines = readInput("day1-part2-input.txt");
  int val = 50;
  int res = 0;

  for (const auto& line : lines) {
    int mv = std::stoi(line.substr(1));
    mv = (line[0] == 'R') ? mv : -mv;

    res += countZeroCrossings(val, mv);

    val = (val + mv) % 100;
    if (val < 0) val += 100;
  }

  std::cout << "Result: " << res << std::endl;
}