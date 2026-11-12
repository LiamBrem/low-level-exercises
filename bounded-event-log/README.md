# Bounded Event Log

Mode: Implementation  
Stage: 1  
Language: C++20  
Platform: macOS native; this round uses portable standard C++.

## Problem

A device-monitoring tool needs to retain recent diagnostic messages without keeping an unlimited history. Implement `EventLog` in `main.cpp`.

### API and behavior

- `EventLog(std::size_t capacity)`: creates an empty log. Assume capacity is at least 1; zero capacity is outside this round's requirements.
- `void append(const std::string& message)`: retains a message. If the log is full, discard the oldest message first.
- `std::size_t size() const`: returns the number of retained messages.
- `std::vector<std::string> snapshot() const`: returns messages in oldest-to-newest order. The result is independent of subsequent changes to the log.
- The log retains its own messages: changing or destroying the caller's original string must not affect stored messages.
- Empty and duplicate messages are valid.
- Capacity limits the number of retained messages, not their total byte size.

Choose your internal representation. Standard-library containers are encouraged; no manual allocation is needed. This round is single-threaded and does not require performance optimization.

Implement the class without weakening the provided checks. Add at least one meaningful test of your own. Be prepared to explain what state must always remain true and who owns the stored strings.

## Round 2 — Consume pending messages

A diagnostic uploader now needs to retrieve and remove messages one at a time.

Implement `std::optional<std::string> take_oldest()`:

- If empty, return no value and leave the log unchanged.
- Otherwise, remove the oldest message and return it as an independently owned string.
- An empty string is a valid message, distinct from no value.
- Returned messages remain valid after subsequent log operations or destruction of the log.
- A drained log remains reusable with its original capacity.
- All Round 1 behavior remains unchanged. This is still single-threaded.

A stub and Round 2 checks have been added to `main.cpp`. No optimization or move semantics are required; copying is acceptable.

## Round 3 — Runtime capacity changes

Operators need to adjust the retained history while the monitor is running.

Implement `std::size_t set_capacity(std::size_t new_capacity)`:

- Assume `new_capacity >= 1`; zero remains outside the requirements.
- The new capacity takes effect immediately and applies to future appends.
- If too many messages are retained, discard the oldest until the log fits.
- Return the number of messages discarded by this call.
- Growing or setting the same capacity preserves every message and returns zero.
- Resizing an empty log is valid.
- Existing snapshots and returned messages remain independent.
- Preserve all previous behavior. No concurrency or performance optimization is required.

Before coding, state the invariant that must hold after every public operation.

## Build and run

```sh
c++ -std=c++20 -Wall -Wextra -Wpedantic -g -O0 main.cpp -o app
./app
```

The starter compiles but deliberately fails until implemented. Success prints:

```text
All Round 1 checks passed
All Round 2 checks passed
All Round 3 checks passed
```

Say `hint` for a small nudge, ask for syntax/library help whenever needed, and say `done` when ready for review.

## Archived attempt

**Status:** Completed implementation, with language/API guidance and trainer-written tests. The learner wrote all core methods. Final invariant and unsigned-arithmetic reasoning questions were not answered before saving.

**Known issues:** No unresolved implementation defects identified under the stated requirements. Zero capacity, concurrent access, and allocation-failure guarantees are outside scope. Passing checks and clean sanitizer runs are not proof of correctness.

**C++ Concepts:** Member initialization, `explicit`, `[[nodiscard]]`, `std::size_t`, `std::deque`, iterator-range construction, `std::optional`, `auto`, copies versus references, object lifetime, `const`, and `this`.

**Systems Concepts:** Bounded retained-message count, FIFO eviction, resource ownership, dangling references, unsigned arithmetic, and sanitizer-based verification. No Linux-specific mechanisms were exercised; message count does not bound total bytes.

### Rounds reached

1. Implement bounded append, size, and independent snapshots. Passed provided and trainer-added tests.
2. Retrieve and remove the oldest message using an optional owning value. Passed checks; dangling-reference behavior required explanation.
3. Change capacity immediately, retain newest messages, and report discards. Passed checks; final reasoning questions remained unanswered.

### Original first-round prompt

A device-monitoring tool needs recent diagnostics without unlimited history.

Implement `EventLog` in `main.cpp`:

| API | Behavior |
|---|---|
| `EventLog(capacity)` | Start empty; assume capacity ≥ 1 |
| `append(message)` | Retain a message; discard the oldest if full |
| `size()` | Number of retained messages |
| `snapshot()` | Independent copy of messages, oldest first |

Requirements as presented:

- Changing or destroying the caller’s string must not change stored messages.
- Earlier snapshots must remain unchanged after appends.
- Empty and duplicate messages are valid.
- Single-threaded; no manual allocation or performance optimization needed.

Choose your internal representation, complete the class, and add one meaningful test. Be ready to explain your state invariants and who owns the strings. The learner later requested that the trainer supply additional tests instead.

### Reproduce from repository root

```sh
cd bounded-event-log
c++ -std=c++20 -Wall -Wextra -Wpedantic -g -O0 main.cpp -o app
./app
```

Separate memory-sanitizer build, verified on the native Apple Clang toolchain:

```sh
c++ -std=c++20 -Wall -Wextra -Wpedantic -g -O1 \
  -fno-omit-frame-pointer -fsanitize=address,undefined main.cpp -o app_asan
./app_asan
```

Both builds printed all three round-success messages; no sanitizer diagnostics appeared. Generated binaries and debug-symbol directories are not part of the archive. See `DEBRIEF.md` for learning notes.
