// 5. RAII-страж ресурса

// PrinterGuard занимает слот принтера. rename меняет имя в сообщениях.
// При исключении released идёт перед error, а free подтверждает освобождение.

#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
 public:
  explicit PrinterGuard(const std::string& name) : name_(name) {
    if (!available()) {
      throw std::runtime_error("printer is busy");
    }
    std::cout << "acquired " << name_ << '\n';
    busy_ = true;
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  ~PrinterGuard() {
    busy_ = false;
    std::cout << "released " << name_ << '\n';
  }

  void use() const {
    if (busy_) {
      std::cout << "using " << name_ << '\n';
    }
  }

  static bool available() { return !busy_; }

  void rename(const std::string& name) { name_ = name; }

 private:
  std::string name_;
  inline static bool busy_ = false;
};

void printStatus() {
  std::cout << (PrinterGuard::available() ? "free" : "busy") << '\n';
}

int main() {
  {
    PrinterGuard printer("lab-printer");
    printer.use();
  }
  printStatus();

  try {
    PrinterGuard printer("lab-printer");
    throw std::runtime_error("simulated failure");
  } catch (const std::runtime_error& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  printStatus();
}
