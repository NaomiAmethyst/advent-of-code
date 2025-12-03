#include <iostream>
#include <cstdint>
#include <vector>
#include <ranges>
#include <algorithm>

class range {
  std::uint64_t first;
  std::uint64_t last;
public:
  auto begin() const {
    return std::ranges::begin(std::ranges::views::iota(first, last + 1));
  }

  auto end() const {
    return std::ranges::end(std::ranges::views::iota(first, last + 1));
  }

  friend std::istream& operator>>(std::istream& stream, range& r);
};

std::istream& operator>>(std::istream& stream, range& r) {
  stream >> r.first;
  stream.ignore(1, '=');
  stream >> r.last;
  return stream;
}

class range_set {
  std::vector<range> ranges;
public:
  auto view() const {
    return ranges | std::views::join;
  }

  friend std::istream& operator>>(std::istream& stream, range_set& rs);
};

std::istream& operator>>(std::istream& stream, range_set& rs) {
  range r;
  stream >> r;
  rs.ranges.push_back(r);
  while (stream.peek() == ',') {
    stream.ignore(1, ',');
    stream >> r;
    rs.ranges.push_back(r);
  }
  if (stream.peek() == '\n') {
    stream.ignore(1, '\n');
  }
  return stream;
}

int main() {
  range_set rs;
  std::cin >> rs;
  auto sum = std::ranges::fold_left(
      rs.view() | std::views::filter([](auto n) {
        auto repeated = [=](std::uint64_t divisor) {
          return n >= divisor * divisor / 10
            && n < divisor * divisor
            && (n / divisor) == (n % divisor);
        };
        return repeated(1e1)
          || repeated(1e2)
          || repeated(1e3)
          || repeated(1e4)
          || repeated(1e5)
          || repeated(1e6)
          || repeated(1e7)
          || repeated(1e8)
          || repeated(1e9);
      }),
    0, std::plus<std::uint64_t>{});
  std::cout << sum << std::endl;
  return EXIT_SUCCESS;
}
