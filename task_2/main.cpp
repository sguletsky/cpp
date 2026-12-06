// PairPart требует тип объекта, который можно переместить, сравнить на
// равенство и вывести в ostream. Pair<std::vector<int>, int> не подходит:
// у std::vector<int> нет оператора вывода в ostream.
// Дополнение: Swapped() возвращает пару с обратным порядком полей.
// Команда swap_parts room i или swap_parts course i печатает такую пару,
// не меняя журнал. Индексация с нуля.

#include <concepts>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T>
concept PairPart =
    std::is_object_v<T> && std::move_constructible<T> &&
    std::equality_comparable<T> && requires(std::ostream& out, const T& value) {
      { out << value } -> std::same_as<std::ostream&>;
    };

template <PairPart First, PairPart Second>
class Pair {
 public:
  First first;
  Second second;

  Pair(First first_value, Second second_value)
      : first(std::move(first_value)), second(std::move(second_value)) {}

  bool operator==(const Pair& other) const = default;

  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    return out << '(' << pair.first << ", " << pair.second << ')';
  }

  Pair<Second, First> Swapped() const
    requires std::copy_constructible<First> && std::copy_constructible<Second>
  {
    return Pair<Second, First>(second, first);
  }
};

bool NoMoreArguments(std::istream& input) {
  input >> std::ws;
  return input.eof();
}

template <typename Number>
bool ReadNumber(std::istream& input, Number& number) {
  std::string word;
  if (!(input >> word)) {
    return false;
  }
  std::istringstream token(word);
  return (token >> number) && token.eof();
}

bool ReadIndex(std::istream& input, std::size_t count, std::size_t& index) {
  long long value = 0;
  if (!ReadNumber(input, value) || value < 0 || !std::cmp_less(value, count)) {
    return false;
  }
  index = static_cast<std::size_t>(value);
  return true;
}

template <typename Entry>
bool HandleJournalCommand(const std::string& command, std::istream& input,
                          const std::vector<Entry>& journal) {
  if (command == "print" && NoMoreArguments(input)) {
    for (std::size_t i = 0; i < journal.size(); ++i) {
      if (i != 0) {
        std::cout << ' ';
      }
      std::cout << journal[i];
    }
    std::cout << '\n';
    return true;
  }

  if (command == "eq") {
    std::size_t left = 0;
    std::size_t right = 0;
    if (!ReadIndex(input, journal.size(), left) ||
        !ReadIndex(input, journal.size(), right) || !NoMoreArguments(input)) {
      return false;
    }
    std::cout << (journal[left] == journal[right] ? "equal" : "not equal")
              << '\n';
    return true;
  }

  if (command == "swap_parts") {
    std::size_t index = 0;
    if (!ReadIndex(input, journal.size(), index) || !NoMoreArguments(input)) {
      return false;
    }
    std::cout << journal[index].Swapped() << '\n';
    return true;
  }

  return false;
}

bool FindRoom(std::istream& input,
              const std::vector<Pair<std::string, int>>& rooms) {
  std::string name;
  if (!(input >> name) || !NoMoreArguments(input)) {
    return false;
  }
  for (const auto& entry : rooms) {
    if (entry.first == name) {
      std::cout << entry << '\n';
      return true;
    }
  }
  return false;
}

int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;

  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    std::string journal;
    input >> command;
    if (command == "quit" && NoMoreArguments(input)) {
      break;
    }
    input >> journal;

    bool handled = false;
    if (journal == "room") {
      if (command == "put") {
        std::string name;
        int room = 0;
        if (input >> name && ReadNumber(input, room) &&
            NoMoreArguments(input)) {
          rooms.emplace_back(std::move(name), room);
          handled = true;
        }
      } else if (command == "find") {
        handled = FindRoom(input, rooms);
      } else {
        handled = HandleJournalCommand(command, input, rooms);
      }
    } else if (journal == "course") {
      if (command == "put") {
        int slot = 0;
        std::string title;
        if (ReadNumber(input, slot) && std::getline(input >> std::ws, title)) {
          title.erase(title.find_last_not_of(" \t\r\n\f\v") + 1);
          courses.emplace_back(slot, std::move(title));
          handled = true;
        }
      } else {
        handled = HandleJournalCommand(command, input, courses);
      }
    }

    if (!handled) {
      std::cout << "error\n";
    }
  }
}
