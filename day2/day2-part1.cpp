#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>
/*
  ID = (first ID) - (last ID)
  invalid IDs are any ID which is made only of some sequence of digits
  repeated twice 11-22 has two invalid IDs,                   11 and 22.
  95-115 has one invalid ID,                   99.
  998-1012 has one invalid ID,                 1010.
  1188511880-1188511890 has one invalid ID,    1188511885.
  222220-222224 has one invalid ID,            222222.
  446443-446449 has one invalid ID,            446446.
  38593856-38593862 has one invalid ID,        38593859.
  ----------
  these ranges contain no invalid IDs:
  565653-565659
  824824821-824824827
  2121212118-2121212124
  1698522-1698528
*/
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
  if (n % 2 != 0) return false;

  long long half = n / 2;
  for (int i = 0; i < half; ++i) {
    if (s[i] != s[i + half]) return false;
  }
  return true;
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