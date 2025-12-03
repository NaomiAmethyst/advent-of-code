#include <iostream>
#include <cstdint>
#include <vector>
#include <algorithm>

class bank {
  std::vector<std::uint32_t> batteries;
  std::uint64_t max_joltage_impl(std::uint64_t n, auto iterator, std::uint64_t result) const {
    if (n == 0) {
      return result;
    }

    iterator = std::max_element(iterator, batteries.end() - (n - 1));
    return max_joltage_impl(n - 1, iterator + 1, result * 10 + *iterator);
  }
public:
  std::uint64_t max_joltage(std::uint64_t n) const {
    return max_joltage_impl(n, batteries.begin(), 0);
  }

  friend std::istream& operator>>(std::istream& stream, bank& b);
};

std::istream& operator>>(std::istream& stream, bank& b) {
  char c;
  while (stream && std::isdigit(stream.peek())) {
    stream >> c;
    b.batteries.push_back(c - '0');
  }
  stream.ignore(1, '\n');
  return stream;
}

int main() {
  std::uint64_t sum = 0;
  while (std::cin) {
    bank b;
    std::cin >> b;
    if (!std::cin) {
      break;
    }
    sum += b.max_joltage(12);
  }
  std::cout << sum << std::endl;
  return EXIT_SUCCESS;
}
