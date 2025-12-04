#include <iostream>
#include <set>
#include <vector>
#include <algorithm>
#include <ranges>

class cell {
  bool present;
  std::set<cell*> neighbors;
public:
  cell() = default;
  cell(bool present) : present(present) {}

  void make_neighbor(cell& other) {
    neighbors.insert(&other);
    other.neighbors.insert(this);
  }

  bool is_present() const {
    return present;
  }

  bool is_accessible() const {
    return present && std::ranges::count_if(neighbors, [](cell* cell) {
      return cell->present;
    }) < 4;
  }

  void mark_present() {
    present = true;
  }

  void evict() {
    present = false;
  }
};

class grid {
  std::vector<std::vector<cell>> cells;

  void add_row(std::vector<bool>& row_data) {
    std::size_t row_index = cells.size();
    std::vector<cell>& row = cells.emplace_back(row_data.size());
    for (auto [col_index, cell]
        : std::views::zip(row | std::ranges::views::enumerate, row_data)
        | std::views::filter([](const auto& pair) { return std::get<1>(pair); })
        | std::views::transform([](const auto& pair) { return std::get<0>(pair); })) {
      cell.mark_present();
      if (row_index > 0) {
        if (col_index > 0) {
          cell.make_neighbor(cells[row_index - 1][col_index - 1]);
        }
        cell.make_neighbor(cells[row_index - 1][col_index]);
        if (col_index + 1 < cells[row_index - 1].size()) {
          cell.make_neighbor(cells[row_index - 1][col_index + 1]);
        }
      }
      if (col_index > 0) {
        cell.make_neighbor(cells[row_index][col_index - 1]);
      }
    }
  }
public:
  std::size_t count_accessible() const {
    return std::ranges::count_if(cells | std::views::join, [](auto& cell) {
      return cell.is_accessible();
    });
  }

  std::size_t count_evictable() {
    std::size_t evicted = 0;
    for (;;) {
      bool changed = false;
      for (auto& cell
          : cells
          | std::views::join
          | std::views::filter([](const auto& cell) {
            return cell.is_accessible();
          })) {
        cell.evict();
        evicted++;
        changed = true;
      }
      if (!changed) {
        return evicted;
      }
    }
  }

  friend std::istream& operator>>(std::istream& stream, grid& g) {
    while (stream && stream.peek() != EOF) {
      std::vector<bool> v;
      while (stream.peek() == '.' || stream.peek() == '@') {
        v.push_back(stream.get() == '@');
      }
      g.add_row(v);
      stream.ignore(1, '\n');
    }
    return stream;
  }

  friend std::ostream& operator<<(std::ostream& stream, const grid& g) {
    for (auto& row : g.cells) {
      for (auto& cell : row) {
        stream << (cell.is_accessible() ? 'x' : cell.is_present() ? '@' : '.');
      }
      stream << std::endl;
    }
    return stream;
  }
};

int main() {
  grid g;
  std::cin >> g;
  std::cout << g.count_evictable() << std::endl;
  return EXIT_SUCCESS;
}
