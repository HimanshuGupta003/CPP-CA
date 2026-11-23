# CA 3 Test Evidence & Verification Table

**Project:** Community Newspaper Editorial Desk  
**Student:** Himanshu Gupta | Roll 52 | Registration 12602516 | Section D1P2635  
**Course:** CAP455: Object Oriented Programming using C++ (Units IV - V)  
**Phase:** CA 3 — Reuse & Delete  
**Compiler:** MinGW GCC 6.3.0 (`-std=c++11 -Wall -Wextra -pedantic`)  

---

## 1. Test Summary

All test cases were executed directly against the compiled executable `build/newspaper_ca3.exe` using `data/articles.dat`. All 15 functional, inheritance, operator overloading, polymorphism, safe update, safe delete, and edge-case verification scenarios passed with zero errors or memory leaks.

---

## 2. Test Execution Table

| Test ID | Scenario & Objective | Input Sequence | Expected Outcome | Actual Result | Status |
| :---: | :--- | :--- | :--- | :--- | :---: |
| **TC-01** | Polymorphic Startup Load | Start application with existing `data/articles.dat` | Program detects saved records, instantiates derived classes dynamically via `new` | Restored saved polymorphic articles | **PASS** |
| **TC-02** | Add Derived Class 1 (NewsArticle) | Option `1` -> ID `103`, Title `"Youth Coding Hackathon"`, Reporter `"Vikram Singhania"`, Words `350`, Location `"City Science Centre"` | Instantiates `NewsArticle`, sets location, appends 122-byte record to binary file | Appended to `articles.dat` with success message | **PASS** |
| **TC-03** | Add Derived Class 2 (FeatureArticle) | Option `2` -> ID `104`, Title `"Historic Clock Tower"`, Reporter `"Ananya Patel"`, Words `750`, Theme `"Heritage Architecture"` | Instantiates `FeatureArticle`, sets theme, appends to binary file | Appended to `articles.dat` with success message | **PASS** |
| **TC-04** | Duplicate Key Validation | Option `1` -> ID `103` again | Rejects duplicate ID, prompts user for unique ID | Displays `"Error: Article ID 103 already exists! Use a unique ID."` | **PASS** |
| **TC-05** | View All (Runtime Polymorphism) | Option `3` | Base pointer array iterates, calling derived `display()` via late binding and overloaded `<<` | Shows `Type: Local News` with Location, and `Type: Editorial Feature` with Theme | **PASS** |
| **TC-06** | Search Article by ID (`==` Operator) | Option `4` -> ID `103` | Searches array, compares using overloaded `operator==`, displays formatted card | Found record, displayed full details | **PASS** |
| **TC-07** | Search Non-Existent Record | Option `4` -> ID `999` | Scans all records, concludes not found | Displays `"Article with ID 999 was not found!"` | **PASS** |
| **TC-08** | Confirmed Safe Update (Confirm 'y') | Option `5` -> ID `103`, New values, Confirm `'y'` | Modifies fields, prompts confirmation; writes updated record to disk upon 'y' | Displays `"[CONFIRMED] Article 103 successfully updated and saved!"` | **PASS** |
| **TC-09** | Cancelled Safe Update (Confirm 'n') | Option `5` -> ID `103`, Enter values, Confirm `'n'` | Discards changes, reloads original state from file | Displays `"[CANCELLED] Update discarded. File remains unchanged."` | **PASS** |
| **TC-10** | Confirmed Safe Delete (Confirm 'y') | Option `6` -> ID `104`, Confirm `'y'` | Invokes `delete articles[i]` (virtual destructor runs), shifts array, updates binary file | Displays `"[SUCCESS] Article 104 permanently deleted from memory and disk!"` | **PASS** |
| **TC-11** | Cancelled Safe Delete (Confirm 'n') | Option `6` -> ID `101`, Confirm `'n'` | Aborts deletion; pointer and disk file preserved | Displays `"[CANCELLED] Deletion cancelled. Article preserved."` | **PASS** |
| **TC-12** | Operator Overloading (`<<`, `>>`, `==`, `<`, `+`) | Option `7` | Executes overloaded operators between two polymorphic article objects | `==` compares IDs; `<` compares word counts; `+` calculates sum of words (1070 words) | **PASS** |
| **TC-13** | Type Conversion (Class to Basic `int`) | Option `7` | Implicit conversion `int words = *poly1;` invokes `operator int()` | Extracted word count `420` directly from object | **PASS** |
| **TC-14** | Virtual Destructor Verification | Option `7` / Option `8` | `delete poly1;` via base pointer `Article*` executes `~NewsArticle()` | Zero memory leaks; clean dynamic memory reclamation | **PASS** |
| **TC-15** | Persistence Across Program Restart | Exit app (Option `8`), re-launch executable, View All (Option `3`) | Persists deleted and updated state; only remaining valid records reloaded | Database restored exactly 2 articles across restart | **PASS** |

---

## 3. Persistence & Polymorphic Evidence

```text
========================================================
 ALL EDITORIAL ARTICLES (2 SAVED)
========================================================
----------------------------------------
Type       : Local News
Article ID : 101
Title      : Sector 4 Mega Cleanliness Drive
Reporter   : Neha Sharma
Word Count : 480
Location   : Sector 4 Main Market
----------------------------------------

----------------------------------------
Type       : Local News
Article ID : 103
Title      : Youth Coding Mega Hackathon
Reporter   : Vikram Singhania
Word Count : 400
Location   : City Science Auditorium
----------------------------------------
```
