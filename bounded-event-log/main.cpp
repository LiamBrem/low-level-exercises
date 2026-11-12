#include <cstddef>
#include <deque>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

class EventLog {
public:
  explicit EventLog(std::size_t capacity) : capacity_(capacity) {}

  void append(const std::string &message) {
    if (this->queue.size() >= this->capacity_) {
      this->queue.pop_front();
    }

    this->queue.push_back(message);
  }

  [[nodiscard]] std::size_t size() const { return this->queue.size(); }

  [[nodiscard]] std::vector<std::string> snapshot() const {
    return std::vector<std::string>(queue.begin(), queue.end());

  }

  std::optional<std::string> take_oldest() {
    if (this->size() == 0) {
      return std::nullopt;
    }

    std::string result = this->queue.front();
    this->queue.pop_front();
    return result;
  }

  std::size_t set_capacity(std::size_t new_capacity) {
    this->capacity_ = new_capacity;

    std::size_t discards{0};

    while (this->size() > this->capacity_) {
      this->queue.pop_front();
      discards++;
    }

    return discards;
  }

private:
  std::size_t capacity_;
  std::deque<std::string> queue;
};

void check(bool condition, const char *description) {
  if (!condition) {
    throw std::runtime_error(description);
  }
}

int main() {
  try {
    EventLog log(3);
    check(log.size() == 0, "new log must be empty");
    check(log.snapshot().empty(), "new snapshot must be empty");

    log.append("connected");
    log.append("ready");
    log.append("sample received");
    check(log.size() == 3, "log must hold three messages");
    check(log.snapshot() ==
              std::vector<std::string>{"connected", "ready", "sample received"},
          "snapshot must be oldest first");

    const auto earlier = log.snapshot();
    log.append("disconnected");
    check(log.size() == 3, "log must stay within capacity");
    check(log.snapshot() == std::vector<std::string>{"ready", "sample received",
                                                     "disconnected"},
          "overflow must discard the oldest message");
    check(earlier.front() == "connected", "earlier snapshots must not change");

    EventLog single(1);
    std::string source = "original";
    single.append(source);
    source = "changed";
    check(single.snapshot() == std::vector<std::string>{"original"},
          "log must retain its own message");
    single.append("");
    check(single.snapshot() == std::vector<std::string>{""},
          "empty messages must be retained");
    single.append("last");
    check(single.snapshot() == std::vector<std::string>{"last"},
          "capacity one must support repeated replacement");

    EventLog duplicates(2);
    duplicates.append("repeated");
    duplicates.append("repeated");
    check(duplicates.size() == 2,
          "duplicate messages must count as separate entries");
    check(duplicates.snapshot() ==
              std::vector<std::string>{"repeated", "repeated"},
          "duplicate messages must be retained");
    duplicates.append("new");
    check(duplicates.snapshot() == std::vector<std::string>{"repeated", "new"},
          "overflow must discard only the oldest duplicate");

    auto editable_snapshot = duplicates.snapshot();
    editable_snapshot.front() = "edited";
    editable_snapshot.clear();
    check(duplicates.snapshot() == std::vector<std::string>{"repeated", "new"},
          "editing a snapshot must not affect the log");

    std::cout << "All Round 1 checks passed\n";

    EventLog outgoing(2);
    check(!outgoing.take_oldest().has_value(),
          "taking from an empty log must return no value");
    check(outgoing.size() == 0, "empty take must leave the log empty");
    outgoing.append("");
    outgoing.append("second");
    auto first = outgoing.take_oldest();
    check(first.has_value() && first->empty(),
          "an empty message must be distinct from no message");
    check(outgoing.snapshot() == std::vector<std::string>{"second"},
          "taking must remove exactly the oldest message");
    outgoing.append("third");
    outgoing.append("fourth");
    auto retained = outgoing.take_oldest();
    check(retained.has_value() && *retained == "third",
          "taking must respect previous overflow");
    check(outgoing.take_oldest() == std::optional<std::string>{"fourth"},
          "taking must preserve FIFO order");
    check(!outgoing.take_oldest().has_value(),
          "drained log must return no value");
    outgoing.append("reused");
    check(*retained == "third", "returned message must remain independent");
    check(outgoing.size() == 1, "a drained log must remain reusable");

    std::cout << "All Round 2 checks passed\n";

    EventLog adjustable(4);
    adjustable.append("a");
    adjustable.append("b");
    adjustable.append("c");
    adjustable.append("d");
    const auto before_resize = adjustable.snapshot();
    check(adjustable.set_capacity(2) == 2,
          "shrinking must report the number of discarded messages");
    check(adjustable.snapshot() == std::vector<std::string>{"c", "d"},
          "shrinking must retain the newest messages");
    check(before_resize == std::vector<std::string>{"a", "b", "c", "d"},
          "resizing must not change earlier snapshots");
    check(adjustable.set_capacity(2) == 0,
          "setting the same capacity must discard nothing");
    adjustable.append("e");
    check(adjustable.snapshot() == std::vector<std::string>{"d", "e"},
          "append must use the reduced capacity");
    check(adjustable.set_capacity(5) == 0,
          "growing capacity must discard nothing");
    adjustable.append("f");
    adjustable.append("g");
    adjustable.append("h");
    check(adjustable.snapshot() ==
              std::vector<std::string>{"d", "e", "f", "g", "h"},
          "growing must allow additional messages");
    check(adjustable.set_capacity(1) == 4,
          "shrinking to one must report all discarded messages");
    check(adjustable.take_oldest() == std::optional<std::string>{"h"},
          "taking after resizing must return the newest retained message");
    check(adjustable.set_capacity(3) == 0,
          "resizing an empty log must discard nothing");
    adjustable.append("reused");
    check(adjustable.snapshot() == std::vector<std::string>{"reused"},
          "empty resized log must remain reusable");

    std::cout << "All Round 3 checks passed\n";
    return 0;
  } catch (const std::exception &error) {
    std::cerr << "Check failed: " << error.what() << '\n';
    return 1;
  }
}
