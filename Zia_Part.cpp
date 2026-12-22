// ============================================================================
// ZIA PART - Zia ur Rehman (09-239261-028)
// Smart Campus Operations and Emergency Response Management System in C++
// Bahria University, Islamabad - BSEAS, H-11 Campus
// Course: Computer Programming Lab (CEL-120 / CSL-113) - Fall 2026
// Instructor: Engr. Umamah Binte Mussadaq
//
// THIS FILE IS ZIA'S HALF ONLY (for GitHub upload from Zia's account).
// Zia's work (per proposal, Section 10):
//   - Menu and input validation : showMenu(), getChoice(), readInt(),
//     readString(), readYesNo(), readDate()
//   - Request management        : addRequest(), displayAll(), viewRequest(),
//     updateRequest(), closeRequest(), closeRequestMenu(), deleteRequest(),
//     displayRecord() overloads
//   - File handling             : loadRequests(), saveRequests(),
//     loadStaff(), saveStaff(), saveAll(), splitLine()
//
// Taha's work is NOT in this file. It is in Taha_Part.cpp:
//   - Staff management : addStaff(), displayStaff(), assignStaff(), isAvailable()
//   - Search           : searchRequest()
//   - Priority logic   : calculatePriority()  (full table)
//   - Statistics       : countOpen() (recursive), buildMatrix(), printMatrix()
//   - Reports          : writeReport(), generateReport()
//
// The complete merged program is Smart_Campus_System.cpp (compile that one
// for the full system). This Zia_Part.cpp also compiles and runs on its own
// so Zia's half can be tested separately. The only placeholder here is
// calculatePriority() - marked clearly below - because addRequest() needs a
// priority value. The real priority table is Taha's work in Taha_Part.cpp.
//
// How to compile and run this half alone:
//   g++ -std=c++17 -Wall -o Zia_Part Zia_Part.cpp && ./Zia_Part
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

// --- Validated input (Zia's work) ---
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

// --- PLACEHOLDER (Taha's real logic is in Taha_Part.cpp) ---
// addRequest() needs a priority, so this simple placeholder lets Zia_Part
// run alone. The complete file uses Taha's full priority table.
int calculatePriority(const string& category, bool urgent) {
    (void)category;             // real table uses the category (Taha's part)
    return urgent ? 2 : 3;      // placeholder only - see Taha_Part.cpp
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
// ZIA'S WORK: display (overloaded displayRecord - Lab 6)
//   Date by value, Request/Staff by const reference (Lab 13)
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
// ZIA'S WORK: file handling (FR10, NFR2)
// Format: requests.txt -> id|category|description|priority|status|
//         requesterId|requesterName|contact|role|staffId|day|month|year
//         staff.txt    -> id|name|department|available(1/0)
// ---------------------------------------------------------------------------
void saveRequests() {
    ofstream out(REQ_FILE);
    if (!out) { cout << "Error: cannot open " << REQ_FILE << "\n"; return; }
    for (int i = 0; i < reqCount; i++) {
        Request& r = requests[i];
        out << r.id << '|' << r.category << '|' << r.description << '|'
            << r.priority << '|' << r.status << '|' << r.requester.id << '|'
            << r.requester.name << '|' << r.requester.contact << '|'
            << r.requester.role << '|' << r.staffId << '|'
            << r.dateReported.day << '|' << r.dateReported.month << '|'
            << r.dateReported.year << "\n";
    }
}

void saveStaff() {
    ofstream out(STAFF_FILE);
    if (!out) { cout << "Error: cannot open " << STAFF_FILE << "\n"; return; }
    for (int i = 0; i < staffCount; i++) {
        Staff& s = staffList[i];
        out << s.id << '|' << s.name << '|' << s.department << '|'
            << (s.available ? 1 : 0) << "\n";
    }
}

void saveAll() { saveRequests(); saveStaff(); }

void loadRequests() {
    ifstream in(REQ_FILE);
    if (!in) { ofstream create(REQ_FILE); return; }  // missing file -> empty
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> f = splitLine(line, '|');
        if (f.size() != 13) continue;               // skip malformed line
        try {
            Request r;
            r.id = stoi(f[0]);
            r.category = f[1];
            r.description = f[2];
            r.priority = stoi(f[3]);
            r.status = f[4];
            r.requester.id = stoi(f[5]);
            r.requester.name = f[6];
            r.requester.contact = f[7];
            r.requester.role = f[8];
            r.staffId = stoi(f[9]);
            r.dateReported.day = stoi(f[10]);
            r.dateReported.month = stoi(f[11]);
            r.dateReported.year = stoi(f[12]);
            if (r.priority < 1 || r.priority > 4) continue;
            if (categoryIndex(r.category) < 0 || statusIndex(r.status) < 0) continue;
            if (findRequest(r.id)) continue;        // skip duplicate IDs
            ensureReqCapacity();
            requests[reqCount++] = r;
        } catch (...) { continue; }                 // skip bad numbers
    }
}

void loadStaff() {
    ifstream in(STAFF_FILE);
    if (!in) { ofstream create(STAFF_FILE); return; }
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> f = splitLine(line, '|');
        if (f.size() != 4) continue;
        try {
            Staff s;
            s.id = stoi(f[0]);
            s.name = f[1];
            s.department = f[2];
            s.available = (stoi(f[3]) == 1);
            if (categoryIndex(s.department) < 0) continue;
            if (findStaff(s.id)) continue;
            ensureStaffCapacity();
            staffList[staffCount++] = s;
        } catch (...) { continue; }
    }
}

// ---------------------------------------------------------------------------
// ZIA'S WORK: request management (FR2, FR4, FR6, FR8)
// ---------------------------------------------------------------------------
void addRequest() {
    cout << "\n--- Add New Request ---\n";
    int id = readInt("Request ID (unique): ", 1, 999999);
    if (findRequest(id)) { cout << "Error: Request ID already exists.\n"; return; }

    cout << "Category:\n";
    for (int i = 0; i < 5; i++) cout << "  " << (i + 1) << ". " << CATEGORIES[i] << "\n";
    int cat = readInt("Choose category (1-5): ", 1, 5);

    string desc = readString("Description: ");
    bool urgent = readYesNo("Is this urgent? (Y/N): ");

    cout << "Requester details:\n";
    int pid = readInt("  Requester ID: ", 1, 999999);
    string pname = readString("  Requester name: ");
    string contact = readString("  Contact (phone/email): ");
    cout << "  Role:\n";
    for (int i = 0; i < 4; i++) cout << "    " << (i + 1) << ". " << ROLES[i] << "\n";
    int role = readInt("  Choose role (1-4): ", 1, 4);

    cout << "Date reported:\n";
    Date d = readDate();

    ensureReqCapacity();
    Request& r = requests[reqCount++];
    r.id = id;
    r.category = CATEGORIES[cat - 1];
    r.description = desc;
    r.priority = calculatePriority(r.category, urgent);
    r.status = "Pending";
    r.requester.id = pid;
    r.requester.name = pname;
    r.requester.contact = contact;
    r.requester.role = ROLES[role - 1];
    r.dateReported = d;
    r.staffId = 0;

    cout << "Request added successfully. Priority: "
         << r.priority << " - " << PRIORITIES[r.priority - 1] << "\n";
    saveAll();
}

void displayAll() {
    cout << "\n--- All Requests (" << reqCount << ") ---\n";
    if (reqCount == 0) { cout << "No requests found.\n"; pressEnter(); return; }
    printLine('-');
    cout << left << setw(8) << "ID" << setw(16) << "Category"
         << setw(10) << "Priority" << setw(14) << "Status"
         << setw(20) << "Requester" << "Date\n";
    printLine('-');
    for (int i = 0; i < reqCount; i++) {
        Request& r = requests[i];
        cout << left << setw(8) << r.id << setw(16) << r.category
             << setw(10) << PRIORITIES[r.priority - 1] << setw(14) << r.status
             << setw(20) << r.requester.name;
        displayRecord(r.dateReported);
        cout << "\n";
    }
    printLine('-');
    pressEnter();
}

void viewRequest() {
    cout << "\n--- View Request Details ---\n";
    if (reqCount == 0) { cout << "No requests found.\n"; pressEnter(); return; }
    int id = readInt("Enter Request ID: ", 1, 999999);
    Request* r = findRequest(id);
    if (!r) { cout << "Error: Request ID not found.\n"; pressEnter(); return; }
    printLine('-');
    displayRecord(*r);
    printLine('-');
    pressEnter();
}

void updateRequest() {
    cout << "\n--- Update Request ---\n";
    if (reqCount == 0) { cout << "No requests found.\n"; return; }
    int id = readInt("Enter Request ID: ", 1, 999999);
    Request* r = findRequest(id);
    if (!r) { cout << "Error: Request ID not found.\n"; return; }

    cout << "Update what?\n  1. Description\n  2. Status\n  3. Date\n  0. Cancel\n";
    int ch = readInt("Choose (0-3): ", 0, 3);
    if (ch == 0) return;

    if (ch == 1) {
        r->description = readString("New description: ");
    } else if (ch == 2) {
        cout << "Status:\n";
        for (int i = 0; i < 4; i++) cout << "  " << (i + 1) << ". " << STATUSES[i] << "\n";
        int st = readInt("Choose status (1-4): ", 1, 4);
        string old = r->status;
        r->status = STATUSES[st - 1];
        if (r->status == "Closed" && old != "Closed" && r->staffId != 0) {
            Staff* s = findStaff(r->staffId);       // closing frees the staff
            if (s) s->available = true;
        }
        if (r->status == "Assigned" && r->staffId == 0)
            cout << "Note: status is Assigned but no staff is linked yet. Use Assign Staff.\n";
    } else {
        cout << "New date reported:\n";
        r->dateReported = readDate();
    }
    cout << "Request updated successfully.\n";
    saveAll();
}

void closeRequest(Request& r) {     // pass by reference: changes the record
    r.status = "Closed";
    if (r.staffId != 0) {
        Staff* s = findStaff(r.staffId);
        if (s) s->available = true; // release the staff member (FR8)
    }
}

void closeRequestMenu() {
    cout << "\n--- Close Request ---\n";
    if (reqCount == 0) { cout << "No requests found.\n"; return; }
    int id = readInt("Enter Request ID: ", 1, 999999);
    Request* r = findRequest(id);
    if (!r) { cout << "Error: Request ID not found.\n"; return; }
    if (r->status == "Closed") { cout << "This request is already closed.\n"; return; }
    closeRequest(*r);
    cout << "Request " << id << " closed. Assigned staff (if any) released.\n";
    saveAll();
}

void deleteRequest() {
    cout << "\n--- Delete Request ---\n";
    if (reqCount == 0) { cout << "No requests found.\n"; return; }
    int id = readInt("Enter Request ID to delete: ", 1, 999999);
    int idx = -1;
    for (int i = 0; i < reqCount; i++) if (requests[i].id == id) idx = i;
    if (idx < 0) { cout << "Error: Request ID not found.\n"; return; }
    if (!readYesNo("Are you sure you want to delete this request? (Y/N): ")) return;
    if (requests[idx].staffId != 0) {               // free the staff first
        Staff* s = findStaff(requests[idx].staffId);
        if (s) s->available = true;
    }
    for (int i = idx; i < reqCount - 1; i++) requests[i] = requests[i + 1];
    reqCount--;
    cout << "Request deleted successfully.\n";
    saveAll();
}

// ---------------------------------------------------------------------------
// ZIA'S WORK: menu (FR1) - Zia_Part menu (complete file has the full menu)
// ---------------------------------------------------------------------------
void showMenu() {
    cout << "\n";
    printLine('=');
    cout << "  ZIA PART - Request, Menu & File Handling (standalone test)\n";
    cout << "  (Full system with staff/search/report: Smart_Campus_System.cpp)\n";
    printLine('=');
    cout << "  1. Add New Request\n";
    cout << "  2. Display All Requests\n";
    cout << "  3. View Request Details\n";
    cout << "  4. Update Request\n";
    cout << "  5. Close Request\n";
    cout << "  6. Delete Request\n";
    cout << "  0. Exit\n";
    printLine('-');
}

int getChoice() { return readInt("Enter your choice (0-6): ", 0, 6); }

// ---------------------------------------------------------------------------
// Main workflow for Zia's half (same pattern as the complete file)
// ---------------------------------------------------------------------------
int main() {
    loadStaff();
    loadDefaultStaff();
    loadRequests();
    cout << "Loaded " << reqCount << " request(s) and " << staffCount << " staff record(s).\n";
    cout << "Note: priority here uses a placeholder. Real priority logic is Taha's part.\n";

    int choice;
    do {
        showMenu();
        choice = getChoice();
        switch (choice) {
            case 1: addRequest();       break;
            case 2: displayAll();       break;
            case 3: viewRequest();      break;
            case 4: updateRequest();    break;
            case 5: closeRequestMenu(); break;
            case 6: deleteRequest();    break;
            case 0: break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);

    saveAll();                        // write to files before exit
    delete[] requests;                // release dynamic memory (NFR5)
    delete[] staffList;
    cout << "\nAll data saved. Goodbye!\n";
    return 0;
}
