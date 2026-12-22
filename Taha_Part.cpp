// ============================================================================
// TAHA PART - Taha Riaz (09-239261-032)
// Smart Campus Operations and Emergency Response Management System in C++
// Bahria University, Islamabad - BSEAS, H-11 Campus
// Course: Computer Programming Lab (CEL-120 / CSL-113) - Fall 2026
// Instructor: Engr. Umamah Binte Mussadaq
//
// THIS FILE IS TAHA'S HALF ONLY (for GitHub upload from Taha's account).
// Taha's work (per proposal, Section 10):
//   - Staff management   : addStaff(), displayStaff(), assignStaff(),
//     isAvailable()
//   - Search             : searchRequest() (by ID, category, status, name)
//   - Priority logic     : calculatePriority(category, urgent) - full table
//   - Statistics         : countOpen() (recursive), buildMatrix(),
//     printMatrix() - 2D array stats[5][4]
//   - Reports            : writeReport(), generateReport()
//
// Zia's work is NOT in this file. It is in Zia_Part.cpp:
//   - Menu and input validation : showMenu(), getChoice(), readInt(),
//     readString(), readYesNo(), readDate()
//   - Request management        : addRequest(), displayAll(), viewRequest(),
//     updateRequest(), closeRequest(), deleteRequest(), displayRecord()
//   - File handling             : loadRequests(), saveRequests(),
//     loadStaff(), saveStaff(), saveAll()
//
// The complete merged program is Smart_Campus_System.cpp (compile that one
// for the full system). This Taha_Part.cpp also compiles and runs on its own
// so Taha's half can be tested separately. Two small stand-ins are marked
// clearly below: file save/load (Zia's part, disabled here) and sample test
// data in main() (so search/report can be demonstrated without addRequest).
//
// How to compile and run this half alone:
//   g++ -std=c++17 -Wall -o Taha_Part Taha_Part.cpp && ./Taha_Part
// ============================================================================

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <iomanip>
#include <cctype>

using namespace std;

// ---------------------------------------------------------------------------
// Shared foundation (same in Zia_Part, Taha_Part and the complete file):
// structures, global collections, small helpers, validated input,
// dynamic memory and pointer search. This is common ground both halves
// need in order to compile - it is not counted as either member's "half".
// ---------------------------------------------------------------------------
struct Date {
    int day, month, year;
};

struct Person {                 // nested inside Request
    int id;
    string name;
    string contact;
    string role;                // Student / Teacher / Staff / Other
};

struct Staff {
    int id;
    string name;
    string department;          // category this staff member handles
    bool available;
};

struct Request {
    int id;
    string category;            // Maintenance / Security / Medical / Fire / IT
    string description;
    int priority;               // 1 Critical, 2 High, 3 Medium, 4 Low
    string status;              // Pending / Assigned / In Progress / Closed
    Person requester;           // nested structure
    Date dateReported;          // nested structure
    int staffId;                // 0 = not assigned
};

const string CATEGORIES[5] = {"Maintenance", "Security", "Medical", "Fire", "IT/Equipment"};
const string STATUSES[4]   = {"Pending", "Assigned", "In Progress", "Closed"};
const string PRIORITIES[4] = {"Critical", "High", "Medium", "Low"};
const string ROLES[4]      = {"Student", "Teacher", "Staff", "Other"};

const string REQ_FILE = "requests.txt";
const string STAFF_FILE = "staff.txt";
const string REPORT_FILE = "report.txt";

Request* requests = nullptr;    // dynamically allocated array
int reqCount = 0, reqCap = 0;
Staff* staffList = nullptr;     // dynamically allocated array
int staffCount = 0, staffCap = 0;

void printLine(char c = '=', int n = 62) {
    for (int i = 0; i < n; i++) cout << c;
    cout << "\n";
}

string toLowerStr(string s) {   // for case-insensitive search
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

int categoryIndex(const string& cat) {  // 0..4, or -1 if unknown
    for (int i = 0; i < 5; i++) if (CATEGORIES[i] == cat) return i;
    return -1;
}

int statusIndex(const string& st) {     // 0..3, or -1 if unknown
    for (int i = 0; i < 4; i++) if (STATUSES[i] == st) return i;
    return -1;
}

vector<string> splitLine(const string& line, char delim) {
    vector<string> parts;
    stringstream ss(line);
    string part;
    while (getline(ss, part, delim)) parts.push_back(part);
    return parts;
}

void pressEnter() {
    cout << "\nPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
}

// --- Validated input (shared foundation; Zia's own work in Zia_Part.cpp) ---
int readInt(const string& prompt, int minVal, int maxVal) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= minVal && v <= maxVal) {
            cin.ignore(1000, '\n');
            return v;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  Invalid input. Enter a number between " << minVal
             << " and " << maxVal << ".\n";
    }
}

string readString(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        bool empty = true;
        for (size_t i = 0; i < s.size(); i++)
            if (!isspace((unsigned char)s[i])) empty = false;
        if (!empty) return s;
        cout << "  Input cannot be empty. Try again.\n";
    }
}

bool readYesNo(const string& prompt) {
    while (true) {
        cout << prompt;
        char c;
        cin >> c;
        cin.ignore(1000, '\n');
        if (c == 'y' || c == 'Y') return true;
        if (c == 'n' || c == 'N') return false;
        cout << "  Please enter Y or N.\n";
    }
}

bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0); }

int daysInMonth(int m, int y) {
    int d[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m - 1];
}

Date readDate() {               // validated date, passed/returned by value
    Date d;
    while (true) {
        d.day   = readInt("  Day (1-31): ", 1, 31);
        d.month = readInt("  Month (1-12): ", 1, 12);
        d.year  = readInt("  Year (1900-2100): ", 1900, 2100);
        if (d.day <= daysInMonth(d.month, d.year)) return d;
        cout << "  Invalid date for that month/year. Enter again.\n";
    }
}

// --- Dynamic memory + pointer search (shared foundation) ---
void ensureReqCapacity() {
    if (reqCount < reqCap) return;
    int newCap = (reqCap == 0) ? 10 : reqCap * 2;
    Request* bigger = new Request[newCap];
    for (int i = 0; i < reqCount; i++) bigger[i] = requests[i];
    delete[] requests;
    requests = bigger;
    reqCap = newCap;
}

void ensureStaffCapacity() {
    if (staffCount < staffCap) return;
    int newCap = (staffCap == 0) ? 10 : staffCap * 2;
    Staff* bigger = new Staff[newCap];
    for (int i = 0; i < staffCount; i++) bigger[i] = staffList[i];
    delete[] staffList;
    staffList = bigger;
    staffCap = newCap;
}

Request* findRequest(int id) {
    for (int i = 0; i < reqCount; i++)
        if (requests[i].id == id) return &requests[i];
    return nullptr;
}

Staff* findStaff(int id) {
    for (int i = 0; i < staffCount; i++)
        if (staffList[i].id == id) return &staffList[i];
    return nullptr;
}

// ---------------------------------------------------------------------------
// Shared initial staff data: 3 default members for every category (IDs 101-115).
// Saved records with the same ID are kept, so their Available/Busy status is
// preserved. Additional staff can always be added through Add Staff Member.
// ---------------------------------------------------------------------------
void loadDefaultStaff() {
    const Staff defaults[] = {
        {101, "Ali Raza", "Maintenance", true},
        {102, "Bilal Ahmed", "Maintenance", true},
        {103, "Usman Tariq", "Maintenance", true},
        {104, "Ahmed Khan", "Security", true},
        {105, "Fatima Khan", "Security", true},
        {106, "Zainab Ali", "Security", true},
        {107, "Ayesha Khan", "Medical", true},
        {108, "Muhammad Imran", "Medical", true},
        {109, "Hina Shah", "Medical", true},
        {110, "Ahmed Raza", "Fire", true},
        {111, "Fatima Noor", "Fire", true},
        {112, "Usman Ghani", "Fire", true},
        {113, "Ali Hassan", "IT/Equipment", true},
        {114, "Sarah Khan", "IT/Equipment", true},
        {115, "Daniyal Riaz", "IT/Equipment", true}
    };
    for (size_t i = 0; i < sizeof(defaults) / sizeof(defaults[0]); i++) {
        if (!findStaff(defaults[i].id)) {
            ensureStaffCapacity();
            staffList[staffCount++] = defaults[i];
        }
    }
}

// ---------------------------------------------------------------------------
// Display (shared presentation so Taha's search/staff screens can print).
// Original owner: Zia (request management). Duplicated here only so this
// half can run alone - see Zia_Part.cpp for the original.
// ---------------------------------------------------------------------------
void displayRecord(Date d) {    // pass by value (small, read-only copy)
    cout << d.day << "/" << d.month << "/" << d.year;
}

void displayRecord(const Staff& s) {    // const reference, no copying
    cout << left << setw(6) << s.id << setw(22) << s.name
         << setw(16) << s.department
         << (s.available ? "Available" : "Busy") << "\n";
}

void displayRecord(const Request& r) {  // const reference, no copying
    cout << "  Request ID   : " << r.id << "\n";
    cout << "  Category     : " << r.category << "\n";
    cout << "  Description  : " << r.description << "\n";
    cout << "  Priority     : " << r.priority << " - " << PRIORITIES[r.priority - 1] << "\n";
    cout << "  Status       : " << r.status << "\n";
    cout << "  Requester    : " << r.requester.name << " (ID " << r.requester.id
         << ", " << r.requester.role << ", " << r.requester.contact << ")\n";
    cout << "  Date         : ";
    displayRecord(r.dateReported);
    cout << "\n";
    if (r.staffId == 0) {
        cout << "  Assigned To  : Not assigned\n";
    } else {
        Staff* s = findStaff(r.staffId);
        cout << "  Assigned To  : " << (s ? s->name : "Unknown") << " (ID " << r.staffId << ")\n";
    }
}

// ---------------------------------------------------------------------------
// STAND-INS for Zia's file handling (disabled in this standalone half).
// In the complete file these are Zia's real load/save functions.
// Here they do nothing so Taha's half can be tested without Zia's code.
// ---------------------------------------------------------------------------
void saveRequests() { /* Zia's part - see Zia_Part.cpp */ }
void saveStaff()    { /* Zia's part - see Zia_Part.cpp */ }
void saveAll()      { /* Zia's part - see Zia_Part.cpp */ }
void loadRequests() { /* Zia's part - see Zia_Part.cpp */ }
void loadStaff()    { /* Zia's part - see Zia_Part.cpp */ }

// ---------------------------------------------------------------------------
// TAHA'S WORK: priority logic (FR3)
//   Fire / Medical : urgent -> Critical(1), else High(2)
//   Security       : urgent -> High(2),     else Medium(3)
//   Maintenance/IT : urgent -> Medium(3),   else Low(4)
// ---------------------------------------------------------------------------
int calculatePriority(const string& category, bool urgent) {
    if (category == "Fire" || category == "Medical")
        return urgent ? 1 : 2;
    if (category == "Security")
        return urgent ? 2 : 3;
    return urgent ? 3 : 4;      // Maintenance, IT/Equipment
}

bool isAvailable(const Staff& s) { return s.available; }  // const reference

// ---------------------------------------------------------------------------
// TAHA'S WORK: search (FR5) - by ID, category, status, requester name
// ---------------------------------------------------------------------------
void searchRequest() {
    cout << "\n--- Search Requests ---\n";
    if (reqCount == 0) { cout << "No requests found.\n"; pressEnter(); return; }
    cout << "Search by:\n  1. Request ID\n  2. Category\n  3. Status\n  4. Requester name\n  0. Back\n";
    int ch = readInt("Choose (0-4): ", 0, 4);
    if (ch == 0) return;

    int found = 0;
    if (ch == 1) {
        int id = readInt("Enter Request ID: ", 1, 999999);
        Request* r = findRequest(id);
        if (r) { displayRecord(*r); found = 1; }
    } else if (ch == 2) {
        cout << "Category:\n";
        for (int i = 0; i < 5; i++) cout << "  " << (i + 1) << ". " << CATEGORIES[i] << "\n";
        string cat = CATEGORIES[readInt("Choose category (1-5): ", 1, 5) - 1];
        for (int i = 0; i < reqCount; i++)
            if (requests[i].category == cat) { displayRecord(requests[i]); cout << "---\n"; found++; }
    } else if (ch == 3) {
        cout << "Status:\n";
        for (int i = 0; i < 4; i++) cout << "  " << (i + 1) << ". " << STATUSES[i] << "\n";
        string st = STATUSES[readInt("Choose status (1-4): ", 1, 4) - 1];
        for (int i = 0; i < reqCount; i++)
            if (requests[i].status == st) { displayRecord(requests[i]); cout << "---\n"; found++; }
    } else {
        string key = toLowerStr(readString("Enter requester name (part of name is enough): "));
        for (int i = 0; i < reqCount; i++)
            if (toLowerStr(requests[i].requester.name).find(key) != string::npos) {
                displayRecord(requests[i]); cout << "---\n"; found++;
            }
    }
    if (found == 0) cout << "No matching request found.\n";
    else cout << found << " matching request(s) found.\n";
    pressEnter();
}

// ---------------------------------------------------------------------------
// TAHA'S WORK: staff management (FR7)
// ---------------------------------------------------------------------------
void addStaff() {
    cout << "\n--- Add Staff Member ---\n";
    int id = readInt("Staff ID (unique): ", 1, 999999);
    if (findStaff(id)) { cout << "Error: Staff ID already exists.\n"; return; }
    string name = readString("Staff name: ");
    cout << "Department (category handled):\n";
    for (int i = 0; i < 5; i++) cout << "  " << (i + 1) << ". " << CATEGORIES[i] << "\n";
    int dep = readInt("Choose department (1-5): ", 1, 5);

    ensureStaffCapacity();
    Staff& s = staffList[staffCount++];
    s.id = id;
    s.name = name;
    s.department = CATEGORIES[dep - 1];
    s.available = true;
    cout << "Staff member added successfully.\n";
    saveAll();
}

void displayStaff() {
    cout << "\n--- All Staff (" << staffCount << ") ---\n";
    if (staffCount == 0) { cout << "No staff records found.\n"; pressEnter(); return; }
    printLine('-');
    cout << left << setw(6) << "ID" << setw(22) << "Name"
         << setw(16) << "Department" << "Status\n";
    printLine('-');
    for (int i = 0; i < staffCount; i++) displayRecord(staffList[i]);
    printLine('-');
    pressEnter();
}

void assignStaff() {
    cout << "\n--- Assign Staff to Request ---\n";
    if (reqCount == 0) { cout << "No requests found.\n"; return; }
    if (staffCount == 0) { cout << "No staff records. Add staff first.\n"; return; }

    int rid = readInt("Enter Request ID: ", 1, 999999);
    Request* r = findRequest(rid);
    if (!r) { cout << "Error: Request ID not found.\n"; return; }
    if (r->status == "Closed") { cout << "Error: request is already closed.\n"; return; }

    cout << "Available staff:\n";
    bool any = false;
    for (int i = 0; i < staffCount; i++)
        if (isAvailable(staffList[i])) { displayRecord(staffList[i]); any = true; }
    if (!any) { cout << "No staff member is currently available.\n"; return; }

    int sid = readInt("Enter Staff ID to assign: ", 1, 999999);
    Staff* s = findStaff(sid);
    if (!s) { cout << "Error: Staff ID not found.\n"; return; }
    if (!isAvailable(*s)) { cout << "Error: this staff member is busy.\n"; return; }

    if (s->department != r->category)
        cout << "Warning: staff department (" << s->department
             << ") differs from request category (" << r->category << ").\n";

    if (r->staffId != 0) {                          // free previous staff
        Staff* old = findStaff(r->staffId);
        if (old) old->available = true;
    }
    r->staffId = s->id;
    s->available = false;
    if (r->status == "Pending") r->status = "Assigned";
    cout << s->name << " assigned to request " << rid << ".\n";
    saveAll();
}

// ---------------------------------------------------------------------------
// TAHA'S WORK: statistics & reports (FR9) - recursion + 2D matrix
// ---------------------------------------------------------------------------
int countOpen(int idx) {            // recursive: counts non-closed requests
    if (idx >= reqCount) return 0;
    int here = (requests[idx].status != "Closed") ? 1 : 0;
    return here + countOpen(idx + 1);
}

void buildMatrix(int stats[5][4]) { // nested loops fill the 2D array
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 4; j++) stats[i][j] = 0;
    for (int k = 0; k < reqCount; k++) {
        int ci = categoryIndex(requests[k].category);
        int si = statusIndex(requests[k].status);
        if (ci >= 0 && si >= 0) stats[ci][si]++;
    }
}

void printMatrix(int stats[5][4]) {
    cout << left << setw(16) << "Category";
    for (int j = 0; j < 4; j++) cout << setw(13) << STATUSES[j];
    cout << setw(8) << "Total" << "\n";
    printLine('-');
    for (int i = 0; i < 5; i++) {
        cout << left << setw(16) << CATEGORIES[i];
        int rowTotal = 0;
        for (int j = 0; j < 4; j++) { cout << setw(13) << stats[i][j]; rowTotal += stats[i][j]; }
        cout << setw(8) << rowTotal << "\n";
    }
}

void writeReport(ostream& out) {    // same report to screen and to file
    int stats[5][4];
    buildMatrix(stats);
    int byPriority[4] = {0, 0, 0, 0};
    for (int i = 0; i < reqCount; i++) byPriority[requests[i].priority - 1]++;

    int closed = 0;
    for (int i = 0; i < reqCount; i++) if (requests[i].status == "Closed") closed++;
    double percent = (reqCount == 0) ? 0.0 : (closed * 100.0 / reqCount);

    out << "Smart Campus Operations - Summary Report\n";
    printLine('=', 62);
    out << "Total requests : " << reqCount << "\n";
    out << "Open requests  : " << countOpen(0) << " (recursive count)\n";
    out << "Closed         : " << closed << "\n";
    out << "Resolution     : " << fixed << setprecision(1) << percent << "%\n\n";

    out << "Counts by priority:\n";
    for (int i = 0; i < 4; i++) out << "  " << PRIORITIES[i] << ": " << byPriority[i] << "\n";

    out << "\nCategory-by-status matrix:\n";
    // print the matrix into the chosen stream
    out << left << setw(16) << "Category";
    for (int j = 0; j < 4; j++) out << setw(13) << STATUSES[j];
    out << setw(8) << "Total" << "\n";
    for (int i = 0; i < 5; i++) {
        out << left << setw(16) << CATEGORIES[i];
        int rowTotal = 0;
        for (int j = 0; j < 4; j++) { out << setw(13) << stats[i][j]; rowTotal += stats[i][j]; }
        out << setw(8) << rowTotal << "\n";
    }
    out << "\nStaff members: " << staffCount << "\n";
}

void generateReport() {
    cout << "\n--- Summary Report ---\n";
    writeReport(cout);
    ofstream f(REPORT_FILE);
    if (f) writeReport(f);
    cout << "Report saved to " << REPORT_FILE << "\n";
    pressEnter();
}

void priorityDemo() {   // small demo so Taha's priority logic can be tested alone
    cout << "\n--- Priority Demo (Taha's calculatePriority) ---\n";
    cout << left << setw(16) << "Category" << setw(12) << "Urgent=Yes" << "Urgent=No\n";
    printLine('-');
    for (int i = 0; i < 5; i++) {
        int a = calculatePriority(CATEGORIES[i], true);
        int b = calculatePriority(CATEGORIES[i], false);
        cout << left << setw(16) << CATEGORIES[i]
             << setw(12) << (to_string(a) + " " + PRIORITIES[a - 1])
             << b << " " << PRIORITIES[b - 1] << "\n";
    }
    pressEnter();
}

// ---------------------------------------------------------------------------
// Menu for Taha's half (complete file has the full 1-11 menu)
// ---------------------------------------------------------------------------
void showMenu() {
    cout << "\n";
    printLine('=');
    cout << "  TAHA PART - Staff, Search, Priority & Reports (standalone test)\n";
    cout << "  (Full system with requests/menu/files: Smart_Campus_System.cpp)\n";
    printLine('=');
    cout << "  1. Add Staff Member\n";
    cout << "  2. Display All Staff\n";
    cout << "  3. Assign Staff to Request\n";
    cout << "  4. Search Requests\n";
    cout << "  5. Generate Summary Report\n";
    cout << "  6. Priority Demo\n";
    cout << "  0. Exit\n";
    printLine('-');
}

int getChoice() { return readInt("Enter your choice (0-6): ", 0, 6); }

// Sample test data ONLY for standalone testing of Taha's half.
// In the complete file, requests come from Zia's addRequest(); default
// staff are loaded by shared initialization and addStaff() adds more.
void loadSampleDataForTest() {
    ensureReqCapacity();
    Request r1; r1.id = 1001; r1.category = "Fire"; r1.description = "Smoke in Lab 3";
    r1.priority = calculatePriority("Fire", true); r1.status = "Pending";
    r1.requester = {201, "Ali Khan", "0300-1234567", "Student"};
    r1.dateReported = {12, 10, 2026}; r1.staffId = 0;
    requests[reqCount++] = r1;

    ensureReqCapacity();
    Request r2; r2.id = 1002; r2.category = "Maintenance"; r2.description = "Projector not working";
    r2.priority = calculatePriority("Maintenance", false); r2.status = "Pending";
    r2.requester = {202, "Sara Ahmed", "sara@campus.edu", "Teacher"};
    r2.dateReported = {28, 2, 2026}; r2.staffId = 0;
    requests[reqCount++] = r2;

    ensureReqCapacity();
    Request r3; r3.id = 1003; r3.category = "Medical"; r3.description = "Student feeling dizzy";
    r3.priority = calculatePriority("Medical", true); r3.status = "Assigned";
    r3.requester = {203, "Bilal Hussain", "0321-7654321", "Student"};
    r3.dateReported = {5, 11, 2026}; r3.staffId = 107;
    requests[reqCount++] = r3;
    Staff* medicalStaff = findStaff(107);
    if (medicalStaff) medicalStaff->available = false;  // default medical staff busy with 1003
}

// ---------------------------------------------------------------------------
// Main workflow for Taha's half (same pattern as the complete file)
// ---------------------------------------------------------------------------
int main() {
    loadStaff();      // stand-in (Zia's part) - does nothing here
    loadDefaultStaff(); // shared defaults: 3 staff per category
    loadRequests();   // stand-in (Zia's part) - does nothing here
    loadSampleDataForTest();
    cout << "Loaded sample test data: " << reqCount << " request(s), "
         << staffCount << " staff record(s).\n";
    cout << "Note: file saving is Zia's part (disabled here). Full system: complete file.\n";

    int choice;
    do {
        showMenu();
        choice = getChoice();
        switch (choice) {
            case 1: addStaff();       break;
            case 2: displayStaff();   break;
            case 3: assignStaff();    break;
            case 4: searchRequest();  break;
            case 5: generateReport(); break;
            case 6: priorityDemo();   break;
            case 0: break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);

    saveAll();                        // stand-in (Zia's part)
    delete[] requests;                // release dynamic memory (NFR5)
    delete[] staffList;
    cout << "\nGoodbye!\n";
    return 0;
}
