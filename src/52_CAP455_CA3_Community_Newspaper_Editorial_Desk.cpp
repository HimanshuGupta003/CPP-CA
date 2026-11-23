// CAP455 CA3 - Community Newspaper Editorial Desk
// Student: Himanshu Gupta | Roll 52 | Registration 12602516 | Section D1P2635
// Units IV-V: Inheritance (Base + 2 Derived), Operator Overloading (<<, >>, ==, <, +),
//             Type Conversion, Virtual Functions & Virtual Destructor (Polymorphism),
//             Dynamic Memory (new/delete), Confirmed Safe Update & Delete

#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const char* DATA_FILE = "data/articles.dat";
const int MAX_ARTICLES = 50;

// Fixed-size record structure for binary disk persistence
struct FileRecord {
    int type;          // 1 = NewsArticle, 2 = FeatureArticle
    int id;            // Unique primary key
    char title[50];    // Headline
    char reporter[30]; // Journalist name
    int words;         // Word count
    char extra[30];    // location (for News) OR theme (for Feature)
};

// ============================================================
// BASE CLASS: Article (Abstract / Polymorphic Base)
// ============================================================
class Article {
protected:
    int id;
    char title[50];
    char reporter[30];
    int words;

public:
    static int totalArticles;

    // 1. Default Constructor
    Article() : id(0), words(0) {
        strcpy(title, "");
        strcpy(reporter, "");
    }

    // 2. Parameterized Constructor
    Article(int i, const char* t, const char* r, int w) : id(i), words(w) {
        strcpy(title, t);
        strcpy(reporter, r);
        totalArticles++;
    }

    // 3. Copy Constructor
    Article(const Article& other) : id(other.id), words(other.words) {
        strcpy(title, other.title);
        strcpy(reporter, other.reporter);
    }

    // 4. Virtual Destructor (Crucial for runtime polymorphism)
    virtual ~Article() {
        totalArticles--;
    }

    // Getters and Setters
    inline int getId() const { return id; }
    inline int getWords() const { return words; }
    inline const char* getTitle() const { return title; }
    inline const char* getReporter() const { return reporter; }

    // Pure Virtual / Virtual Functions for Polymorphism (Late Binding)
    virtual const char* getType() const = 0;
    virtual const char* getExtra() const = 0;
    virtual void display(ostream& out) const;
    virtual void input(istream& in);
    virtual void updateDetails();

    // 5. Operator Overloading (Unit IV)
    // A. Equality Operator (==): Compares two articles by ID
    bool operator==(const Article& other) const {
        return id == other.id;
    }

    // B. Relational Operator (<): Compares articles by word count
    bool operator<(const Article& other) const {
        return words < other.words;
    }

    // C. Binary Addition Operator (+): Combines word count of two articles
    int operator+(const Article& other) const {
        return words + other.words;
    }

    // D. Stream Insertion Operator (<<) as friend function
    friend ostream& operator<<(ostream& out, const Article& a) {
        a.display(out);
        return out;
    }

    // E. Stream Extraction Operator (>>) as friend function
    friend istream& operator>>(istream& in, Article& a) {
        a.input(in);
        return in;
    }

    // 6. Type Conversion: Class Type to Basic Type (Article to int word count)
    operator int() const {
        return words;
    }
};

int Article::totalArticles = 0;

void Article::display(ostream& out) const {
    out << "\n----------------------------------------"
        << "\nType       : " << getType()
        << "\nArticle ID : " << id
        << "\nTitle      : " << title
        << "\nReporter   : " << reporter
        << "\nWord Count : " << words;
}

void Article::input(istream& in) {
    cout << "Enter Article Title        : ";
    in.getline(title, 50);
    cout << "Enter Reporter Name        : ";
    in.getline(reporter, 30);
    cout << "Enter Word Count           : ";
    in >> words;
    in.ignore();
}

void Article::updateDetails() {
    cout << "Enter New Title            : ";
    cin.getline(title, 50);
    cout << "Enter New Reporter Name    : ";
    cin.getline(reporter, 30);
    cout << "Enter New Word Count       : ";
    cin >> words;
    cin.ignore();
}

// ============================================================
// DERIVED CLASS 1: NewsArticle (Inherits from Article)
// ============================================================
class NewsArticle : public Article {
private:
    char location[30]; // Specific to local news reports

public:
    NewsArticle() : Article() {
        strcpy(location, "");
    }

    NewsArticle(int i, const char* t, const char* r, int w, const char* loc)
        : Article(i, t, r, w) {
        strcpy(location, loc);
    }

    virtual ~NewsArticle() {}

    virtual const char* getType() const {
        return "Local News";
    }

    virtual const char* getExtra() const {
        return location;
    }

    virtual void display(ostream& out) const {
        Article::display(out);
        out << "\nLocation   : " << location
            << "\n----------------------------------------\n";
    }

    virtual void input(istream& in) {
        Article::input(in);
        cout << "Enter News Location/Sector : ";
        in.getline(location, 30);
    }

    virtual void updateDetails() {
        Article::updateDetails();
        cout << "Enter New News Location    : ";
        cin.getline(location, 30);
    }
};

// ============================================================
// DERIVED CLASS 2: FeatureArticle (Inherits from Article)
// ============================================================
class FeatureArticle : public Article {
private:
    char theme[30]; // e.g. Arts & Culture, Youth, Heritage

public:
    FeatureArticle() : Article() {
        strcpy(theme, "");
    }

    FeatureArticle(int i, const char* t, const char* r, int w, const char* thm)
        : Article(i, t, r, w) {
        strcpy(theme, thm);
    }

    virtual ~FeatureArticle() {}

    virtual const char* getType() const {
        return "Editorial Feature";
    }

    virtual const char* getExtra() const {
        return theme;
    }

    virtual void display(ostream& out) const {
        Article::display(out);
        out << "\nTheme      : " << theme
            << "\n----------------------------------------\n";
    }

    virtual void input(istream& in) {
        Article::input(in);
        cout << "Enter Feature Theme        : ";
        in.getline(theme, 30);
    }

    virtual void updateDetails() {
        Article::updateDetails();
        cout << "Enter New Feature Theme    : ";
        cin.getline(theme, 30);
    }
};

// ============================================================
// GLOBAL ARTICLE REPOSITORY & FILE PERSISTENCE
// ============================================================
Article* articles[MAX_ARTICLES];
int articleCount = 0;

// Save all polymorphic articles to binary file
void saveAllToFile() {
    ofstream file(DATA_FILE, ios::binary | ios::trunc);
    if (!file) return;

    for (int i = 0; i < articleCount; i++) {
        FileRecord rec;
        rec.id = articles[i]->getId();
        strcpy(rec.title, articles[i]->getTitle());
        strcpy(rec.reporter, articles[i]->getReporter());
        rec.words = articles[i]->getWords();
        strcpy(rec.extra, articles[i]->getExtra());

        if (strcmp(articles[i]->getType(), "Local News") == 0) {
            rec.type = 1;
        } else {
            rec.type = 2;
        }
        file.write((char*)&rec, sizeof(FileRecord));
    }
    file.close();
}

// Load all polymorphic articles from binary file at startup
void loadAllFromFile() {
    ifstream file(DATA_FILE, ios::binary);
    if (!file) return;

    FileRecord rec;
    while (file.read((char*)&rec, sizeof(FileRecord)) && articleCount < MAX_ARTICLES) {
        if (rec.type == 1) {
            articles[articleCount++] = new NewsArticle(rec.id, rec.title, rec.reporter, rec.words, rec.extra);
        } else if (rec.type == 2) {
            articles[articleCount++] = new FeatureArticle(rec.id, rec.title, rec.reporter, rec.words, rec.extra);
        }
    }
    file.close();
}

// Check for duplicate article IDs
bool isDuplicateId(int id) {
    for (int i = 0; i < articleCount; i++) {
        if (articles[i]->getId() == id) {
            return true;
        }
    }
    return false;
}

// 1. Add News Article (Derived 1) using dynamic memory (new)
void addNewsArticle() {
    if (articleCount >= MAX_ARTICLES) {
        cout << "\nDatabase full! Maximum 50 articles.\n";
        return;
    }

    int id;
    cout << "\nEnter News Article ID: ";
    cin >> id;
    cin.ignore();

    if (id <= 0) {
        cout << "Error: ID must be a positive integer!\n";
        return;
    }
    if (isDuplicateId(id)) {
        cout << "Error: Article ID " << id << " already exists! Use a unique ID.\n";
        return;
    }

    // Dynamic memory allocation using new
    NewsArticle* news = new NewsArticle();
    cin >> *news; // Overloaded >> operator!

    // Assign ID via parameterized recreate
    NewsArticle* finalNews = new NewsArticle(id, news->getTitle(), news->getReporter(), news->getWords(), news->getExtra());
    delete news; // Clean temporary object

    articles[articleCount++] = finalNews;
    saveAllToFile();
    cout << "\n[SUCCESS] News Article " << id << " added and saved to binary file!\n";
}

// 2. Add Feature Article (Derived 2) using dynamic memory (new)
void addFeatureArticle() {
    if (articleCount >= MAX_ARTICLES) {
        cout << "\nDatabase full! Maximum 50 articles.\n";
        return;
    }

    int id;
    cout << "\nEnter Feature Article ID: ";
    cin >> id;
    cin.ignore();

    if (id <= 0) {
        cout << "Error: ID must be a positive integer!\n";
        return;
    }
    if (isDuplicateId(id)) {
        cout << "Error: Article ID " << id << " already exists! Use a unique ID.\n";
        return;
    }

    FeatureArticle* feat = new FeatureArticle();
    cin >> *feat; // Overloaded >> operator!

    FeatureArticle* finalFeat = new FeatureArticle(id, feat->getTitle(), feat->getReporter(), feat->getWords(), feat->getExtra());
    delete feat;

    articles[articleCount++] = finalFeat;
    saveAllToFile();
    cout << "\n[SUCCESS] Feature Article " << id << " added and saved to binary file!\n";
}

// 3. View All Articles (Polymorphism via Base Class Pointers & Overloaded <<)
void viewAllArticles() {
    if (articleCount == 0) {
        cout << "\nNo articles available in database!\n";
        return;
    }

    cout << "\n========================================================"
         << "\n ALL EDITORIAL ARTICLES (" << articleCount << " SAVED)"
         << "\n========================================================";

    // Runtime Polymorphism: Base pointer calls derived virtual display
    for (int i = 0; i < articleCount; i++) {
        cout << *articles[i]; // Overloaded << operator!
    }
}

// 4. Search Article by ID (Demonstrates == operator)
void searchArticle() {
    if (articleCount == 0) {
        cout << "\nDatabase is empty! Add articles first.\n";
        return;
    }

    int searchId;
    cout << "\nEnter Article ID to search: ";
    cin >> searchId;
    cin.ignore();

    bool found = false;
    for (int i = 0; i < articleCount; i++) {
        if (articles[i]->getId() == searchId) {
            cout << "\n[RECORD FOUND]";
            cout << *articles[i]; // Overloaded <<
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nArticle with ID " << searchId << " was not found!\n";
    }
}

// 5. Confirmed Safe Update (CA 3 Requirement: Update with Confirmation)
void updateArticleConfirmed() {
    if (articleCount == 0) {
        cout << "\nDatabase is empty! Nothing to update.\n";
        return;
    }

    int updateId;
    cout << "\nEnter Article ID to update: ";
    cin >> updateId;
    cin.ignore();

    int targetIndex = -1;
    for (int i = 0; i < articleCount; i++) {
        if (articles[i]->getId() == updateId) {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1) {
        cout << "\nArticle with ID " << updateId << " not found!\n";
        return;
    }

    cout << "\nCurrent Article Details:";
    cout << *articles[targetIndex];

    cout << "\nEnter Updated Details:\n";
    articles[targetIndex]->updateDetails();

    // Confirmation prompt (Safe Update)
    char confirm;
    cout << "\nAre you sure you want to save these changes to disk? (y/n): ";
    cin >> confirm;
    cin.ignore();

    if (confirm == 'y' || confirm == 'Y') {
        saveAllToFile();
        cout << "\n[CONFIRMED] Article " << updateId << " successfully updated and saved!\n";
    } else {
        // Rollback by reloading from disk
        for (int i = 0; i < articleCount; i++) delete articles[i];
        articleCount = 0;
        loadAllFromFile();
        cout << "\n[CANCELLED] Update discarded. File remains unchanged.\n";
    }
}

// 6. Confirmed Safe Delete (CA 3 Requirement: Delete with Confirmation & Memory Release)
void deleteArticleConfirmed() {
    if (articleCount == 0) {
        cout << "\nDatabase is empty! Nothing to delete.\n";
        return;
    }

    int deleteId;
    cout << "\nEnter Article ID to DELETE: ";
    cin >> deleteId;
    cin.ignore();

    int targetIndex = -1;
    for (int i = 0; i < articleCount; i++) {
        if (articles[i]->getId() == deleteId) {
            targetIndex = i;
            break;
        }
    }

    if (targetIndex == -1) {
        cout << "\nArticle with ID " << deleteId << " not found!\n";
        return;
    }

    cout << "\nArticle to be deleted:";
    cout << *articles[targetIndex];

    // Confirmation prompt (Safe Delete)
    char confirm;
    cout << "\n[WARNING] Are you sure you want to PERMANENTLY delete Article " << deleteId << "? (y/n): ";
    cin >> confirm;
    cin.ignore();

    if (confirm == 'y' || confirm == 'Y') {
        // 1. Release dynamic memory using delete (Calls Virtual Destructor)
        delete articles[targetIndex];

        // 2. Shift pointers in array
        for (int i = targetIndex; i < articleCount - 1; i++) {
            articles[i] = articles[i + 1];
        }
        articles[--articleCount] = nullptr;

        // 3. Update binary file
        saveAllToFile();
        cout << "\n[SUCCESS] Article " << deleteId << " permanently deleted from memory and disk!\n";
    } else {
        cout << "\n[CANCELLED] Deletion cancelled. Article preserved.\n";
    }
}

// 7. Demonstration of Operators, Type Conversion & Polymorphism (for Viva)
void demoOperatorsAndPolymorphism() {
    cout << "\n========================================================"
         << "\n CA 3 ADVANCED OOP DEMONSTRATION (UNITS IV - V)"
         << "\n========================================================\n";

    // 1. Demonstrating Base + Derived Classes & Dynamic Memory (new)
    cout << "\n--- 1. Polymorphism via Base Class Pointers (Late Binding) ---";
    Article* poly1 = new NewsArticle(901, "City Council Budget Meet", "Ramesh Sen", 420, "Town Hall");
    Article* poly2 = new FeatureArticle(902, "Traditional Pottery Revival", "Sunita Roy", 650, "Folk Arts");

    cout << "\nBase pointer pointing to NewsArticle:";
    cout << *poly1; // Calls NewsArticle::display via late binding!

    cout << "\nBase pointer pointing to FeatureArticle:";
    cout << *poly2; // Calls FeatureArticle::display via late binding!

    // 2. Demonstrating Overloaded Operators (==, <, +)
    cout << "\n--- 2. Operator Overloading Demonstration ---";
    cout << "\n[Operator ==]: Comparing poly1 and poly2 by ID:";
    if (*poly1 == *poly2) {
        cout << " IDs are equal.";
    } else {
        cout << " IDs are DIFFERENT (901 != 902). [Verified PASS]";
    }

    cout << "\n\n[Operator <]: Comparing word counts (" << poly1->getWords() << " vs " << poly2->getWords() << "):";
    if (*poly1 < *poly2) {
        cout << "\n " << poly1->getTitle() << " (" << poly1->getWords() << " words) is SHORTER than "
             << poly2->getTitle() << " (" << poly2->getWords() << " words). [Verified PASS]";
    }

    cout << "\n\n[Operator +]: Combining word counts of two articles:";
    int combinedWords = *poly1 + *poly2;
    cout << "\n Total Combined Word Count: " << combinedWords << " words ("
         << poly1->getWords() << " + " << poly2->getWords() << "). [Verified PASS]";

    // 3. Demonstrating Type Conversion (Class to Basic Type: Article to int)
    cout << "\n\n--- 3. Type Conversion Demonstration (Class to Basic) ---";
    int extractedWords = *poly1; // Invokes operator int()!
    cout << "\n Implicitly converted Article object to int (word count): " << extractedWords << " words.";

    // 4. Demonstrating Virtual Destructor & Dynamic Cleanup (delete)
    cout << "\n\n--- 4. Virtual Destructor & Dynamic Cleanup ---";
    delete poly1; // Virtual destructor ensures ~NewsArticle() is called!
    delete poly2; // Virtual destructor ensures ~FeatureArticle() is called!
    cout << "\n Dynamic objects safely deallocated with zero memory leaks.\n"
         << "========================================================\n";
}

// Cleanup all memory at exit
void cleanupAllMemory() {
    for (int i = 0; i < articleCount; i++) {
        delete articles[i];
        articles[i] = nullptr;
    }
    articleCount = 0;
}

// ============================================================
// MAIN FUNCTION
// ============================================================
int main() {
    loadAllFromFile();

    cout << "========================================================\n"
         << " COMMUNITY NEWSPAPER EDITORIAL DESK - CA 3\n"
         << " Himanshu Gupta | Roll 52 | Units IV - V (Reuse & Delete)\n"
         << "========================================================\n";

    if (articleCount > 0) {
        cout << "[PERSISTENCE] Restored " << articleCount
             << " article(s) from " << DATA_FILE << ".\n";
    } else {
        cout << "[PERSISTENCE] Database initialized (empty or newly created).\n";
    }

    int choice;
    while (true) {
        cout << "\n---------------- MENU ----------------\n"
             << "1. Add News Article (Derived Class 1)\n"
             << "2. Add Feature Article (Derived Class 2)\n"
             << "3. View All Articles (Polymorphism & <<)\n"
             << "4. Search Article by ID (== Operator)\n"
             << "5. Update Article (Confirmed Safe Update)\n"
             << "6. Delete Article (Confirmed Safe Delete)\n"
             << "7. Demonstrate Operators, Types & Polymorphism\n"
             << "8. Exit\n"
             << "--------------------------------------\n"
             << "Enter choice (1-8): ";

        if (!(cin >> choice)) {
            break;
        }
        cin.ignore();

        switch (choice) {
            case 1: addNewsArticle(); break;
            case 2: addFeatureArticle(); break;
            case 3: viewAllArticles(); break;
            case 4: searchArticle(); break;
            case 5: updateArticleConfirmed(); break;
            case 6: deleteArticleConfirmed(); break;
            case 7: demoOperatorsAndPolymorphism(); break;
            case 8:
                saveAllToFile();
                cleanupAllMemory();
                cout << "\nProgram closed. All changes saved in " << DATA_FILE << ".\n";
                return 0;
            default:
                cout << "\nInvalid choice! Enter a number between 1 and 8.\n";
        }
    }

    cleanupAllMemory();
    return 0;
}
