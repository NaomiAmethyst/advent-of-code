#include <cstdint>
#include <iostream>
#include <limits>

class safe_lock {
  std::int32_t position = 50;
  std::uint32_t zero_count = 0;
public:
  std::uint32_t zero_counts() const;
  friend std::istream& operator>>(std::istream& stream, safe_lock& l);
};

std::istream& operator>>(std::istream& stream, safe_lock& l) {
  char c;
  std::int32_t rotation;
  stream.get(c);
  if (!stream || !(stream >> rotation)) {
    return stream;
  }
  stream.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  if (c == 'L') {
    rotation = -rotation;
    if (l.position == 0) {
      l.zero_count--;
    }
  } else if (c != 'R') {
    return stream;
  }
  l.position += rotation;
  if (l.position == 0) {
    l.zero_count++;
  } else if (l.position > 99) {
    l.zero_count += l.position / 100;
    l.position %= 100;
  } else if (l.position < 0) {
    l.zero_count += 1 + (-l.position) / 100;
    l.position = (l.position % 100 + 100) % 100;
  }
  return stream;
}

std::uint32_t safe_lock::zero_counts() const {
  return zero_count;
}

int main() {
  safe_lock l;
  while (std::cin >> l)
    ;
  std::cout << l.zero_counts() << std::endl;
  return EXIT_SUCCESS;
}
