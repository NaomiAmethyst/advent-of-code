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

class validator {
  const std::vector<std::uint64_t> powers{
    1ULL, 10ULL, 100ULL,
    1'000ULL, 10'000ULL, 100'000ULL,
    1'000'000ULL, 10'000'000ULL, 100'000'000ULL,
    1'000'000'000ULL, 10'000'000'000ULL, 100'000'000'000ULL,
    1'000'000'000'000ULL, 10'000'000'000'000ULL, 100'000'000'000'000ULL,
    1'000'000'000'000'000ULL, 10'000'000'000'000'000ULL, 100'000'000'000'000'000ULL,
    1'000'000'000'000'000'000ULL, 10'000'000'000'000'000'000ULL,
  };

  bool repeated_one(std::uint64_t n, std::uint64_t e, std::uint64_t times) const {
    if (times == 1) {
      return true;
    }
    return n >= powers[e * times - 1]
      && n < powers[e * times]
      && (n / powers[e] % powers[e]) == (n % powers[e])
      && repeated_one(n / powers[e], e, times - 1);
  }

  bool repeated_max(std::uint64_t n, std::uint64_t e, std::uint64_t times) const {
    if (times == 1) {
      return false;
    }
    return repeated_one(n, e, times) || repeated_max(n, e, times - 1);
  };
public:
  bool repeated(std::uint64_t n, std::uint64_t e) const {
    return repeated_max(n, e, 20 - e);
  };
};

int main() {
  range_set rs;
  validator v;
  std::cin >> rs;
  auto sum = std::ranges::fold_left(
      rs.view() | std::views::filter([&](auto n) {
        return std::ranges::any_of(std::ranges::views::iota(1, 10), [=](std::uint64_t e) {
          return v.repeated(n, e);
        });
      })/* | std::views::transform([](std::uint64_t n) {
        std::cout << n << std::endl;
        return n;
      })*/,
    0, std::plus<std::uint64_t>{});
  std::cout << sum << std::endl;
  return EXIT_SUCCESS;
}
