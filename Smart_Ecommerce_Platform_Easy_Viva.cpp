#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <conio.h>     
#include <windows.h>   
using namespace std;

typedef WORD Color;

const Color C_TEXT    = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
const Color C_BRIGHT  = C_TEXT | FOREGROUND_INTENSITY;
const Color C_CYAN    = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const Color C_YELLOW  = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
const Color C_GREEN   = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
const Color C_RED     = FOREGROUND_RED | FOREGROUND_INTENSITY;
const Color C_MAGENTA = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const Color C_DIM     = FOREGROUND_INTENSITY;
const Color C_SELECT  = BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY | FOREGROUND_INTENSITY;

const Color TAG_OK   = BACKGROUND_GREEN | FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
const Color TAG_WARN = BACKGROUND_RED | BACKGROUND_GREEN | FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
const Color TAG_FAIL = BACKGROUND_RED | FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
const Color TAG_INFO = BACKGROUND_BLUE | BACKGROUND_GREEN | FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

const int LINE_WIDTH = 76;     
const int MENU_LINES = 14;     

const char BOX_TL = (char)201, BOX_TR = (char)187, BOX_BL = (char)200, BOX_BR = (char)188;
const char BOX_H  = (char)205, BOX_V  = (char)186;
const char BLOCK  = (char)219;

HANDLE consoleOut() { return GetStdHandle(STD_OUTPUT_HANDLE); }

void setColor(Color c) { SetConsoleTextAttribute(consoleOut(), c); }
void resetColor()      { setColor(C_TEXT); }

void clearScreen() { system("cls"); }

void setCursorVisible(bool visible) {
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(consoleOut(), &info);
    info.bVisible = visible ? TRUE : FALSE;
    SetConsoleCursorInfo(consoleOut(), &info);
}

COORD cursorPosition() {
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(consoleOut(), &info);
    return info.dwCursorPosition;
}

void setCursorPosition(COORD c) {
    cout.flush();
    SetConsoleCursorPosition(consoleOut(), c);
}

void typeText(const string& text, Color c, int delayMs) {
    setColor(c);
    for (size_t i = 0; i < text.size(); i++) {
        cout << text[i];
        cout.flush();
        Sleep(delayMs);
    }
    resetColor();
}

void printLine(const string& text, Color c) {
    string line = "  " + text;
    if ((int)line.size() < LINE_WIDTH) line += string(LINE_WIDTH - (int)line.size(), ' ');
    setColor(c);
    cout << line << "\n";
    resetColor();
}

void drawTitle(const string& title, Color boxColor = C_MAGENTA) {
    const int INNER = 70;
    string t = " " + title + " ";
    if ((int)t.size() > INNER) t = t.substr(0, INNER);
    int left  = (INNER - (int)t.size()) / 2;
    int right = INNER - (int)t.size() - left;
    setColor(boxColor);
    cout << "  " << BOX_TL << string(INNER, BOX_H) << BOX_TR << "\n";
    cout << "  " << BOX_V << string(left, ' ') << t << string(right, ' ') << BOX_V << "\n";
    cout << "  " << BOX_BL << string(INNER, BOX_H) << BOX_BR << "\n";
    resetColor();
}

void sectionHeading(const string& text) {
    cout << "\n";
    typeText("  >> " + text + "\n", C_YELLOW, 4);
}

void showStatus(const string& tag, Color tagColor, const string& msg) {
    cout << "  ";
    setColor(tagColor);
    cout << tag;
    resetColor();
    cout << "  " << msg << "\n";
}
void showSuccess(const string& msg) { showStatus("  OK  ",   TAG_OK,   msg); }
void showWarning(const string& msg) { showStatus("  WARN  ", TAG_WARN, msg); }
void showError(const string& msg)   { showStatus("  FAIL  ", TAG_FAIL, msg); }
void showInfo(const string& msg)    { showStatus("  INFO  ", TAG_INFO, msg); }

void clearCurrentLine() {
    cout << "\r" << string(LINE_WIDTH, ' ') << "\r";
}

void progressBar(const string& label, int totalMs) {
    const int BAR = 40;
    const int STEPS = 50;
    for (int s = 0; s <= STEPS; s++) {
        int percent = s * 100 / STEPS;
        int filled  = s * BAR / STEPS;
        cout << "\r  " << label << "  [";
        setColor(C_GREEN);
        for (int i = 0; i < filled; i++) cout << BLOCK;
        resetColor();
        for (int i = filled; i < BAR; i++) cout << '.';
        cout << "] " << setw(3) << percent << "%";
        cout.flush();
        Sleep(totalMs / STEPS);
    }
    cout << "\n";
}

enum LoaderStyle { LOAD_SPINNER, LOAD_EQUALIZER, LOAD_PROGRESS };

void runLoader(const string& label, int durationMs, LoaderStyle style) {
    if (style == LOAD_PROGRESS) { progressBar(label, durationMs); return; }

    const char frames[] = { '|', '/', '-', '\\' };
    const char levels[] = { ' ', (char)176, (char)177, (char)178, (char)219 };
    const Color levelColors[] = { C_DIM, C_GREEN, C_GREEN, C_YELLOW, C_RED };
    const int BARS = 16;

    int steps = durationMs / 60;
    if (steps < 1) steps = 1;

    for (int s = 0; s < steps; s++) {
        cout << "\r  ";
        if (style == LOAD_SPINNER) {
            setColor(C_CYAN);
            cout << frames[s % 4] << "  " << label << "...";
            resetColor();
        } else {
            cout << label << "  ";
            for (int b = 0; b < BARS; b++) {
                int level = rand() % 5;
                setColor(levelColors[level]);
                cout << levels[level] << levels[level];
            }
            resetColor();
        }
        cout.flush();
        Sleep(60);
    }
    clearCurrentLine();
}

void runSteps(const string steps[], int count) {
    for (int i = 0; i < count; i++) {
        setColor(C_YELLOW);
        cout << "  [ .. ] ";
        resetColor();
        cout << steps[i];
        cout.flush();
        for (int d = 0; d < 3; d++) { cout << '.'; cout.flush(); Sleep(120); }

        clearCurrentLine();
        setColor(C_GREEN);
        cout << "  [ OK ] ";
        resetColor();
        cout << steps[i] << "\n";
        Sleep(60);
    }
}

int arrowMenu(const string& title, const string items[], int count) {
    const int VISIBLE = 6;
    int selected = 0, top = 0;

    for (int i = 0; i < MENU_LINES; i++) cout << "\n";
    COORD anchor = cursorPosition();
    anchor.Y = (SHORT)(anchor.Y - MENU_LINES);
    anchor.X = 0;
    setCursorVisible(false);

    while (true) {
        if (selected < top) top = selected;
        if (selected >= top + VISIBLE) top = selected - VISIBLE + 1;

        setCursorPosition(anchor);
        drawTitle(title);
        printLine("", C_TEXT);
        if (top > 0) printLine("          more options above", C_YELLOW);
        else         printLine("", C_TEXT);

        for (int i = 0; i < VISIBLE; i++) {
            int idx = top + i;
            if (idx < count) {
                if (idx == selected) printLine("  >  " + items[idx], C_SELECT);
                else                 printLine("     " + items[idx], C_TEXT);
            } else {
                printLine("", C_TEXT);
            }
        }

        if (top + VISIBLE < count) printLine("          more options below", C_YELLOW);
        else                       printLine("", C_TEXT);
        printLine("", C_TEXT);
        printLine("UP/DOWN move     ENTER select     ESC back", C_DIM);

        int key = _getch();
        if (key == 224 || key == 0) {                       
            key = _getch();
            if (key == 72)      selected = (selected - 1 + count) % count;   
            else if (key == 80) selected = (selected + 1) % count;           
            else if (key == 71) selected = 0;                                
            else if (key == 79) selected = count - 1;                        
        } else if (key == 13 || key == 27) {                
            setCursorPosition(anchor);
            for (int i = 0; i < MENU_LINES; i++) printLine("", C_TEXT);   
            setCursorPosition(anchor);
            setCursorVisible(true);
            return (key == 13) ? selected : -1;
        }
    }
}

string trim(const string& s) {
    size_t first = s.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

string toLowerText(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

string numStr(long value) {
    ostringstream os;
    os << value;
    return os.str();
}

string fmt(double value, int decimals) {
    ostringstream os;
    os << fixed << setprecision(decimals) << value;
    return os.str();
}

string cut(const string& s, size_t maxLen) {
    if (s.size() <= maxLen) return s;
    return s.substr(0, maxLen - 2) + "..";
}

string padRight(const string& s, size_t width) {
    if (s.size() >= width) return s;
    return s + string(width - s.size(), ' ');
}

bool allDigits(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

bool isDecimalText(const string& s) {
    int digits = 0, dots = 0;
    for (size_t i = 0; i < s.size(); i++) {
        if (isdigit((unsigned char)s[i])) digits++;
        else if (s[i] == '.') dots++;
        else return false;
    }
    return digits > 0 && dots <= 1;
}

bool lettersAndSpacesOnly(const string& s) {
    bool hasLetter = false;
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (isalpha(c)) hasLetter = true;
        else if (c != ' ') return false;
    }
    return hasLetter;
}

string readRaw(const string& prompt) {
    setCursorVisible(true);
    setColor(C_GREEN);
    cout << "  " << prompt;
    resetColor();
    string line;
    if (!getline(cin, line)) {
        cout << "\n";
        showWarning("Input was closed. Exiting safely.");
        exit(0);
    }
    return trim(line);
}

int readInt(const string& prompt, int minValue, int maxValue) {
    while (true) {
        string s = readRaw(prompt);
        if (s.empty()) { showError("Nothing entered. Please type a whole number."); continue; }
        if (!allDigits(s)) { showError("Only digits (0-9) are allowed. Letters, symbols and negative numbers are not accepted."); continue; }
        if (s.size() > 9) { showError("That number is too large."); continue; }
        int value = atoi(s.c_str());
        if (value < minValue || value > maxValue) {
            showError("Value must be between " + numStr(minValue) + " and " + numStr(maxValue) + ".");
            continue;
        }
        return value;
    }
}

double readDecimal(const string& prompt, double minValue, double maxValue) {
    while (true) {
        string s = readRaw(prompt);
        if (s.empty()) { showError("Nothing entered. Please type a number."); continue; }
        if (!isDecimalText(s)) { showError("Only digits and one decimal point (.) are allowed."); continue; }
        double value = atof(s.c_str());
        if (value < minValue || value > maxValue) {
            showError("Value must be between " + numStr((long)minValue) + " and " + numStr((long)maxValue) + ".");
            continue;
        }
        return value;
    }
}

string readLettersOnly(const string& prompt, const string& label, int minLen, int maxLen) {
    while (true) {
        string s = readRaw(prompt);
        if (s.empty()) { showError(label + " cannot be empty."); continue; }
        if ((int)s.size() < minLen || (int)s.size() > maxLen) {
            showError(label + " must be between " + numStr(minLen) + " and " + numStr(maxLen) + " characters.");
            continue;
        }
        if (!lettersAndSpacesOnly(s)) {
            showError(label + " can contain only letters and spaces (no digits or symbols).");
            continue;
        }
        return s;
    }
}

string readPhone(const string& prompt) {
    while (true) {
        string s = readRaw(prompt);
        if (s.empty()) { showError("Phone number cannot be empty."); continue; }
        if (!allDigits(s)) { showError("Phone number can contain only digits (no spaces, dashes or letters)."); continue; }
        if (s.size() != 11) { showError("Phone number must be exactly 11 digits. Example: 03001234567"); continue; }
        if (s.substr(0, 2) != "03") { showError("Phone number must start with 03."); continue; }
        return s;
    }
}

bool readYesNo(const string& prompt) {
    while (true) {
        string s = toLowerText(readRaw(prompt));
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no")  return false;
        showError("Please answer Y (yes) or N (no).");
    }
}

const int MAX_PRODUCTS = 100;

struct Product {
    int id;
    string name;
    string category;     
    double price;
    double rating;
    int stock;
};

// Fixed-size array: stores all products. productCount tells how many slots are used.
Product products[MAX_PRODUCTS];
int productCount = 0;

bool cartContains(int productId);   

int findProductIndex(int id) {
    for (int i = 0; i < productCount; i++)
        if (products[i].id == id) return i;
    return -1;
}

void labelValue(const string& label, const string& value) {
    cout << "    " << left << setw(12) << label << ": " << value << "\n";
}

void printProductCard(const Product& p) {
    labelValue("Product ID", numStr(p.id));
    labelValue("Name", p.name);
    labelValue("Category", p.category);
    labelValue("Price", "Rs. " + fmt(p.price, 2));
    labelValue("Rating", fmt(p.rating, 1) + " / 5.0");
    labelValue("Stock", numStr(p.stock) + " units");
}

void printProductHeader() {
    setColor(C_CYAN);
    cout << "  " << left << setw(6) << "ID" << setw(22) << "Product" << setw(14) << "Category"
         << right << setw(12) << "Price" << setw(10) << "Rating" << setw(9) << "Stock" << "\n";
    cout << "  " << string(72, '-') << "\n";
    resetColor();
}

void printProductRow(const Product& p) {
    cout << "  " << left << setw(6) << p.id
         << setw(22) << cut(p.name, 21)
         << setw(14) << cut(p.category, 13)
         << right << setw(12) << fmt(p.price, 2)
         << setw(10) << fmt(p.rating, 1)
         << setw(9) << p.stock << "\n";
}

void displayProducts() {
    if (productCount == 0) { showInfo("The catalogue is empty. Add a product first."); return; }
    printProductHeader();
    for (int i = 0; i < productCount; i++) printProductRow(products[i]);
    cout << "\n  Total products: " << productCount << " of " << MAX_PRODUCTS << "\n";
}

const int CATEGORY_COUNT = 8;

const string CATEGORY_NAMES[CATEGORY_COUNT] = {
    "Electronics", "Fashion", "Home Living", "Sports",
    "Accessories", "Beauty", "Books", "Groceries"
};

const string CATEGORY_INFO[CATEGORY_COUNT] = {
    "Gadgets, audio and devices",
    "Clothing and footwear",
    "Kitchen, decor and lighting",
    "Fitness and outdoor gear",
    "Cases, bags and add-ons",
    "Personal care and grooming",
    "Books and stationery",
    "Food and daily essentials"
};

// GRAPH: An adjacency matrix stores category relationships.
// true means the two categories are connected.
bool categoryGraph[CATEGORY_COUNT][CATEGORY_COUNT];   

int findCategoryIndex(const string& name) {
    string key = toLowerText(name);
    for (int i = 0; i < CATEGORY_COUNT; i++)
        if (toLowerText(CATEGORY_NAMES[i]) == key) return i;
    return -1;
}

int countProductsIn(int categoryIndex) {
    int n = 0;
    for (int p = 0; p < productCount; p++)
        if (products[p].category == CATEGORY_NAMES[categoryIndex]) n++;
    return n;
}

int countRelationsOf(int categoryIndex) {
    int n = 0;
    for (int j = 0; j < CATEGORY_COUNT; j++)
        if (categoryGraph[categoryIndex][j]) n++;
    return n;
}

int chooseCategory(const string& title) {
    string labels[CATEGORY_COUNT];
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        labels[i] = padRight(CATEGORY_NAMES[i], 14) + padRight(CATEGORY_INFO[i], 32)
                  + "[" + numStr(countProductsIn(i)) + " products]";
    }
    return arrowMenu(title, labels, CATEGORY_COUNT);
}

void showCategoryCatalogue() {
    sectionHeading("CATEGORY CATALOGUE");
    setColor(C_CYAN);
    cout << "  " << left << setw(16) << "Category" << setw(34) << "Description"
         << setw(12) << "Products" << "Links\n";
    cout << "  " << string(70, '-') << "\n";
    resetColor();
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        cout << "  " << left << setw(16) << CATEGORY_NAMES[i]
             << setw(34) << CATEGORY_INFO[i]
             << setw(12) << countProductsIn(i)
             << countRelationsOf(i) << "\n";
    }
    cout << "\n";
    showInfo("Links = number of related categories in the graph.");
}

void displayCategoryGraph() {
    sectionHeading("CATEGORY GRAPH (ADJACENCY LIST VIEW)");
    bool anyEdge = false;
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        cout << "    " << left << setw(14) << CATEGORY_NAMES[i] << " -> ";
        bool any = false;
        for (int j = 0; j < CATEGORY_COUNT; j++) {
            if (categoryGraph[i][j]) {
                if (any) cout << ", ";
                cout << CATEGORY_NAMES[j];
                any = true;
            }
        }
        if (!any) cout << "(no related categories)";
        else anyEdge = true;
        cout << "\n";
    }
    if (!anyEdge) showInfo("No relationships yet. Add one from the category menu.");
}

void addCategoryRelation() {
    sectionHeading("ADD CATEGORY RELATIONSHIP");
    int a = chooseCategory("FIRST CATEGORY");
    if (a == -1) { showWarning("Cancelled."); return; }
    int b = chooseCategory("SECOND CATEGORY");
    if (b == -1) { showWarning("Cancelled."); return; }

    if (a == b) { showError("A category cannot be related to itself."); return; }
    if (categoryGraph[a][b]) {
        showWarning("\"" + CATEGORY_NAMES[a] + "\" and \"" + CATEGORY_NAMES[b] + "\" are already related.");
        return;
    }
    const string steps[] = { "Validating categories", "Adding both directions" };
    runSteps(steps, 2);
    categoryGraph[a][b] = categoryGraph[b][a] = true;
    showSuccess(CATEGORY_NAMES[a] + " <--> " + CATEGORY_NAMES[b] + " relationship added.");
}

// BFS (Breadth-First Search): visits nearby connected categories first.
// A queue makes sure categories are visited in first-in, first-out order.
void bfsCategories() {
    sectionHeading("BREADTH-FIRST SEARCH (BFS)");
    int start = chooseCategory("START CATEGORY");
    if (start == -1) { showWarning("Cancelled."); return; }

    bool visited[CATEGORY_COUNT] = { false };
    int queue[CATEGORY_COUNT];
    int front = 0, rear = 0;
    visited[start] = true;
    queue[rear++] = start;

    cout << "\n    BFS order: ";
    bool first = true;
    while (front < rear) {
        int v = queue[front++];
        if (!first) cout << " -> ";
        cout << CATEGORY_NAMES[v];
        first = false;
        for (int u = 0; u < CATEGORY_COUNT; u++) {
            if (categoryGraph[v][u] && !visited[u]) {
                visited[u] = true;
                queue[rear++] = u;
            }
        }
    }
    cout << "\n";
}

// DFS (Depth-First Search): follows one path as far as possible, then returns.
// Recursion is used to visit connected categories.
void dfsVisit(int v, bool visited[], bool& first) {
    visited[v] = true;
    if (!first) cout << " -> ";
    cout << CATEGORY_NAMES[v];
    first = false;
    for (int u = 0; u < CATEGORY_COUNT; u++)
        if (categoryGraph[v][u] && !visited[u]) dfsVisit(u, visited, first);
}

void dfsCategories() {
    sectionHeading("DEPTH-FIRST SEARCH (DFS)");
    int start = chooseCategory("START CATEGORY");
    if (start == -1) { showWarning("Cancelled."); return; }

    bool visited[CATEGORY_COUNT] = { false };
    bool first = true;
    cout << "\n    DFS order: ";
    dfsVisit(start, visited, first);
    cout << "\n";
}

void addProduct() {
    sectionHeading("ADD NEW PRODUCT");
    if (productCount == MAX_PRODUCTS) { showError("Product storage is full (maximum 100 products)."); return; }

    Product p;
    p.id = readInt("Product ID (1 - 999999): ", 1, 999999);
    if (findProductIndex(p.id) != -1) { showError("Product ID " + numStr(p.id) + " already exists."); return; }

    p.name = readLettersOnly("Product name (letters only): ", "Product name", 2, 40);

    int c = chooseCategory("SELECT CATEGORY");
    if (c == -1) { showWarning("No category selected. Product was not added."); return; }
    p.category = CATEGORY_NAMES[c];

    p.price  = readDecimal("Price in Rs. (1 - 1000000): ", 1, 1000000);
    p.rating = readDecimal("Rating (0 - 5): ", 0, 5);
    p.stock  = readInt("Stock quantity (0 - 100000): ", 0, 100000);

    cout << "\n";
    printProductCard(p);
    cout << "\n";
    if (!readYesNo("Save this product? (Y/N): ")) { showWarning("Product was not saved."); return; }

    const string steps[] = { "Validating product details", "Assigning category", "Saving to catalogue" };
    runSteps(steps, 3);
    products[productCount++] = p;
    showSuccess("Product \"" + p.name + "\" added to " + p.category + ".");
}

void updateProduct() {
    sectionHeading("MODIFY PRODUCT");
    int id = readInt("Product ID to modify: ", 1, 999999);
    int i = findProductIndex(id);
    if (i == -1) { showError("No product exists with ID " + numStr(id) + "."); return; }

    cout << "\n  Current details:\n";
    printProductCard(products[i]);
    cout << "\n";
    showInfo("Enter the new details. They replace the current values.");

    Product p = products[i];
    p.id   = id;
    p.name = readLettersOnly("New name (letters only): ", "Product name", 2, 40);

    int c = chooseCategory("NEW CATEGORY");
    if (c == -1) { showWarning("No category selected. Changes discarded."); return; }
    p.category = CATEGORY_NAMES[c];

    p.price  = readDecimal("New price in Rs. (1 - 1000000): ", 1, 1000000);
    p.rating = readDecimal("New rating (0 - 5): ", 0, 5);
    p.stock  = readInt("New stock quantity (0 - 100000): ", 0, 100000);

    if (!readYesNo("Save these changes? (Y/N): ")) { showWarning("Changes discarded. Product is unchanged."); return; }

    const string steps[] = { "Validating new details", "Updating product record" };
    runSteps(steps, 2);
    products[i] = p;
    showSuccess("Product " + numStr(id) + " updated.");
}

void deleteProduct() {
    sectionHeading("DELETE PRODUCT");
    int id = readInt("Product ID to delete: ", 1, 999999);
    int index = findProductIndex(id);
    if (index == -1) { showError("No product exists with ID " + numStr(id) + "."); return; }
    if (cartContains(id)) {
        showError("This product is in the shopping cart. Remove it from the cart first.");
        return;
    }

    printProductCard(products[index]);
    cout << "\n";
    if (!readYesNo("Delete this product permanently? (Y/N): ")) { showWarning("Deletion cancelled."); return; }

    runLoader("Removing product", 600, LOAD_SPINNER);
    for (int i = index; i < productCount - 1; i++) products[i] = products[i + 1];
    productCount--;
    showSuccess("Product deleted.");
}

// LINEAR SEARCH: checks product IDs one by one until a match is found.
void linearSearchProduct() {
    sectionHeading("LINEAR SEARCH (BY ID)");
    if (productCount == 0) { showInfo("The catalogue is empty."); return; }
    int id = readInt("Product ID to find: ", 1, 999999);

    runLoader("Scanning records", 500, LOAD_SPINNER);
    int checked = 0;
    for (int i = 0; i < productCount; i++) {
        checked++;
        if (products[i].id == id) {
            printProductHeader();
            printProductRow(products[i]);
            showInfo("Found after checking " + numStr(checked) + " record(s).");
            return;
        }
    }
    showError("Not found. All " + numStr(productCount) + " records were checked.");
}

// BUBBLE SORT: compare neighbouring product IDs and swap them if needed.
// After each pass, the largest remaining ID moves to the end.
// This sort is needed before binary search because binary search needs sorted data.
void sortProductsById() {
    for (int i = 0; i < productCount - 1; i++)
        for (int j = 0; j < productCount - i - 1; j++)
            if (products[j].id > products[j + 1].id) {
                Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
}

// BINARY SEARCH: works on sorted IDs and repeatedly checks the middle item.
// It discards half of the remaining search range each time.
void binarySearchProduct() {
    sectionHeading("BINARY SEARCH (BY ID)");
    if (productCount == 0) { showInfo("The catalogue is empty."); return; }
    showInfo("Binary search needs sorted data, so products are sorted by ID first.");
    sortProductsById();

    int id = readInt("Product ID to find: ", 1, 999999);
    runLoader("Narrowing the search range", 500, LOAD_SPINNER);

    int low = 0, high = productCount - 1, steps = 0;
    while (low <= high) {
        steps++;
        int mid = low + (high - low) / 2;
        if (products[mid].id == id) {
            printProductHeader();
            printProductRow(products[mid]);
            showInfo("Found in " + numStr(steps) + " step(s).");
            return;
        }
        if (products[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    showError("No product with ID " + numStr(id) + " (" + numStr(steps) + " steps).");
}

void sortProductsBy() {
    sectionHeading("SORT PRODUCTS");
    if (productCount < 2) { showInfo("At least two products are needed to sort."); return; }

    cout << "    1. Price (low to high)\n";
    cout << "    2. Rating (high to low)\n";
    cout << "    3. Stock (high to low)\n\n";
    int choice = readInt("Choose 1 - 3: ", 1, 3);

    for (int i = 0; i < productCount - 1; i++) {
        for (int j = 0; j < productCount - i - 1; j++) {
            bool swapNeeded;
            if (choice == 1)      swapNeeded = products[j].price > products[j + 1].price;
            else if (choice == 2) swapNeeded = products[j].rating < products[j + 1].rating;
            else                  swapNeeded = products[j].stock < products[j + 1].stock;

            if (swapNeeded) {
                Product t = products[j];
                products[j] = products[j + 1];
                products[j + 1] = t;
            }
        }
    }
    string label = (choice == 1) ? "price" : (choice == 2) ? "rating" : "stock";
    showSuccess("Products sorted by " + label + ".");
    displayProducts();
}

void recommendRelatedProducts() {
    sectionHeading("RECOMMENDED PRODUCTS");
    int c = chooseCategory("CATEGORY YOU ARE INTERESTED IN");
    if (c == -1) { showWarning("Cancelled."); return; }

    runLoader("Finding related products", 600, LOAD_SPINNER);
    bool any = false;
    for (int u = 0; u < CATEGORY_COUNT; u++) {
        if (!categoryGraph[c][u]) continue;
        bool headerShown = false;
        for (int p = 0; p < productCount; p++) {
            if (products[p].category != CATEGORY_NAMES[u]) continue;
            if (!headerShown) {
                cout << "\n  Related category: ";
                setColor(C_CYAN);
                cout << CATEGORY_NAMES[u];
                resetColor();
                cout << "\n";
                printProductHeader();
                headerShown = true;
            }
            printProductRow(products[p]);
            any = true;
        }
    }
    if (!any) showInfo("No products found in categories related to \"" + CATEGORY_NAMES[c] + "\".");
}

void browseByCategory() {
    sectionHeading("BROWSE PRODUCTS BY CATEGORY");
    int c = chooseCategory("SELECT A CATEGORY");
    if (c == -1) { showWarning("Cancelled."); return; }

    runLoader("Loading category", 400, LOAD_SPINNER);
    cout << "\n";
    showInfo(CATEGORY_NAMES[c] + " - " + CATEGORY_INFO[c]);
    if (countProductsIn(c) == 0) { showInfo("No products in this category yet."); return; }

    printProductHeader();
    for (int p = 0; p < productCount; p++)
        if (products[p].category == CATEGORY_NAMES[c]) printProductRow(products[p]);
}

// LINKED LIST: each cart node stores one product and points to the next node.
// This lets the cart grow when new products are added.
struct CartNode {
    int productId;
    int quantity;
    CartNode* next;
};

CartNode* cartHead = NULL;

// Search the cart by moving from the first node to the next node.
CartNode* findCartNode(int productId) {
    CartNode* cur = cartHead;
    while (cur && cur->productId != productId) cur = cur->next;
    return cur;
}

bool cartContains(int productId) { return findCartNode(productId) != NULL; }

int cartQuantity(int productId) {
    CartNode* node = findCartNode(productId);
    return node ? node->quantity : 0;
}

double cartTotal() {
    double total = 0;
    for (CartNode* cur = cartHead; cur; cur = cur->next) {
        int i = findProductIndex(cur->productId);
        if (i != -1) total += products[i].price * cur->quantity;
    }
    return total;
}

void printCartTable() {
    setColor(C_CYAN);
    cout << "  " << left << setw(6) << "ID" << setw(24) << "Product" << setw(8) << "Qty"
         << right << setw(14) << "Unit price" << setw(16) << "Subtotal" << "\n";
    cout << "  " << string(68, '-') << "\n";
    resetColor();
    for (CartNode* cur = cartHead; cur; cur = cur->next) {
        int i = findProductIndex(cur->productId);
        if (i == -1) continue;
        cout << "  " << left << setw(6) << cur->productId
             << setw(24) << cut(products[i].name, 23)
             << setw(8) << cur->quantity
             << right << setw(14) << fmt(products[i].price, 2)
             << setw(16) << fmt(products[i].price * cur->quantity, 2) << "\n";
    }
}

void viewCart() {
    sectionHeading("YOUR SHOPPING CART");
    if (!cartHead) { showInfo("Your cart is empty."); return; }
    printCartTable();
    cout << "\n  Total: Rs. " << fmt(cartTotal(), 2) << "\n";
}

// Add a product to the linked-list shopping cart.
void addToCart() {
    sectionHeading("ADD TO CART");
    if (productCount == 0) { showInfo("No products are available yet."); return; }
    displayProducts();
    cout << "\n";

    int id = readInt("Product ID to add: ", 1, 999999);
    int index = findProductIndex(id);
    if (index == -1) { showError("No product exists with ID " + numStr(id) + "."); return; }

    Product& p = products[index];
    if (p.stock == 0) { showError("\"" + p.name + "\" is out of stock."); return; }

    int available = p.stock - cartQuantity(id);
    if (available <= 0) {
        showError("Your cart already holds every available unit of \"" + p.name + "\".");
        return;
    }

    int qty = readInt("Quantity (1 - " + numStr(available) + "): ", 1, available);
    runLoader("Adding to cart", 600, LOAD_PROGRESS);

    CartNode* node = findCartNode(id);
    if (node) {
        node->quantity += qty;
        showSuccess("Cart updated. \"" + p.name + "\" quantity is now " + numStr(node->quantity) + ".");
        return;
    }

    CartNode* fresh = new CartNode;
    fresh->productId = id;
    fresh->quantity = qty;
    fresh->next = NULL;
    if (!cartHead) {
        cartHead = fresh;
    } else {
        CartNode* last = cartHead;
        while (last->next) last = last->next;
        last->next = fresh;
    }
    showSuccess(numStr(qty) + " x \"" + p.name + "\" added to your cart.");
}

// Removing a linked-list node needs the previous node to reconnect the list.
void removeFromCart() {
    sectionHeading("REMOVE FROM CART");
    if (!cartHead) { showInfo("Your cart is empty."); return; }
    printCartTable();
    cout << "\n";

    int id = readInt("Product ID to remove: ", 1, 999999);
    CartNode* cur = cartHead;
    CartNode* prev = NULL;
    while (cur && cur->productId != id) { prev = cur; cur = cur->next; }
    if (!cur) { showError("Product " + numStr(id) + " is not in your cart."); return; }

    if (!prev) cartHead = cur->next;
    else       prev->next = cur->next;
    delete cur;
    showSuccess("Item removed from cart.");
}

void clearCart() {
    while (cartHead) {
        CartNode* t = cartHead;
        cartHead = cartHead->next;
        delete t;
    }
}

// STACK: recently viewed product IDs are stored in an array.
// The newest product is at the top, so it is displayed first.
const int MAX_RECENT = 10;
int recentStack[MAX_RECENT];
int recentTop = -1;

// Stack push: add the newest viewed product at the top of the stack.
void pushRecent(int id) {
    if (recentTop >= 0 && recentStack[recentTop] == id) return;   
    if (recentTop == MAX_RECENT - 1) {
        for (int i = 0; i < recentTop; i++) recentStack[i] = recentStack[i + 1];
        recentTop--;
    }
    recentStack[++recentTop] = id;
}

void viewProductAndRecord() {
    sectionHeading("VIEW PRODUCT DETAILS");
    if (productCount == 0) { showInfo("The catalogue is empty."); return; }
    int id = readInt("Product ID to view: ", 1, 999999);
    int i = findProductIndex(id);
    if (i == -1) { showError("No product exists with ID " + numStr(id) + "."); return; }

    runLoader("Opening product", 400, LOAD_SPINNER);
    cout << "\n";
    printProductCard(products[i]);
    pushRecent(id);
    showInfo("Added to recently viewed products.");
}

void showRecentlyViewed() {
    sectionHeading("RECENTLY VIEWED (MOST RECENT FIRST)");
    if (recentTop == -1) { showInfo("You have not viewed any products yet."); return; }
    printProductHeader();
    for (int i = recentTop; i >= 0; i--) {
        int index = findProductIndex(recentStack[i]);
        if (index != -1) printProductRow(products[index]);
    }
}

struct Customer {
    int id;
    string name;
    string phone;
};

// BINARY SEARCH TREE (BST): customers are arranged by customer ID.
// Smaller IDs go left; larger IDs go right.
struct BSTNode {
    Customer data;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* customerRoot = NULL;
int customerCount = 0;

BSTNode* insertCustomer(BSTNode* root, const Customer& c) {
    if (!root) {
        BSTNode* n = new BSTNode;
        n->data = c;
        n->left = n->right = NULL;
        return n;
    }
    if (c.id < root->data.id)      root->left = insertCustomer(root->left, c);
    else if (c.id > root->data.id) root->right = insertCustomer(root->right, c);
    return root;
}

BSTNode* searchCustomer(BSTNode* root, int id) {
    if (!root || root->data.id == id) return root;
    if (id < root->data.id) return searchCustomer(root->left, id);
    return searchCustomer(root->right, id);
}

// In a BST, the smallest value is found by following left links.
BSTNode* minimumNode(BSTNode* root) {
    while (root && root->left) root = root->left;
    return root;
}

// BST deletion has three cases: no child, one child, or two children.
// With two children, replace the node with the smallest ID from its right side.
BSTNode* deleteCustomer(BSTNode* root, int id) {
    if (!root) return NULL;
    if (id < root->data.id) {
        root->left = deleteCustomer(root->left, id);
    } else if (id > root->data.id) {
        root->right = deleteCustomer(root->right, id);
    } else {
        if (!root->left)  { BSTNode* r = root->right; delete root; return r; }
        if (!root->right) { BSTNode* l = root->left;  delete root; return l; }
        BSTNode* successor = minimumNode(root->right);
        root->data = successor->data;
        root->right = deleteCustomer(root->right, successor->data.id);
    }
    return root;
}

// In-order traversal prints BST customers in ascending ID order.
void displayCustomersInOrder(BSTNode* root) {
    if (!root) return;
    displayCustomersInOrder(root->left);
    cout << "  " << left << setw(8) << root->data.id
         << setw(26) << cut(root->data.name, 25)
         << setw(16) << root->data.phone << "\n";
    displayCustomersInOrder(root->right);
}

void printCustomerCard(const Customer& c) {
    labelValue("Customer ID", numStr(c.id));
    labelValue("Name", c.name);
    labelValue("Phone", c.phone);
}

void addCustomer() {
    sectionHeading("ADD CUSTOMER");
    int id = readInt("Customer ID (1 - 999999): ", 1, 999999);
    if (searchCustomer(customerRoot, id)) { showError("Customer ID " + numStr(id) + " already exists."); return; }

    Customer c;
    c.id = id;
    c.name = readLettersOnly("Customer name (letters only): ", "Customer name", 2, 40);
    c.phone = readPhone("Phone number (e.g. 03001234567): ");

    cout << "\n";
    printCustomerCard(c);
    cout << "\n";
    if (!readYesNo("Save this customer? (Y/N): ")) { showWarning("Customer was not saved."); return; }

    const string steps[] = { "Validating customer record", "Inserting into customer tree", "Saving record" };
    runSteps(steps, 3);
    customerRoot = insertCustomer(customerRoot, c);
    customerCount++;
    showSuccess("Customer \"" + c.name + "\" registered.");
}

void searchCustomerRecord() {
    sectionHeading("SEARCH CUSTOMER");
    if (!customerRoot) { showInfo("No customers are registered yet."); return; }
    int id = readInt("Customer ID: ", 1, 999999);

    runLoader("Searching the tree", 500, LOAD_SPINNER);
    BSTNode* found = searchCustomer(customerRoot, id);
    if (!found) { showError("No customer with ID " + numStr(id) + "."); return; }
    cout << "\n";
    Customer c = found->data;
    printCustomerCard(c);
}

void deleteCustomerRecord() {
    sectionHeading("DELETE CUSTOMER");
    if (!customerRoot) { showInfo("No customers are registered yet."); return; }
    int id = readInt("Customer ID to delete: ", 1, 999999);
    BSTNode* found = searchCustomer(customerRoot, id);
    if (!found) { showError("No customer with ID " + numStr(id) + "."); return; }

    cout << "\n";
    Customer c = found->data;
    printCustomerCard(c);
    cout << "\n";
    if (!readYesNo("Delete this customer? (Y/N): ")) { showWarning("Deletion cancelled."); return; }

    runLoader("Removing customer", 600, LOAD_SPINNER);
    customerRoot = deleteCustomer(customerRoot, id);
    customerCount--;
    showSuccess("Customer deleted.");
}

void displayAllCustomers() {
    sectionHeading("ALL CUSTOMERS (IN-ORDER TRAVERSAL)");
    if (!customerRoot) { showInfo("No customers are registered yet."); return; }
    setColor(C_CYAN);
    cout << "  " << left << setw(8) << "ID" << setw(26) << "Name" << setw(16) << "Phone" << "\n";
    cout << "  " << string(50, '-') << "\n";
    resetColor();
    displayCustomersInOrder(customerRoot);
    cout << "\n  Total customers: " << customerCount << "\n";
}

void clearCustomers(BSTNode* root) {
    if (!root) return;
    clearCustomers(root->left);
    clearCustomers(root->right);
    delete root;
}

struct Order {
    int id;
    int customerId;
    string customerName;
    double total;
};

int nextOrderId = 1001;

// NORMAL QUEUE: pending orders are processed in FIFO order
// (First In, First Out). The oldest order is processed first.
const int MAX_ORDERS = 100;
Order orderQueue[MAX_ORDERS];
int qFront = 0, qRear = -1, qCount = 0;

// Enqueue means add an order at the rear of the pending queue.
bool enqueueOrder(const Order& o) {
    if (qRear == MAX_ORDERS - 1) return false;
    orderQueue[++qRear] = o;
    qCount++;
    return true;
}

// Dequeue means remove the oldest order from the front of the queue.
bool dequeueOrder(Order& out) {
    if (qCount == 0) return false;
    out = orderQueue[qFront++];
    qCount--;
    if (qCount == 0) { qFront = 0; qRear = -1; }
    return true;
}

// CIRCULAR QUEUE: the last array position connects back to position zero.
// This allows dispatch positions to be reused after an order leaves.
const int DISPATCH_SIZE = 10;
int dispatchQueue[DISPATCH_SIZE];
int dFront = 0, dRear = -1, dCount = 0;

// Circular queue insertion: move rear forward and wrap around using modulo (%).
void enqueueDispatch(int orderId) {
    dRear = (dRear + 1) % DISPATCH_SIZE;
    dispatchQueue[dRear] = orderId;
    dCount++;
}

// Remove the front dispatch item, then move front forward in a circle.
int dequeueDispatch() {
    int id = dispatchQueue[dFront];
    dFront = (dFront + 1) % DISPATCH_SIZE;
    dCount--;
    return id;
}

// DOUBLY LINKED LIST: every history node points both forward and backward.
// This supports moving through order history in either direction.
struct HistoryNode {
    Order data;
    HistoryNode* prev;
    HistoryNode* next;
};

HistoryNode* historyHead = NULL;
HistoryNode* historyTail = NULL;
int historyCount = 0;

// Add a completed order at the end of the doubly linked history list.
void addHistory(const Order& order) {
    HistoryNode* node = new HistoryNode;
    node->data = order;
    node->next = NULL;
    node->prev = historyTail;
    if (!historyHead) historyHead = node;
    else historyTail->next = node;
    historyTail = node;
    historyCount++;
}

void printOrderRow(const Order& o) {
    cout << "  Order #" << o.id << "   Customer " << o.customerId << " (" << o.customerName
         << ")   Total: Rs. " << fmt(o.total, 2) << "\n";
}

// Checkout checks the customer and stock, creates an order, then empties the cart.
void checkout() {
    sectionHeading("CHECKOUT");
    if (!cartHead) { showInfo("Your cart is empty. Add products first."); return; }
    if (qRear == MAX_ORDERS - 1) { showError("The order queue is full. Process pending orders first."); return; }

    int customerId = readInt("Your customer ID: ", 1, 999999);
    BSTNode* customer = searchCustomer(customerRoot, customerId);
    if (!customer) { showError("Customer " + numStr(customerId) + " is not registered. Add the customer first."); return; }

    for (CartNode* c = cartHead; c; c = c->next) {
        int i = findProductIndex(c->productId);
        if (i == -1) { showError("A product in your cart no longer exists. Remove it and try again."); return; }
        if (products[i].stock < c->quantity) {
            showError("Only " + numStr(products[i].stock) + " unit(s) of \"" + products[i].name + "\" left. Update your cart.");
            return;
        }
    }

    viewCart();
    cout << "\n";
    if (!readYesNo("Confirm and place this order? (Y/N): ")) { showWarning("Order cancelled. Your cart is unchanged."); return; }

    const string steps[] = { "Reserving stock", "Creating order record", "Adding to pending queue" };
    runSteps(steps, 3);

    for (CartNode* c = cartHead; c; c = c->next)
        products[findProductIndex(c->productId)].stock -= c->quantity;

    Order order;
    order.id = nextOrderId++;
    order.customerId = customerId;
    order.customerName = customer->data.name;
    order.total = cartTotal();
    enqueueOrder(order);
    clearCart();

    showSuccess("Order #" + numStr(order.id) + " placed. Total: Rs. " + fmt(order.total, 2));
}

void showPendingOrders() {
    sectionHeading("PENDING ORDERS (FIFO)");
    if (qCount == 0) { showInfo("There are no pending orders."); return; }
    for (int i = 0; i < qCount; i++) {
        cout << "  " << (i + 1) << ". ";
        printOrderRow(orderQueue[qFront + i]);
    }
}

// Move the oldest pending order into history and the dispatch circular queue.
void processNextOrder() {
    sectionHeading("PROCESS NEXT ORDER");
    if (qCount == 0) { showInfo("There are no pending orders to process."); return; }
    if (dCount == DISPATCH_SIZE) { showError("The dispatch queue is full (10 orders). Dispatch an order first."); return; }

    runLoader("Moving order to dispatch", 500, LOAD_SPINNER);
    Order o;
    dequeueOrder(o);
    addHistory(o);
    enqueueDispatch(o.id);
    showSuccess("Order #" + numStr(o.id) + " processed and sent to the dispatch queue.");
}

void showDispatchQueue() {
    sectionHeading("DISPATCH QUEUE (CIRCULAR)");
    if (dCount == 0) { showInfo("The dispatch queue is empty."); return; }
    cout << "  Orders waiting: " << dCount << " of " << DISPATCH_SIZE << "\n";
    for (int i = 0; i < dCount; i++) {
        int index = (dFront + i) % DISPATCH_SIZE;
        cout << "    " << (i + 1) << ". Order #" << dispatchQueue[index] << "\n";
    }
}

void dispatchNextOrder() {
    sectionHeading("DISPATCH ORDER");
    if (dCount == 0) { showInfo("No orders are waiting for dispatch."); return; }
    int id = dequeueDispatch();
    showSuccess("Order #" + numStr(id) + " dispatched successfully.");
}

// Draw an animated bar chart using completed orders stored in history.
void showSalesGraph() {
    sectionHeading("SALES GRAPH");
    if (historyCount == 0) { showInfo("No sales yet. Process an order first."); return; }

    const int MAX_ROWS = 12;
    const int BAR_WIDTH = 40;
    const int FRAMES = 12;

    Order rows[MAX_ROWS];
    int n = 0;
    int skip = historyCount - MAX_ROWS;
    if (skip < 0) skip = 0;
    int index = 0;
    for (HistoryNode* cur = historyHead; cur; cur = cur->next) {
        if (index >= skip && n < MAX_ROWS) rows[n++] = cur->data;
        index++;
    }

    double maxTotal = 0;
    for (int i = 0; i < n; i++)
        if (rows[i].total > maxTotal) maxTotal = rows[i].total;
    if (maxTotal <= 0) maxTotal = 1;

    for (int i = 0; i < n; i++) cout << "\n";
    COORD start = cursorPosition();
    start.Y = (SHORT)(start.Y - n);
    start.X = 0;

    for (int f = 1; f <= FRAMES; f++) {
        setCursorPosition(start);
        for (int i = 0; i < n; i++) {
            int full = (int)(rows[i].total / maxTotal * BAR_WIDTH + 0.5);
            int len = full * f / FRAMES;
            Color barColor = (rows[i].total == maxTotal) ? C_YELLOW : C_GREEN;

            cout << "  " << left << setw(12) << ("Order #" + numStr(rows[i].id));
            setColor(barColor);
            for (int b = 0; b < len; b++) cout << BLOCK;
            resetColor();
            cout << string(BAR_WIDTH - len, ' ') << "  Rs. " << fmt(rows[i].total, 2) << "\n";
        }
        cout.flush();
        Sleep(80);
    }

    double allTotal = 0;
    for (HistoryNode* cur = historyHead; cur; cur = cur->next) allTotal += cur->data.total;

    cout << "\n";
    setColor(C_CYAN);
    cout << "  All-time sales: Rs. " << fmt(allTotal, 2) << " from " << historyCount << " order(s)\n";
    resetColor();
    showInfo("Yellow bar = highest order. Chart shows the latest " + numStr(n) + " order(s).");
}

void showHistoryForward() {
    sectionHeading("ORDER HISTORY (OLDEST TO NEWEST)");
    if (!historyHead) { showInfo("No order history yet."); return; }
    for (HistoryNode* cur = historyHead; cur; cur = cur->next) printOrderRow(cur->data);
}

void showHistoryBackward() {
    sectionHeading("ORDER HISTORY (NEWEST TO OLDEST)");
    if (!historyTail) { showInfo("No order history yet."); return; }
    for (HistoryNode* cur = historyTail; cur; cur = cur->prev) printOrderRow(cur->data);
}

int historyPosition(HistoryNode* target) {
    int pos = 1;
    for (HistoryNode* cur = historyHead; cur && cur != target; cur = cur->next) pos++;
    return pos;
}

void navigateHistory() {
    sectionHeading("HISTORY NAVIGATOR");
    if (!historyHead) { showInfo("No order history yet."); return; }

    HistoryNode* cur = historyHead;
    string note;
    setCursorVisible(false);

    while (true) {
        clearScreen();
        drawTitle("ORDER HISTORY NAVIGATOR");
        cout << "\n";
        cout << "    Position " << historyPosition(cur) << " of " << historyCount << "\n\n";
        printOrderRow(cur->data);
        cout << "\n";
        if (!cur->prev) cout << "    (This is the first order)\n";
        if (!cur->next) cout << "    (This is the last order)\n";

        if (!note.empty()) {
            setColor(C_RED);
            cout << "\n    " << note << "\n";
            resetColor();
        }
        note = "";
        cout << "\n    [ <- / P ] Previous      [ -> / N ] Next      [ Q ] Quit\n";

        int key = _getch();
        if (key == 224 || key == 0) {
            key = _getch();
            if (key == 75) { if (cur->prev) cur = cur->prev; else note = "Already at the first order."; }   
            else if (key == 77) { if (cur->next) cur = cur->next; else note = "Already at the last order."; } 
        } else if (key == 'n' || key == 'N') {
            if (cur->next) cur = cur->next; else note = "Already at the last order.";
        } else if (key == 'p' || key == 'P') {
            if (cur->prev) cur = cur->prev; else note = "Already at the first order.";
        } else if (key == 'q' || key == 'Q' || key == 27) {
            setCursorVisible(true);
            return;
        }
    }
}

void clearHistory() {
    while (historyHead) {
        HistoryNode* t = historyHead;
        historyHead = historyHead->next;
        delete t;
    }
    historyTail = NULL;
    historyCount = 0;
}

void loadDemoData() {
    sectionHeading("LOAD DEMO DATA");
    runLoader("Preparing sample catalogue and customers", 1200, LOAD_PROGRESS);

    struct DemoItem {
        int id;
        const char* name;
        const char* category;
        double price;
        double rating;
        int stock;
    };
    DemoItem items[] = {
        { 101, "Wireless Mouse",      "Electronics", 1500, 4.5, 40 },
        { 102, "Mechanical Keyboard", "Electronics", 6500, 4.7, 25 },
        { 107, "Bluetooth Speaker",   "Electronics", 3800, 4.6, 35 },
        { 103, "Running Shoes",       "Fashion",     4800, 4.2, 30 },
        { 104, "Backpack",            "Accessories", 2500, 4.0, 50 },
        { 105, "Water Bottle",        "Home Living",  900, 3.9, 80 },
        { 106, "Desk Lamp",           "Home Living", 2200, 4.4, 20 },
        { 108, "Yoga Mat",            "Sports",      2000, 4.3, 45 },
        { 109, "Phone Case",          "Accessories",  700, 4.1, 90 },
        { 110, "Face Wash",           "Beauty",       450, 4.2, 60 },
        { 111, "Notebook Set",        "Books",        350, 4.5, 120 },
        { 112, "Olive Oil",           "Groceries",   1200, 4.6, 40 }
    };

    int addedProducts = 0;
    for (int i = 0; i < 12; i++) {
        if (productCount >= MAX_PRODUCTS) break;
        if (findProductIndex(items[i].id) != -1) continue;
        Product p;
        p.id = items[i].id;
        p.name = items[i].name;
        p.category = items[i].category;
        p.price = items[i].price;
        p.rating = items[i].rating;
        p.stock = items[i].stock;
        products[productCount++] = p;
        addedProducts++;
    }

    Customer demo[3];
    demo[0].id = 1; demo[0].name = "Ali Khan";   demo[0].phone = "03001234567";
    demo[1].id = 2; demo[1].name = "Sara Ahmed"; demo[1].phone = "03111234567";
    demo[2].id = 3; demo[2].name = "Usman Raza"; demo[2].phone = "03211234567";
    int addedCustomers = 0;
    for (int i = 0; i < 3; i++) {
        if (!searchCustomer(customerRoot, demo[i].id)) {
            customerRoot = insertCustomer(customerRoot, demo[i]);
            customerCount++;
            addedCustomers++;
        }
    }

    const char* rel[][2] = {
        { "Electronics", "Accessories" }, { "Electronics", "Home Living" },
        { "Fashion", "Accessories" },     { "Fashion", "Sports" },
        { "Home Living", "Sports" },      { "Beauty", "Accessories" }
    };
    for (int i = 0; i < 6; i++) {
        int a = findCategoryIndex(rel[i][0]);
        int b = findCategoryIndex(rel[i][1]);
        if (a != -1 && b != -1 && a != b) categoryGraph[a][b] = categoryGraph[b][a] = true;
    }

    showSuccess(numStr(addedProducts) + " product(s) and " + numStr(addedCustomers) +
                " customer(s) loaded. Existing records were kept.");
}

void pauseScreen() {
    cout << "\n";
    readRaw("Press Enter to return to the menu...");
}

void productMenu() {
    const string items[] = {
        "Add Product", "Modify Product", "Delete Product",
        "Display All Products", "View Product Details",
        "Load Demo Data", "Back to Main Menu"
    };
    while (true) {
        clearScreen();
        int c = arrowMenu("PRODUCT MANAGEMENT", items, 7);
        if (c == -1 || c == 6) return;
        clearScreen();
        if      (c == 0) addProduct();
        else if (c == 1) updateProduct();
        else if (c == 2) deleteProduct();
        else if (c == 3) displayProducts();
        else if (c == 4) viewProductAndRecord();
        else if (c == 5) loadDemoData();
        pauseScreen();
    }
}

void searchSortMenu() {
    const string items[] = {
        "Linear Search (by ID)", "Binary Search (by ID)",
        "Sort Products", "Back to Main Menu"
    };
    while (true) {
        clearScreen();
        int c = arrowMenu("SEARCH & SORT", items, 4);
        if (c == -1 || c == 3) return;
        clearScreen();
        if      (c == 0) linearSearchProduct();
        else if (c == 1) binarySearchProduct();
        else if (c == 2) sortProductsBy();
        pauseScreen();
    }
}

void cartMenu() {
    const string items[] = {
        "Add to Cart", "Remove from Cart", "View Cart",
        "Checkout", "Back to Main Menu"
    };
    while (true) {
        clearScreen();
        int c = arrowMenu("SHOPPING CART", items, 5);
        if (c == -1 || c == 4) return;
        clearScreen();
        if      (c == 0) addToCart();
        else if (c == 1) removeFromCart();
        else if (c == 2) viewCart();
        else if (c == 3) checkout();
        pauseScreen();
    }
}

void customerMenu() {
    const string items[] = {
        "Add Customer", "Search Customer", "Delete Customer",
        "Display All Customers", "Back to Main Menu"
    };
    while (true) {
        clearScreen();
        int c = arrowMenu("CUSTOMER MANAGEMENT", items, 5);
        if (c == -1 || c == 4) return;
        clearScreen();
        if      (c == 0) addCustomer();
        else if (c == 1) searchCustomerRecord();
        else if (c == 2) deleteCustomerRecord();
        else if (c == 3) displayAllCustomers();
        pauseScreen();
    }
}

void orderMenu() {
    const string items[] = {
        "Show Pending Orders", "Process Next Order",
        "Show Dispatch Queue", "Dispatch Next Order",
        "History (Oldest to Newest)", "History (Newest to Oldest)",
        "Navigate History (Next / Prev)", "Sales Graph (Bar Chart)", "Back to Main Menu"
    };
    while (true) {
        clearScreen();
        int c = arrowMenu("ORDER PROCESSING", items, 9);
        if (c == -1 || c == 8) return;
        clearScreen();
        if (c == 6) { navigateHistory(); continue; }
        if      (c == 0) showPendingOrders();
        else if (c == 1) processNextOrder();
        else if (c == 2) showDispatchQueue();
        else if (c == 3) dispatchNextOrder();
        else if (c == 4) showHistoryForward();
        else if (c == 5) showHistoryBackward();
        else if (c == 7) showSalesGraph();
        pauseScreen();
    }
}

void categoryMenu() {
    const string items[] = {
        "Browse Products by Category", "Category Catalogue",
        "Add Category Relationship", "Display Category Graph",
        "BFS Traversal", "DFS Traversal",
        "Recommend Related Products", "Back to Main Menu"
    };
    while (true) {
        clearScreen();
        int c = arrowMenu("CATEGORY MANAGEMENT", items, 8);
        if (c == -1 || c == 7) return;
        clearScreen();
        if      (c == 0) browseByCategory();
        else if (c == 1) showCategoryCatalogue();
        else if (c == 2) addCategoryRelation();
        else if (c == 3) displayCategoryGraph();
        else if (c == 4) bfsCategories();
        else if (c == 5) dfsCategories();
        else if (c == 6) recommendRelatedProducts();
        pauseScreen();
    }
}

void splashScreen() {
    clearScreen();
    setCursorVisible(false);

    cout << "\n";
    drawTitle("SMART E-COMMERCE & ORDER PROCESSING PLATFORM", C_GREEN);
    cout << "\n";
    typeText("      Data Structures Project  |  Manual Implementation\n", C_CYAN, 12);
    typeText("      DEVELOPED BY\n\n", C_GREEN, 20);

    const string members[] = { "Nayyab Ilyas", "Amaan Ali Zafar", "Dawood Shahid", "Syeda Ayesha" };
    for (int i = 0; i < 4; i++) {
        cout << "        ";
        typeText("> " + members[i] + "\n", C_GREEN, 18);
    }

    cout << "\n";
    progressBar("Starting platform", 900);
    cout << "\n";
    setColor(C_GREEN);
    cout << "        System ready. ";
    resetColor();
    cout << "Press any key to start...";
    cout.flush();
    _getch();
    clearScreen();
    setCursorVisible(true);
}

int main() {
    SetConsoleTitleA("Smart E-Commerce & Order Processing Platform");
    srand((unsigned)GetTickCount());   

    splashScreen();

    const string items[] = {
        "Product Management", "Search & Sort Products",
        "Shopping Cart", "Customer Management",
        "Order Processing", "Category Relationships",
        "Recently Viewed Products", "Exit"
    };

    while (true) {
        clearScreen();
        int c = arrowMenu("MAIN MENU", items, 8);
        clearScreen();

        if      (c == 0) productMenu();
        else if (c == 1) searchSortMenu();
        else if (c == 2) cartMenu();
        else if (c == 3) customerMenu();
        else if (c == 4) orderMenu();
        else if (c == 5) categoryMenu();
        else if (c == 6) { showRecentlyViewed(); pauseScreen(); }
        else {
            
            if (readYesNo("Exit the platform? (Y/N): ")) {
                clearCart();
                clearHistory();
                clearCustomers(customerRoot);
                customerRoot = NULL;
                cout << "\n";
                typeText("  Thank you for using the platform. Goodbye!\n\n", C_GREEN, 25);
                return 0;
            }
        }
    }
}
