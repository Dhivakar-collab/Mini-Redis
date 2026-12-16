Mini-Redis, 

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