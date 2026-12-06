// Copy-and-swap: копирующее присваивание создаёт копию и обменивает с ней
// буфер. Move-and-swap: перемещающее присваивание создаёт временный объект
// через move и обменивает с ним буфер. При move a a первый обмен забирает буфер
// у a, а второй возвращает его обратно, поэтому содержимое сохраняется.

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

class Draft {
 public:
  Draft() = default;

  ~Draft() { delete[] data_; }

  Draft(const Draft& other) {
    if (other.size_ != 0) {
      data_ = new char[other.size_];
      std::memcpy(data_, other.data_, other.size_);
      size_ = other.size_;
      capacity_ = other.size_;
    }
  }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    swap(copy);
    return *this;
  }

  Draft(Draft&& other) noexcept { swap(other); }

  Draft& operator=(Draft&& other) noexcept {
    Draft moved(std::move(other));
    swap(moved);
    return *this;
  }

  void append(const std::string& text) {
    if (text.empty()) {
      return;
    }

    const auto max_size = std::numeric_limits<std::size_t>::max();
    if (text.size() > max_size - size_) {
      throw std::length_error("draft is too large");
    }

    const std::size_t new_size = size_ + text.size();
    if (new_size > capacity_) {
      reserve(new_size);
    }
    std::memcpy(data_ + size_, text.data(), text.size());
    size_ = new_size;
  }

  void clear() noexcept { size_ = 0; }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size_ == 0) {
      return out << "(empty)";
    }
    return out << std::string_view(draft.data_, draft.size_);
  }

 private:
  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void reserve(std::size_t required) {
    const auto max_size = std::numeric_limits<std::size_t>::max();
    const std::size_t new_capacity = capacity_ <= max_size / 2
                                         ? std::max(required, 2 * capacity_)
                                         : required;
    char* new_data = new char[new_capacity];
    if (size_ != 0) {
      std::memcpy(new_data, data_, size_);
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

  // Буфер хранит ровно size_ байтов текста без завершающего нуля.
  char* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t capacity_ = 0;
};

int main() {
  std::unordered_map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    if (!(input >> command)) {
      continue;
    }
    if (command == "quit" && (input >> std::ws).eof()) {
      break;
    }

    std::string name;
    if (!(input >> name)) {
      std::cout << "error\n";
      continue;
    }

    if (command == "new" && (input >> std::ws).eof()) {
      drafts.insert_or_assign(name, Draft{});
      continue;
    }

    auto destination = drafts.find(name);
    if (destination == drafts.end()) {
      std::cout << "error\n";
      continue;
    }

    if (command == "show" && (input >> std::ws).eof()) {
      std::cout << destination->second << '\n';
      continue;
    }

    std::string argument;
    if (!(input >> argument) || !(input >> std::ws).eof()) {
      std::cout << "error\n";
      continue;
    }

    if (command == "append") {
      destination->second.append(argument);
    } else if (command == "copy" || command == "move") {
      auto source = drafts.find(argument);
      if (source == drafts.end()) {
        std::cout << "error\n";
      } else if (command == "copy") {
        destination->second = source->second;
      } else {
        destination->second = std::move(source->second);
      }
    } else {
      std::cout << "error\n";
    }
  }
}
