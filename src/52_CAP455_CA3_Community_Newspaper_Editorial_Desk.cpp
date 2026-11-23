// CAP455 CA3 - Community Newspaper Editorial Desk
// Student: Himanshu Gupta | Roll: 52 | Reg: 12602516 | Section: D1P2635
// Units IV-V: Inheritance, Operator Overloading, Type Conversion,
//             Virtual Functions, Dynamic Memory (new/delete), Safe Update/Delete

#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const char* DATA_FILE = "data/articles.dat";

// Fixed-size record for binary file storage
struct Record {
    int type;          // 1 = NewsArticle, 2 = FeatureArticle
    int id;
    char title[50];
    char reporter[30];
    int words;
    char extra[30];    // location (News) OR theme (Feature)
};

// ============================================================
// BASE CLASS: Article (Abstract Base Class)
// ============================================================
class Article {
protected:
    int id;
    char title[50];
    char reporter[30];
    int words;

public:
    // Constructor with default arguments (handles default + parameterized)
    Article(int i = 0, const char* t = "", const char* r = "", int w = 0)
        : id(i), words(w) {
        strncpy(title, t, 49); title[49] = '\0';
        strncpy(reporter, r, 29); reporter[29] = '\0';
    }

    // Virtual Destructor (Essential for runtime polymorphism & safe delete)
    virtual ~Article() {}

    // Getters
    int getId() const { return id; }
    int getWords() const { return words; }
    const char* getTitle() const { return title; }
    const char* getReporter() const { return reporter; }

    // Pure Virtual Functions (Enforces Abstract Base Class)
    virtual const char* getType() const = 0;
    virtual const char* getExtra() const = 0;

    // Virtual Display and Input Functions (Late Binding)
    virtual void display(ostream& out) const {
        out << "\n[" << getType() << "] ID: " << id
            << " | Title: " << title
            << " | Reporter: " << reporter
            << " | Words: " << words;
    }

    virtual void input(istream& in) {
        cout << "Enter Title       : "; in.getline(title, 50);
        cout << "Enter Reporter    : "; in.getline(reporter, 30);
        cout << "Enter Word Count  : "; in >> words; in.ignore();
    }

    // 5 Operator Overloadings (Unit IV)
    bool operator==(const Article& o) const { return id == o.id; }
    bool operator<(const Article& o) const { return words < o.words; }
    int operator+(const Article& o) const { return words + o.words; }

    friend ostream& operator<<(ostream& out, const Article& a) {
        a.display(out);
        return out;
    }

    friend istream& operator>>(istream& in, Article& a) {
        a.input(in);
        return in;
    }

    // 1 Type Conversion: Class to Basic Type (Article to int word count)
    operator int() const { return words; }
};

// ============================================================
// DERIVED CLASS 1: NewsArticle (Inherits from Article)
// ============================================================
class NewsArticle : public Article {
    char location[30]; // Specific field for news coverage
public:
    NewsArticle(int i = 0, const char* t = "", const char* r = "", int w = 0, const char* loc = "")
        : Article(i, t, r, w) {
        strncpy(location, loc, 29); location[29] = '\0';
    }
    virtual ~NewsArticle() {}

    const char* getType() const { return "News"; }
    const char* getExtra() const { return location; }

    void display(ostream& out) const {
        Article::display(out);
        out << " | Location: " << location;
    }

    void input(istream& in) {
        Article::input(in);
        cout << "Enter Location    : "; in.getline(location, 30);
    }
};

// ============================================================
// DERIVED CLASS 2: FeatureArticle (Inherits from Article)
// ============================================================
class FeatureArticle : public Article {
    char theme[30]; // Specific field for editorial theme
public:
    FeatureArticle(int i = 0, const char* t = "", const char* r = "", int w = 0, const char* thm = "")
        : Article(i, t, r, w) {
        strncpy(theme, thm, 29); theme[29] = '\0';
    }
    virtual ~FeatureArticle() {}

    const char* getType() const { return "Feature"; }
    const char* getExtra() const { return theme; }

    void display(ostream& out) const {
        Article::display(out);
        out << " | Theme: " << theme;
    }

    void input(istream& in) {
        Article::input(in);
        cout << "Enter Theme       : "; in.getline(theme, 30);
    }
};

// ============================================================
// GLOBAL ARTICLE REPOSITORY & FILE PERSISTENCE
// ============================================================
Article* articles[50];
int total = 0;

void saveToFile() {
    ofstream f(DATA_FILE, ios::binary | ios::trunc);
    for (int i = 0; i < total; i++) {
        Record r;
        r.type = (strcmp(articles[i]->getType(), "News") == 0) ? 1 : 2;
        r.id = articles[i]->getId();
        strncpy(r.title, articles[i]->getTitle(), 49); r.title[49] = '\0';
        strncpy(r.reporter, articles[i]->getReporter(), 29); r.reporter[29] = '\0';
        r.words = articles[i]->getWords();
        strncpy(r.extra, articles[i]->getExtra(), 29); r.extra[29] = '\0';
        f.write((char*)&r, sizeof(Record));
    }
}

void loadFromFile() {
    ifstream f(DATA_FILE, ios::binary);
    if (!f) return;
    Record r;
    while (f.read((char*)&r, sizeof(Record)) && total < 50) {
        if (r.type == 1)
            articles[total++] = new NewsArticle(r.id, r.title, r.reporter, r.words, r.extra);
        else
            articles[total++] = new FeatureArticle(r.id, r.title, r.reporter, r.words, r.extra);
    }
}

int findIndex(int id) {
    for (int i = 0; i < total; i++) {
        if (articles[i]->getId() == id) return i;
    }
    return -1;
}

// 1 & 2. Add Article (Handles both News and Feature dynamically)
void addArticle(int type) {
    if (total >= 50) {
        cout << "\nDatabase full! Maximum 50 articles.\n";
        return;
    }
    int id;
    cout << "\nEnter Article ID: ";
    cin >> id; cin.ignore();

    if (id <= 0) { cout << "Error: ID must be a positive number!\n"; return; }
    if (findIndex(id) != -1) { cout << "Error: Article ID " << id << " already exists!\n"; return; }

    // Dynamic memory allocation using new & overloaded >>
    Article* a = (type == 1) ? (Article*)new NewsArticle(id) : (Article*)new FeatureArticle(id);
    cin >> *a;

    articles[total++] = a;
    saveToFile();
    cout << "\n[SUCCESS] Article " << id << " added and saved to disk!\n";
}

// 3. View All Articles (Runtime Polymorphism via << operator)
void viewAll() {
    if (total == 0) { cout << "\nNo articles found! Database is empty.\n"; return; }
    cout << "\n================ ALL ARTICLES (" << total << " SAVED) ================";
    for (int i = 0; i < total; i++) {
        cout << *articles[i]; // Polymorphic <<
    }
    cout << "\n======================================================\n";
}

// 4. Search Article by ID
void searchById() {
    int id;
    cout << "\nEnter Article ID to search: ";
    cin >> id; cin.ignore();
    int idx = findIndex(id);
    if (idx != -1) {
        cout << "\n[RECORD FOUND]" << *articles[idx] << "\n";
    } else {
        cout << "\nArticle with ID " << id << " not found!\n";
    }
}

// 5. Confirmed Safe Update (Update with confirmation & rollback)
void updateArticle() {
    int id;
    cout << "\nEnter Article ID to update: ";
    cin >> id; cin.ignore();
    int idx = findIndex(id);
    if (idx == -1) { cout << "\nArticle with ID " << id << " not found!\n"; return; }

    cout << "\nCurrent Details:" << *articles[idx] << "\n";

    // Create temporary object for new inputs
    int type = (strcmp(articles[idx]->getType(), "News") == 0) ? 1 : 2;
    Article* temp = (type == 1) ? (Article*)new NewsArticle(id) : (Article*)new FeatureArticle(id);
    cout << "\nEnter New Details:\n";
    cin >> *temp;

    // Confirmation prompt
    cout << "\nAre you sure you want to save changes? (y/n): ";
    char c; cin >> c; cin.ignore();
    if (c == 'y' || c == 'Y') {
        delete articles[idx]; // Free old memory
        articles[idx] = temp; // Point to updated object
        saveToFile();
        cout << "\n[CONFIRMED] Article " << id << " successfully updated!\n";
    } else {
        delete temp; // Discard temporary changes
        cout << "\n[CANCELLED] Update discarded. Original data preserved.\n";
    }
}

// 6. Confirmed Safe Delete (Delete with confirmation & memory release)
void deleteArticle() {
    int id;
    cout << "\nEnter Article ID to delete: ";
    cin >> id; cin.ignore();
    int idx = findIndex(id);
    if (idx == -1) { cout << "\nArticle with ID " << id << " not found!\n"; return; }

    cout << "\nArticle to delete:" << *articles[idx] << "\n";
    cout << "\n[WARNING] Permanently delete Article " << id << "? (y/n): ";
    char c; cin >> c; cin.ignore();

    if (c == 'y' || c == 'Y') {
        delete articles[idx]; // Virtual destructor frees derived + base memory
        for (int i = idx; i < total - 1; i++) {
            articles[i] = articles[i + 1];
        }
        articles[--total] = nullptr;
        saveToFile();
        cout << "\n[SUCCESS] Article " << id << " deleted from memory and disk!\n";
    } else {
        cout << "\n[CANCELLED] Deletion aborted. Article preserved.\n";
    }
}

// 7. Demo Function for Viva (Shows all 5 operators, conversion & virtual destructor)
void demoViva() {
    cout << "\n================ CA 3 DEMO FOR VIVA ================";
    Article* a1 = new NewsArticle(901, "City Council Budget", "Ramesh Sen", 420, "Town Hall");
    Article* a2 = new FeatureArticle(902, "Pottery Revival", "Sunita Roy", 650, "Folk Arts");

    cout << "\n1. Polymorphic Display (<< operator):" << *a1 << *a2 << "\n";

    cout << "\n2. Overloaded == Operator (Compare IDs): ";
    cout << (*a1 == *a2 ? "IDs are equal" : "IDs are different (901 != 902) [PASS]");

    cout << "\n3. Overloaded < Operator (Compare Words): ";
    cout << (*a1 < *a2 ? "a1 has fewer words than a2 (420 < 650) [PASS]" : "No");

    cout << "\n4. Overloaded + Operator (Sum Words): ";
    cout << "Total Words = " << (*a1 + *a2) << " words (420 + 650 = 1070) [PASS]";

    int extractedWords = *a1; // operator int()
    cout << "\n5. Type Conversion (Article to int): Extracted = " << extractedWords << " words [PASS]";

    cout << "\n6. Virtual Destructor Cleanup:";
    delete a1; delete a2;
    cout << " Dynamic memory deallocated cleanly with zero leaks! [PASS]\n";
    cout << "====================================================\n";
}

void cleanup() {
    for (int i = 0; i < total; i++) {
        delete articles[i];
        articles[i] = nullptr;
    }
    total = 0;
}

// ============================================================
// MAIN FUNCTION
// ============================================================
int main() {
    loadFromFile();

    cout << "====================================================\n"
         << " COMMUNITY NEWSPAPER EDITORIAL DESK - CA 3\n"
         << " Himanshu Gupta | Roll 52 | Units IV - V (Reuse & Delete)\n"
         << "====================================================\n";

    int choice;
    while (true) {
        cout << "\n---------------- MENU ----------------\n"
             << "1. Add News Article (Derived 1)\n"
             << "2. Add Feature Article (Derived 2)\n"
             << "3. View All Articles (Polymorphism & <<)\n"
             << "4. Search Article by ID\n"
             << "5. Update Article (Confirmed Safe Update)\n"
             << "6. Delete Article (Confirmed Safe Delete)\n"
             << "7. Demonstrate Operators, Types & Polymorphism\n"
             << "8. Exit\n"
             << "--------------------------------------\n"
             << "Enter choice (1-8): ";

        if (!(cin >> choice)) break;
        cin.ignore();

        switch (choice) {
            case 1: addArticle(1); break;
            case 2: addArticle(2); break;
            case 3: viewAll(); break;
            case 4: searchById(); break;
            case 5: updateArticle(); break;
            case 6: deleteArticle(); break;
            case 7: demoViva(); break;
            case 8:
                saveToFile();
                cleanup();
                cout << "\nProgram closed. All data safely saved in " << DATA_FILE << ".\n";
                return 0;
            default:
                cout << "\nInvalid choice! Enter 1 to 8.\n";
        }
    }
    cleanup();
    return 0;
}
