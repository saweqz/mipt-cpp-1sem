// 4. Фильтр заявок в деканат

// filter_priority k оставляет заявки с приоритетом не ниже k.

#include <algorithm>
#include <cctype>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

bool readRequest(std::istream& input, Request& request) {
  return (input >> request.id) && std::isspace(input.peek()) &&
         (input >> request.course) && std::isspace(input.peek()) &&
         (input >> request.priority) && (input >> std::ws).eof();
}

struct IsCourse {
  int course;

  bool operator()(const Request& request) const {
    return request.course == course;
  }
};

void filter(std::vector<Request>& requests,
            const std::function<bool(const Request&)>& keep) {
  std::erase_if(requests, std::not_fn(keep));
}

void print(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)";
  }
  for (std::size_t i = 0; i < requests.size(); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    const auto& request = requests[i];
    std::cout << request.id << ':' << request.course << ':' << request.priority;
  }
  std::cout << '\n';
}

int main() {
  std::vector<Request> requests;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;

    Request request{};
    int value;
    if (command == "add" && readRequest(input, request)) {
      requests.push_back(request);
    } else if (command == "print" && (input >> std::ws).eof()) {
      print(requests);
    } else if (command == "filter_course" && (input >> value) &&
               (input >> std::ws).eof()) {
      filter(requests, IsCourse{value});
    } else if (command == "filter_priority" && (input >> value) &&
               (input >> std::ws).eof()) {
      filter(requests,
             [value](const Request& r) { return r.priority >= value; });
    } else if (command == "sort_priority" && (input >> std::ws).eof()) {
      std::stable_sort(requests.begin(), requests.end(),
                       [](const Request& a, const Request& b) {
                         return a.priority > b.priority;
                       });
    } else if (command == "quit" && (input >> std::ws).eof()) {
      break;
    } else {
      std::cout << "error\n";
    }
  }
}
