// 1. Журнал лабораторных

// best выводит самый высокий балл. Если журнал пуст, выдаёт ошибку.
// Пример ввода:
// add 1 7
// best
// stop

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class LabError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

class ParseError : public LabError {
 public:
  using LabError::LabError;
};

class RangeError : public LabError {
 public:
  using LabError::LabError;
};

class StateError : public LabError {
 public:
  using LabError::LabError;
};

struct Entry {
  int id;
  int score;
};

void requireNoArguments(std::istream& input) {
  if (!(input >> std::ws).eof()) {
    throw ParseError("invalid arguments");
  }
}

void add(std::vector<Entry>& journal, std::istream& input) {
  Entry entry;
  if (!(input >> entry.id) || !std::isspace(input.peek()) ||
      !(input >> entry.score) || !(input >> std::ws).eof()) {
    throw ParseError("invalid arguments");
  }
  if (entry.score < 0 || entry.score > 10) {
    throw RangeError("score out of range");
  }
  journal.push_back(entry);
}

void undo(std::vector<Entry>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void list(const std::vector<Entry>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)";
  }
  for (std::size_t i = 0; i < journal.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << journal[i].id << ':' << journal[i].score;
  }
  std::cout << '\n';
}

int best(const std::vector<Entry>& journal) {
  if (journal.empty()) {
    throw StateError("empty journal");
  }
  return std::max_element(
             journal.begin(), journal.end(),
             [](const Entry& a, const Entry& b) { return a.score < b.score; })
      ->score;
}

int main() {
  std::vector<Entry> journal;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    try {
      if (command == "add") {
        add(journal, input);
      } else if (command == "undo") {
        requireNoArguments(input);
        undo(journal);
      } else if (command == "list") {
        requireNoArguments(input);
        list(journal);
      } else if (command == "best") {
        requireNoArguments(input);
        std::cout << best(journal) << '\n';
      } else if (command == "stop") {
        requireNoArguments(input);
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
