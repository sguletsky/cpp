// Страж захватывает учебный принтер по флагу busy.
// Дополнение ReloadPaper пополняет лоток принтера, use расходует один лист.
// При исключении released печатается перед error, а состояние принтера после
// catch проверяется по busy. Сообщение free означает, что флаг сброшен.

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

struct Printer {
  std::string name;
  bool busy = false;
  int paper = 0;
};

class PrinterGuard {
 public:
  explicit PrinterGuard(Printer& printer) : printer_(printer) {
    if (printer_.busy) {
      throw std::logic_error("printer busy");
    }
    printer_.busy = true;
    std::cout << "acquired " << printer_.name << '\n';
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  ~PrinterGuard() {
    printer_.busy = false;
    std::cout << "released " << printer_.name << '\n';
  }

  void ReloadPaper() {
    RequireAcquired();
    printer_.paper = kTrayCapacity;
  }

  void use() {
    RequireAcquired();
    if (printer_.paper == 0) {
      throw std::logic_error("out of paper");
    }
    --printer_.paper;
    std::cout << "using " << printer_.name << '\n';
  }

 private:
  static constexpr int kTrayCapacity = 100;

  void RequireAcquired() const {
    if (!printer_.busy) {
      throw std::logic_error("printer not acquired");
    }
  }

  Printer& printer_;
};

void PrintStatus(const Printer& printer) {
  std::cout << (printer.busy ? "busy" : "free") << '\n';
}

}  // namespace

int main() {
  Printer printer{"lab-printer"};
  {
    PrinterGuard guard(printer);
    guard.ReloadPaper();
    guard.use();
  }
  PrintStatus(printer);

  try {
    PrinterGuard guard(printer);
    throw std::runtime_error("simulated failure");
  } catch (const std::runtime_error& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  PrintStatus(printer);
}
