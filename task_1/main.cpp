// Дополнительная команда best выводит запись с наибольшим баллом.
// При равных баллах выбирается первая добавленная запись.
// Пример ввода:
//   add 1 4
//   add 2 9
//   best
//   stop
// Вывод: 2:9

#include <cstddef>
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

void CheckEndOfCommand(std::istream& input) {
  std::string extra;
  if (input >> extra) {
    throw ParseError("unexpected arguments");
  }
}

void AddEntry(std::vector<Entry>& entries, std::istream& input) {
  Entry entry{};
  if (!(input >> entry.id >> entry.score)) {
    throw ParseError("expected id and score");
  }
  CheckEndOfCommand(input);
  if (entry.score < 0 || entry.score > 10) {
    throw RangeError("score out of range");
  }
  entries.push_back(entry);
}

void UndoLastEntry(std::vector<Entry>& entries) {
  if (entries.empty()) {
    throw StateError("nothing to undo");
  }
  entries.pop_back();
}

void PrintEntry(const Entry& entry) {
  std::cout << entry.id << ':' << entry.score;
}

void PrintEntries(const std::vector<Entry>& entries) {
  if (entries.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  PrintEntry(entries.front());
  for (std::size_t i = 1; i < entries.size(); ++i) {
    std::cout << ' ';
    PrintEntry(entries[i]);
  }
  std::cout << '\n';
}

void PrintBestEntry(const std::vector<Entry>& entries) {
  if (entries.empty()) {
    throw StateError("journal is empty");
  }

  const Entry* best = &entries.front();
  for (const Entry& entry : entries) {
    if (entry.score > best->score) {
      best = &entry;
    }
  }
  PrintEntry(*best);
  std::cout << '\n';
}

int main() {
  std::vector<Entry> entries;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    if (!(input >> command)) {
      continue;
    }

    try {
      if (command == "add") {
        AddEntry(entries, input);
      } else if (command == "undo") {
        CheckEndOfCommand(input);
        UndoLastEntry(entries);
      } else if (command == "list") {
        CheckEndOfCommand(input);
        PrintEntries(entries);
      } else if (command == "best") {
        CheckEndOfCommand(input);
        PrintBestEntry(entries);
      } else if (command == "stop") {
        CheckEndOfCommand(input);
        break;
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
