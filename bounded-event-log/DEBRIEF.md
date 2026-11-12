# Bounded Event Log — Debrief

## Outcome

Completed implementation across three rounds. All core implementation was learner-written, with syntax/API guidance, an off-by-one nudge, and trainer-written tests. Normal and ASan/UBSan builds passed all checks on native macOS with Apple Clang. Final invariant and unsigned-arithmetic questions were not answered before saving; conceptual mastery is not inferred from passing tests.

## C++ Fluency

Practiced member declarations and constructor initializer lists, `std::size_t`, deque operations, vector range construction, optional values, and copies. Questions about `explicit`, `[[nodiscard]]`, `auto`, `this`, and unused-parameter casts show that basic language/API fluency remains the highest-value practice area.

## OS & Systems Understanding

Practiced ownership and bounded retention, not Linux internals. Recognized that appending copies a string. Reference lifetime required explanation: a reference can dangle even when a function returns an owning value. Total memory is not bounded by message count when strings have arbitrary lengths.

## Engineering Strengths

- Selected a suitable FIFO container.
- Kept implementation small and used standard owning containers.
- Preserved existing behavior while adding removal and resizing.
- Correctly counted actual removals during capacity changes.

## Engineering Weaknesses

- Initially checked overflow too late (`size > capacity` before insertion).
- Initially assumed `pop_front()` returned the removed element.
- Did not independently author extra tests; trainer supplied them on request.
- Explicit invariant and unsigned-arithmetic reasoning remain unassessed.

## Best Decision

Using an owning local `std::string` before removing the front element: simple, safe lifetime management without manual allocation.

## Biggest Missed Insight

A function returning a value does not make an earlier dangling-reference read safe. Lifetime must be valid at the point the returned value is constructed.

## Important Bugs

- Append off-by-one: a full log accepted an extra entry because equality did not trigger eviction. Corrected before completion.
- Returning `pop_front()`: compilation error because its return type is `void`. Corrected by copying `front()` before removal.
- The dangling-reference variant was discussed hypothetically; it was not a bug in the final implementation.

## Better Reasoning Path

Write the successful-operation invariant first: `capacity >= 1` and `0 <= size <= capacity`. Trace empty, full, and capacity-one cases. Identify whether each expression owns an object or merely refers to one. For removal, preserve an owning value before destroying the stored element. For resizing, count removals or guard subtraction rather than subtracting unsigned sizes unconditionally.

## Concepts Learned / Encountered

C++20 classes, private state, initializer lists, explicit construction, const methods, deque FIFO operations, iterator ranges, optional presence versus empty strings, type deduction, value semantics, references, object destruction, unsigned sizes, and compiler/sanitizer checks. Topics were encountered with varying independence; exposure is not evidence of mastery.

## Under the Hood

`deque.front()` refers to an existing string; it does not create another one. Initializing a separate `std::string` from it copies the value. `pop_front()` destroys the stored string, invalidating references to that element. The separate copy survives. Container and string destructors manage their owned resources automatically; no manual delete is needed.

## Production Considerations

Deliberately excluded: thread safety, zero-capacity validation, byte-based limits, persistence, upload acknowledgment/retry behavior, and allocation-failure guarantees. For example, append evicts before a potentially failing string insertion, so it does not promise unchanged state on allocation failure.

## Next Training Target

Remain at Stage 1. Use another small owning C++ component to practice value versus reference semantics and independently state invariants and select boundary tests. Revisit unsigned arithmetic: with two messages and new capacity five, `size_t(2) - size_t(5)` wraps rather than yielding -3.
