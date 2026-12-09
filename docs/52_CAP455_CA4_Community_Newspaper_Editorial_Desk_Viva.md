# CA 4 Viva Examination Guide & Model Answers

**Student:** Himanshu Gupta | Roll 52 | Registration 12602516 | Section D1P2635  
**Course:** CAP455: Object Oriented Programming using C++ (Unit VI — Integrate & Defend)  
**Theme:** Community Newspaper Editorial Desk  

---

## Top Viva Questions & Model Answers

### Q1: What new Unit VI features were integrated in CA 4?
**Answer:** "Sir, CA 4 integrates all 4 phases (Units I–VI) into a complete Editorial Desk application by adding:
1. **Custom Exception Handling (`try / catch / throw` & Re-throw):** `EditorialException` handles negative IDs, invalid word counts, duplicate IDs, empty database, missing records, and empty undo stacks safely without crashing.
2. **Function & Class Templates:** Function template `getLarger<T>()` compares generic types, and Class template `UndoStack<T>` manages undo history.
3. **STL Containers & Algorithms:** Replaced fixed arrays with `std::vector<Article*>`, added `std::list<string>` for activity logs, and used `std::sort`, `std::find_if`, and `std::count_if`.
4. **Advanced Features:** Undo Last Delete stack, CSV Export (`data/articles_export.csv`), and Binary Backup (`data/articles_backup.dat`)."

### Q2: How does your Custom Exception Class and Re-throwing work?
**Answer:** "`EditorialException` stores an error `string` and exposes `what()`. In `validatePositiveId(int id)`, an inner `try` block throws `EditorialException`, catches it, and uses `throw;` to re-throw the exact exception up to `main()`. Similarly, `addArticle()` catches exceptions during `cin >> *a`, deletes the temporary pointer to avoid memory leaks, and re-throws."

### Q3: Explain the difference between Function Template and Class Template in your code.
**Answer:** 
- **Function Template (`getLarger<T>`):** A generic function blueprint that works for `int`, `double`, or `string` based on arguments passed at compile time.
- **Class Template (`UndoStack<T>`):** A generic class parameterized by type `T`. We instantiated `UndoStack<Record>` so whenever an article is deleted, its `Record` is pushed onto the stack and can be popped later for instant restoration."

### Q4: Why did you use both `vector` and `list` from STL?
**Answer:** 
- **`vector<Article*>`:** Stores polymorphic article pointers dynamically without a 50-item cap and provides random-access iterators required by `std::sort`.
- **`list<string>`:** Stores chronological activity log entries (`activityLog`), demonstrating doubly-linked list usage where insertions at the back are O(1) without contiguous reallocation."

### Q5: How do `sort`, `find_if`, and `count_if` work in your project?
**Answer:** 
- **`find_if`:** Searches `articles` by matching `a->getId() == id` via a C++11 lambda and returns an iterator.
- **`count_if`:** Counts how many items are `"News"` articles and how many have `>= 500` words for editorial analytics.
- **`sort`:** Reorders `articles` in ascending order of word count using our overloaded `<` operator (`*a < *b`)."

### Q6: What happens if a user accidentally deletes an article?
**Answer:** "First, Option 6 asks for `(y/n)` confirmation. Even if confirmed, before freeing memory (`delete *it`), we call `deletedStack.push(toRecord(*it))`. Using Option 8 (`undoDelete()`), the editor can pop that `Record` from `UndoStack<Record>`, reconstruct the exact `NewsArticle` or `FeatureArticle` on the heap, and save it back to `data/articles.dat`."
