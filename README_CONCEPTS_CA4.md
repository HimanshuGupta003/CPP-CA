# CA 4 OOP Concepts Guide (Unit VI: Exceptions, Templates & STL)

**Project:** Community Newspaper Editorial Desk — CA 4 (Final Integrated Version)  
**Student:** Himanshu Gupta | Roll 52 | Registration 12602516 | Section D1P2635  
**Course:** CAP455: Object Oriented Programming using C++ (Unit VI)

---

## 1. Exception Handling (`try`, `catch`, `throw`)
### Definition
Exception handling is a structured mechanism to detect and handle runtime anomalies (invalid input, duplicate keys, missing files) without crashing the application.
- `try`: Block of code monitored for errors.
- `throw`: Raises an exception object when an error occurs.
- `catch`: Catches and handles the thrown exception gracefully.

### Code Example
```cpp
if (words <= 0) {
    throw EditorialException("Word count must be greater than 0!");
}
```
### Viva One-Liner
> *"try/catch/throw separates error-handling logic from normal code so invalid inputs display safe error messages instead of crashing."*

---

## 2. Custom Exception Class & Re-throwing Exception
### Definition
A user-defined class (e.g., `EditorialException`) encapsulating descriptive error messages, paired with re-throwing (`throw;`) where an inner block catches an exception and passes it upward to the main handler.

### Code Example
```cpp
class EditorialException {
    string message;
public:
    EditorialException(const string& msg) : message(msg) {}
    const char* what() const { return message.c_str(); }
};

void validatePositiveId(int id) {
    try {
        if (id <= 0) throw EditorialException("Article ID must be positive!");
    } catch (EditorialException&) {
        throw; // Re-throw to caller
    }
}
```
### Viva One-Liner
> *"A custom exception class lets us throw domain-specific error messages, and re-throwing (`throw;`) preserves the original exception for outer handlers."*

---

## 3. Function Template (`getLarger<T>`)
### Definition
A blueprint for writing a single generic function that operates on any data type (`int`, `double`, `string`) without duplicating code.

### Code Example
```cpp
template <typename T>
T getLarger(T a, T b) {
    return (a > b) ? a : b;
}
```
### Viva One-Liner
> *"Function templates achieve compile-time generic programming by letting one function work across multiple data types."*

---

## 4. Class Template (`UndoStack<T>`)
### Definition
A generic class blueprint parameterized by type `T`. In CA 4, `UndoStack<T>` manages a LIFO stack of any record type `T`.

### Code Example
```cpp
template <typename T>
class UndoStack {
    vector<T> items;
public:
    void push(const T& item) { items.push_back(item); }
    T pop() { ... }
};
```
### Viva One-Liner
> *"Our class template UndoStack<Record> provides type-safe generic undo history without tying the stack to one fixed type."*

---

## 5. STL Containers (`vector` and `list`)
### Definition
The **Standard Template Library (STL)** provides ready-made generic data structures:
- **`vector<Article*>`:** Contiguous dynamic array with fast random-access iterators (supports `sort`).
- **`list<string>`:** Doubly-linked list supporting fast insertion at both ends (used for session `activityLog`).

### Viva One-Liner
> *"We replaced the fixed 50-element array with `std::vector` for dynamic capacity and `std::sort` compatibility, and used `std::list` for our activity audit log."*

---

## 6. STL Algorithms (`sort`, `find_if`, `count_if`) & Iterators
### Definition
Generic algorithms from `<algorithm>` operating over container iterator ranges (`begin()` to `end()`):
1. **`find_if`:** Returns an iterator to the first element matching a predicate (search by ID).
2. **`count_if`:** Counts how many elements match a condition (count News articles and `>= 500`-word articles).
3. **`sort`:** Reorders `vector<Article*>` elements using a comparator predicate (`*a < *b`).

### Viva One-Liner
> *"Iterators decouple STL algorithms (`sort`, `find_if`, `count_if`) from container internals, giving clean one-line searching, counting, and sorting."*

---

## 7. Advanced Features (Undo Stack, CSV Export, Binary Backup)
1. **Undo Last Delete:** Restores deleted records from `UndoStack<Record>` back into memory and disk.
2. **CSV Export (`data/articles_export.csv`):** Exports structured comma-separated editorial reports for Excel.
3. **Binary Backup (`data/articles_backup.dat`):** Writes a redundant binary snapshot alongside the primary file.
