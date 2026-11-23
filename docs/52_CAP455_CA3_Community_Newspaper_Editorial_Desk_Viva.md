# CA 3 Viva Examination Guide & Model Answers

**Student:** Himanshu Gupta | Roll 52 | Registration 12602516 | Section D1P2635  
**Course:** CAP455: Object Oriented Programming using C++ (Units IV - V)  
**Theme:** Community Newspaper Editorial Desk  
**Phase:** CA 3 — Reuse & Delete  

---

## Top Viva Questions & Model Answers

### Q1: What is the main objective of CA 3 (Reuse & Delete)?
**Answer:** "Sir, while CA 1 built an in-memory class and CA 2 introduced binary persistence, CA 3 elevates the project to **Unit IV & V concepts**:
1. **Inheritance (Code Reusability):** Base class `Article` with two derived classes: `NewsArticle` (with `location`) and `FeatureArticle` (with `theme`).
2. **Operator Overloading:** Overloaded 5 operators: `<<`, `>>`, `==`, `<`, and `+`.
3. **Type Conversion:** Class type to basic type (`operator int()`) converting an article object to its word count.
4. **Dynamic Memory & Polymorphism:** Using `new` and `delete`, virtual functions, and a **virtual destructor** to achieve runtime polymorphism (late binding) through base class pointers.
5. **Confirmed Safe Operations:** Safe Update and Safe Delete with explicit user confirmation (`y/n`) and memory deallocation."

### Q2: Explain your inheritance hierarchy. Which classes are base and derived?
**Answer:** "Sir, the base class is `Article`, containing common editorial fields: `id`, `title`, `reporter`, and `words`.  
We created two specialized derived classes using public inheritance:
1. `NewsArticle` (Derived 1): Represents daily community news and adds the specialized field `char location[30]`.
2. `FeatureArticle` (Derived 2): Represents in-depth editorial stories and adds the specialized field `char theme[30]` (e.g., Arts, Youth, Heritage)."

### Q3: Which operators did you overload and why?
**Answer:** "I overloaded 5 operators:
1. `operator<<` (Stream Insertion, friend): Formats and outputs the polymorphic article details to `cout`.
2. `operator>>` (Stream Extraction, friend): Inputs article details directly via `cin >> *ptr`.
3. `operator==` (Equality): Compares two article objects by their unique ID (`id == other.id`).
4. `operator<` (Relational): Compares two articles by word count (`words < other.words`) for article length comparison.
5. `operator+` (Binary Addition): Combines the word counts of two articles (`words + other.words`) to budget page space in newspaper layout."

### Q4: How did you implement type conversion in CA 3?
**Answer:** "I implemented a **Class Type to Basic Type** conversion using the casting operator function:
```cpp
operator int() const {
    return words;
}
```
This allows an `Article` object to be automatically converted to an `int` representing its word count:
```cpp
int totalWords = *poly1; // Implicit conversion!
```
It is useful for newspaper editors to check editorial word count without calling getter functions."

### Q5: Why is a Virtual Destructor essential in your project?
**Answer:** "Sir, in our project, we store derived objects (`NewsArticle` and `FeatureArticle`) inside an array of base class pointers (`Article* articles[50]`).  
When we delete an object using `delete articles[i]`:
* If the base class destructor is NOT virtual, C++ performs early binding and calls only the base class destructor `~Article()`, skipping the derived class destructor. This causes **memory leaks** and undefined behavior.
* By declaring `virtual ~Article()`, C++ performs **late binding / runtime lookup via vtable**, ensuring the derived class destructor runs first, followed by the base class destructor, guaranteeing clean dynamic memory cleanup."

### Q6: What is the difference between Early Binding and Late Binding?
**Answer:** 
* **Early Binding (Compile-Time):** The compiler matches the function call at compile time. Used for normal functions and overloaded operators.
* **Late Binding (Run-Time):** The function call is resolved at runtime using the **vptr (virtual pointer)** and **vtable (virtual method table)**. In our project, when `articles[i]->display(cout)` is called, C++ checks at runtime whether the object is a `NewsArticle` or a `FeatureArticle` and invokes the correct derived display function."

### Q7: How does Safe Delete work with confirmation?
**Answer:** "When the editor chooses Delete (Option 6), the system prompts for the ID, locates the article, and displays it. It then asks:
`[WARNING] Are you sure you want to PERMANENTLY delete Article X? (y/n): `
* If the editor types `'y'`, the program calls `delete articles[targetIndex]`, shifting the pointer array and updating the binary disk file `data/articles.dat`.
* If the editor types `'n'`, the deletion is cancelled, protecting against accidental data loss."

### Q8: How does binary persistence work with multiple derived classes?
**Answer:** "We use a fixed-size `struct FileRecord` (122 bytes) that contains a `type` flag (1 for News, 2 for Feature), common fields (`id`, `title`, `reporter`, `words`), and an `extra[30]` field. When loading at startup:
* If `type == 1`, it dynamically executes `new NewsArticle(...)`.
* If `type == 2`, it dynamically executes `new FeatureArticle(...)`.
This recreates the exact polymorphic class instances in RAM upon every restart."
