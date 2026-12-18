# Mini-Redis

A small Redis-inspired in-memory key-value store written in **C++17**, built stage by stage to learn object-oriented design, data structures, systems programming and networking.

> **Status: in progress.** Stage 1 (core store + command loop) is nearly complete. See the [roadmap](#roadmap).

## Features (so far)

- In-memory key-value store with a clean data layer (`Store`)
- Commands: `SET`, `GET`, `DEL`, `EXISTS`
- Polymorphic `Command` hierarchy: one class per command behind an abstract base
- Text-line parser plus factory that turns input into a `std::unique_ptr<Command>`
- Interactive REPL loop, with an end-to-end test

## Quick start

<!-- Replace with the real build command -->

## Example session

<!-- Write the program's actual output -->

## Design

| Component | Responsibility |
|---|---|
| `Store` | Owns the data; the only place keys and values live |
| `Command` (abstract) | Interface: `execute(Store&)` returns a result |
| `SetCommand`, `GetCommand`, `DelCommand`, `ExistsCommand` | One concrete command each |
| Parser / factory | Splits a text line into tokens and builds the matching `unique_ptr<Command>` |
| REPL | Reads a line, parses it, executes the command, prints the result |

**Why this shape?**
- A command hierarchy means a new command is one new class plus one factory entry, so the core loop never changes.
- `unique_ptr` makes ownership explicit, with no raw `new`/`delete` and no leaks.
- Keeping the data layer separate from parsing and I/O lets the store be tested without the REPL, and reused later by the network server.

## Project structure

```
mini-redis/
├── src/        # Store, commands, parser/factory, main (REPL)
├── include/    # headers
├── tests/      # end-to-end and unit tests
├── README.md

```

## Testing

```bash
# example, adjust to your setup
./tests/run_tests.sh
```

## Roadmap

| Stage | What gets built | What it teaches | Status |
|---|---|---|---|
| 1 | Key-value store + command loop | OOP design, hash maps, ownership | Almost done (final end-to-end test pending) |
| 2 | TTL expiry + LRU eviction | Hash map + linked list design, time handling | Planned |
| 3 | TCP server for many clients | Sockets, concurrency, epoll/threads | Planned |
| 4 | Append-only-file persistence + benchmarks | Durability, crash recovery, performance measurement | Planned |

## Author

Dhivakar S, B.Tech CSE, IIT Madras

A few design decisions to note:

1. Store is the only owner of data. The map is private, and it exposes no references or iterators.
2. std::unordered_map, because lookup is O(1) on average and key order doesn't matter.
3. get returns optional<string>, so "missing" is distinct from "empty value" and no sentinel is needed.
4. get returns a copy, not a reference, so a later del or overwrite can't leave the caller with a dangling reference.
5. set(const string&, string) with std::move: the key is read-only (and copied only if a new node is created), and the value is a sink parameter.
6. const on methods that don't modify the object, and const T& for expensive read-only parameters.
7. Command is an abstract base with virtual execute(Store&) = 0, so one pointer type can hold any command and the loop needs no if/else ladder.
8. Virtual destructor, so deleting through a base pointer destroys the derived members.
9. unique_ptr<Command>: one owner, no refcount overhead.
10. execute returns a string and doesn't print, so the same command works for the terminal, tests, and later sockets.
11. execute is non-const and doesn't move the command's data out, so commands can be executed repeatedly (for log replay in Stage 4).
12. Commands own their data by value (members are std::string), so nothing dangles.
13. Constructors are explicit, take sink parameters, and use initializer lists.
14. Copy deleted on Command, to prevent slicing.
15. The parser is the only code that sees raw text, and errors are represented as a command rather than nullptr or an exception.