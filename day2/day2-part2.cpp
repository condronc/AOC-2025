#include <fstream>
#include <iostream>
#include <regex>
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
  while (std::getline(file, line, ',')) {
    if (!line.empty()) {
      lines.push_back(line);
    }
  }
  return lines;
}

bool isInvalidID(long long ID) {
  std::string s = std::to_string(ID);
  long long n = s.size();

  for (long long k = 1; k <= n / 2; ++k) {
    if (n % k != 0) continue;

    long long times = n / k;
    if (times < 2) continue;

    bool valid = true;
    for (long long i = 0; i < n; ++i) {
      if (s[i] != s[i % k]) {
        valid = false;
        break;
      }
    }
    if (valid) return true;
  }
  return false;
}

long long sumInvalidIDs(long long a, long long b) {
  long long sum = 0;
  for (long long id = a; id <= b; ++id) {
    if (isInvalidID(id)) {
      sum += id;
    }
  }
  return sum;
}

int main() {
  auto lines = readInput("day2-part1-input.txt");

  long long total = 0;
  for (const auto& s : lines) {
    long long a, b;
    char dash;
    std::stringstream ss(s);
    ss >> a >> dash >> b;

    total += sumInvalidIDs(a, b);
  }

  std::cout << total << std::endl;
  return 0;
}