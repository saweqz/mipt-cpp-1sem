// 3. Буфер черновика курсовой

// Copy-and-swap в копирующем operator= делает копию и вызывает swap.
// Move-and-swap в перемещающем operator= переносит буфер и вызывает swap.
// Команда move a a сохраняет текст.

#include <algorithm>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

class Draft {
 public:
  Draft() = default;
  ~Draft() { delete[] data_; }

  Draft(const Draft& other) {
    if (other.size_ > 0) {
      data_ = new char[other.size_ + 1];
      std::memcpy(data_, other.data_, other.size_ + 1);
      size_ = capacity_ = other.size_;
    }
  }

  Draft(Draft&& other) noexcept { swap(other); }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    swap(copy);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    Draft moved(std::move(other));
    swap(moved);
    return *this;
  }

  void append(const std::string& text) {
    if (text.empty()) {
      return;
    }
    const auto limit = std::numeric_limits<std::size_t>::max() - 1;
    if (text.size() > limit - size_) {
      throw std::length_error("draft too long");
    }
    const auto newSize = size_ + text.size();
    if (newSize > capacity_) {
      const auto newCapacity =
          capacity_ <= limit / 2 ? std::max(newSize, capacity_ * 2) : newSize;
      char* buffer = new char[newCapacity + 1];
      if (size_ > 0) {
        std::memcpy(buffer, data_, size_);
      }
      delete[] data_;
      data_ = buffer;
      capacity_ = newCapacity;
    }
    std::memcpy(data_ + size_, text.data(), text.size());
    size_ = newSize;
    data_[size_] = '\0';
  }

  void clear() {
    size_ = 0;
    if (data_) {
      data_[0] = '\0';
    }
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size_ == 0) {
      return out << "(empty)";
    }
    return out.write(draft.data_, draft.size_);
  }

 private:
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;

  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }
};

bool runCommand(const std::string& command, std::istream& input,
                std::map<std::string, Draft>& drafts) {
  std::string name;
  if (!(input >> name)) {
    return false;
  }
  if (command == "new" && (input >> std::ws).eof()) {
    drafts[name].clear();
    return true;
  }
  auto dst = drafts.find(name);
  if (dst == drafts.end()) {
    return false;
  }

  std::string arg;
  if (command == "show" && (input >> std::ws).eof()) {
    std::cout << dst->second << '\n';
  } else if (command == "append" && (input >> arg) &&
             (input >> std::ws).eof()) {
    dst->second.append(arg);
  } else if ((command == "copy" || command == "move") && (input >> arg) &&
             (input >> std::ws).eof()) {
    auto src = drafts.find(arg);
    if (src == drafts.end()) {
      return false;
    }
    if (command == "copy") {
      dst->second = src->second;
    } else {
      dst->second = std::move(src->second);
    }
  } else {
    return false;
  }
  return true;
}

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    if (command == "quit" && (input >> std::ws).eof()) {
      break;
    }
    if (!runCommand(command, input, drafts)) {
      std::cout << "error\n";
    }
  }
}
