// Дополнительная команда filter_priority k оставляет заявки с priority >= k.
// Например, после add 1 1 5 и add 2 2 8 команды filter_priority 6 и print
// выводят 2:2:8.

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  explicit IsCourse(int course) : course_(course) {}

  bool operator()(const Request& request) const {
    return request.course == course_;
  }

 private:
  int course_;
};

void KeepMatching(std::vector<Request>& requests,
                  const std::function<bool(const Request&)>& matches) {
  std::erase_if(requests, [&matches](const Request& request) {
    return !matches(request);
  });
}

void PrintRequests(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  bool first = true;
  for (const Request& request : requests) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << request.id << ':' << request.course << ':' << request.priority;
    first = false;
  }
  std::cout << '\n';
}

bool AtEnd(std::istringstream& input) {
  input >> std::ws;
  return input.eof();
}

}  // namespace

int main() {
  std::vector<Request> requests;
  using Command = std::function<bool(std::istringstream&)>;
  const std::unordered_map<std::string, Command> commands{
      {"add",
       [&requests](std::istringstream& input) {
         Request request{};
         if (!(input >> request.id >> request.course >> request.priority) ||
             !AtEnd(input)) {
           return false;
         }
         requests.push_back(request);
         return true;
       }},
      {"print",
       [&requests](std::istringstream& input) {
         if (!AtEnd(input)) {
           return false;
         }
         PrintRequests(requests);
         return true;
       }},
      {"filter_course",
       [&requests](std::istringstream& input) {
         int course;
         if (!(input >> course) || !AtEnd(input)) {
           return false;
         }
         KeepMatching(requests, IsCourse(course));
         return true;
       }},
      {"sort_priority",
       [&requests](std::istringstream& input) {
         if (!AtEnd(input)) {
           return false;
         }
         std::stable_sort(requests.begin(), requests.end(),
                          [](const Request& left, const Request& right) {
                            return left.priority > right.priority;
                          });
         return true;
       }},
      {"filter_priority",
       [&requests](std::istringstream& input) {
         int minimum;
         if (!(input >> minimum) || !AtEnd(input)) {
           return false;
         }
         KeepMatching(requests, [minimum](const Request& request) {
           return request.priority >= minimum;
         });
         return true;
       }},
  };

  for (std::string line; std::getline(std::cin, line);) {
    std::istringstream input(line);
    std::string command;
    if (!(input >> command)) {
      continue;
    }
    if (command == "quit" && AtEnd(input)) {
      break;
    }

    const auto handler = commands.find(command);
    if (handler == commands.end() || !handler->second(input)) {
      std::cout << "error\n";
    }
  }
}
