// 2. Универсальная пара

// PairValue требует сравнения через == и вывода через <<.
// Pair<std::vector<int>, int> не подойдёт из-за отсутствия <<.
// hasKey сравнивает first с ключом поиска.

#include <algorithm>
#include <cctype>
#include <concepts>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

template <class T>
concept PairValue =
    std::equality_comparable<T> && requires(std::ostream& out, const T& value) {
      { out << value } -> std::same_as<std::ostream&>;
    };

template <PairValue First, PairValue Second>
class Pair {
 public:
  First first;
  Second second;

  Pair(First key, Second value)
      : first(std::move(key)), second(std::move(value)) {}

  bool operator==(const Pair&) const = default;

  bool hasKey(const First& key) const { return first == key; }

  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    return out << '(' << pair.first << ", " << pair.second << ')';
  }
};

template <class First, class Second>
bool runCommand(const std::string& command, std::istream& input,
                std::vector<Pair<First, Second>>& journal) {
  if (command == "put") {
    First key{};
    Second value{};
    if (!(input >> key) || !std::isspace(input.peek()) || !(input >> value) ||
        !(input >> std::ws).eof()) {
      return false;
    }
    journal.emplace_back(std::move(key), std::move(value));
  } else if (command == "print" && (input >> std::ws).eof()) {
    for (std::size_t i = 0; i < journal.size(); ++i) {
      if (i > 0) {
        std::cout << ' ';
      }
      std::cout << journal[i];
    }
    std::cout << '\n';
  } else if (command == "eq") {
    int i, j;
    if (!(input >> i) || !std::isspace(input.peek()) || !(input >> j) ||
        !(input >> std::ws).eof() || i < 0 || j < 0 ||
        std::cmp_greater_equal(i, journal.size()) ||
        std::cmp_greater_equal(j, journal.size())) {
      return false;
    }
    std::cout << (journal[i] == journal[j] ? "equal" : "not equal") << '\n';
  } else {
    return false;
  }
  return true;
}

bool findRoom(std::istream& input,
              const std::vector<Pair<std::string, int>>& rooms) {
  std::string name;
  if (!(input >> name) || !(input >> std::ws).eof()) {
    return false;
  }
  auto it = std::find_if(rooms.begin(), rooms.end(),
                         [&](const auto& room) { return room.hasKey(name); });
  if (it == rooms.end()) {
    return false;
  }
  std::cout << *it << '\n';
  return true;
}

int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command, journal;
    input >> command;
    if (command == "quit" && (input >> std::ws).eof()) {
      break;
    }
    input >> journal;
    bool ok = false;
    if (journal == "room") {
      ok = command == "find" ? findRoom(input, rooms)
                             : runCommand(command, input, rooms);
    } else if (journal == "course") {
      ok = runCommand(command, input, courses);
    }
    if (!ok) {
      std::cout << "error\n";
    }
  }
}
