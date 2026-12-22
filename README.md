# Smart Campus Operations and Emergency Response Management System in C++

**Bahria University, Islamabad — Bahria School of Engineering and Applied Sciences (BSEAS), H-11 Campus**
**Course:** Computer Programming Lab (CEL-120 / CSL-113) — Fall 2026
**Instructor:** Engr. Umamah Binte Mussadaq
**Program:** BS RIS, 2nd Semester, Section A

**Group Members:**

| # | Name | Enrollment |
|---|------|------------|
| 1 | Zia ur Rehman | 09-239261-028 |
| 2 | Taha Riaz | 09-239261-032 |

---

## 1. What this project does

A university campus receives many day-to-day problems: a broken projector, a water leakage, a network fault, a security concern, or a medical/fire emergency. This program is a single menu-driven C++ system for all of them. It receives reports, assigns priority automatically, manages staff, tracks every request from reporting to closure, and produces summary reports. All records are saved to files, so data is preserved between program runs.

## 2. Files in this package (half-half division for GitHub)

| File | Owner | What is inside |
|------|-------|----------------|
| `Smart_Campus_System.cpp` | **Both (merged)** | **Complete code file** — compile and run this one for the full system. |
| `Zia_Part.cpp` | **Zia ur Rehman only** | Zia's half: menu + input validation, request management, file handling. Upload this from Zia's GitHub account. |
| `Taha_Part.cpp` | **Taha Riaz only** | Taha's half: staff management, search, priority logic, statistics, reports. Upload this from Taha's GitHub account. |
| `README.md` | Both | This file. |

> **Important:** The two part files are **not** copies of the complete file. Each contains only that member's work, so each member can upload his own part from his own GitHub account. The complete file is the merged version of both halves and is the only file needed to run the full system. Each part file also compiles and runs on its own (with its own small menu) so each half can be tested separately — see Section 5.

**Files created at run time** (in the same folder as the program, created automatically):

| File | Content |
|------|---------|
| `requests.txt` | One request per line, fields separated by `\|` |
| `staff.txt` | One staff member per line, fields separated by `\|` |
| `report.txt` | Last generated summary report (overwritten each time) |

### Default staff (new)

At start-up, `loadDefaultStaff()` adds any missing default staff records. **Every category has 3 default members — 15 staff in total:**

| Category | Default staff (ID — name) |
|----------|---------------------------|
| Maintenance | 101 — Ali Raza; 102 — Bilal Ahmed; 103 — Usman Tariq |
| Security | 104 — Ahmed Khan; 105 — Fatima Khan; 106 — Zainab Ali |
| Medical | 107 — Ayesha Khan; 108 — Muhammad Imran; 109 — Hina Shah |
| Fire | 110 — Ahmed Raza; 111 — Fatima Noor; 112 — Usman Ghani |
| IT/Equipment | 113 — Ali Hassan; 114 — Sarah Khan; 115 — Daniyal Riaz |

Saved staff records are preserved: if an ID already exists, its record and Available/Busy status are **not overwritten**. Use menu **6 → Add Staff Member** to add additional staff, for example ID `116`.

## 3. Division of work (proposal, Section 10)

**Zia ur Rehman — menu, input validation, request management, file handling:**

- `showMenu()`, `getChoice()`, `readInt()`, `readString()`, `readYesNo()`, `readDate()`
- `addRequest()`, `displayAll()`, `viewRequest()`, `updateRequest()`, `closeRequest()`, `deleteRequest()`, `displayRecord()` (overloaded)
- `loadRequests()`, `saveRequests()`, `loadStaff()`, `saveStaff()`, `saveAll()`

**Taha Riaz — staff management, search, priority logic, statistics, reports:**

- `addStaff()`, `displayStaff()`, `assignStaff()`, `isAvailable()`
- `searchRequest()` (by ID, category, status, requester name)
- `calculatePriority()` (full priority table)
- `countOpen()` (recursive), `buildMatrix()`, `printMatrix()` (2D array `stats[5][4]`)
- `writeReport()`, `generateReport()`

**Both:** testing and documentation (shared equally).

**Shared foundation** (structs, global collections, small helpers, dynamic memory, pointer search, and the shared `loadDefaultStaff()` initial data) is the same in all three `.cpp` files so each half can compile alone. It is common ground, not counted as either member's half.

**Exact matching rule:** apart from each part file's standalone `showMenu()`/`getChoice()`/`main()` test harness and the clearly marked stand-ins, every function belonging to a member is copied verbatim into `Smart_Campus_System.cpp`. Zia's request/file functions match `Zia_Part.cpp` exactly, and Taha's staff/search/priority/statistics/report functions match `Taha_Part.cpp` exactly. The complete file's merged menu is intentionally different because it contains both members' options.

Two small stand-ins are clearly marked in the part files: a priority *placeholder* in `Zia_Part.cpp` (real table is Taha's) and disabled file saving + sample test data in `Taha_Part.cpp` (file handling is Zia's). Neither stand-in is part of the complete program.

## 4. GitHub workflow (each uploads his own half)

1. Create **one** main repository for the project. Add the instructor and both members as collaborators.
2. **Zia** uploads `Zia_Part.cpp` from **his own GitHub account** (own branch, e.g. `zia-part`, with regular commits).
3. **Taha** uploads `Taha_Part.cpp` from **his own GitHub account** (own branch, e.g. `Taha-part`, with regular commits).
4. Record tasks as GitHub Issues and assign them to Zia / Taha.
5. Merge both branches into `main`, where `Smart_Campus_System.cpp` (the merged complete file) lives. Test the merged file after merging.
6. Keep the repository URL in the final report.

## 5. How to compile and run

### Complete system (use this for the final demo)

```bash
g++ -std=c++17 -Wall -o Smart_Campus_System Smart_Campus_System.cpp
./Smart_Campus_System
```

Windows: run `Smart_Campus_System.exe`.

### Each half alone (for separate testing / viva)

```bash
g++ -std=c++17 -Wall -o Zia_Part Zia_Part.cpp && ./Zia_Part
g++ -std=c++17 -Wall -o Taha_Part Taha_Part.cpp && ./Taha_Part
```

- `Zia_Part` menu: Add / Display / View / Update / Close / Delete requests + Exit.
- `Taha_Part` menu: Add / Display / Assign staff, Search, Report, Priority Demo + Exit. It loads the 15 default staff and sample test data so search/report can be demonstrated without Zia's `addRequest()`.

> No external libraries are needed. The program compiles with any standard C++ compiler (NFR7). In Code::Blocks / Dev-C++ / VS Code, add the `.cpp` file, Build (F9), Run (F10), and run from the same folder so data files are created there.

## 6. Menu guide (complete file)

| Choice | What it does |
|--------|--------------|
| 1 | Add New Request — unique ID, category, description, urgency, requester details, date. Priority is assigned automatically. |
| 2 | Display All Requests — table of every request. |
| 3 | View Request Details — full details of one request by ID. |
| 4 | Search Requests — by ID, category, status, or requester name (partial name works, case-insensitive). |
| 5 | Update Request — change description, status, or date. Setting status to Closed also frees the assigned staff member. |
| 6 | Add Staff Member — unique ID, name, department (category handled). Default staff are already present; this option adds more. |
| 7 | Display All Staff — with Available/Busy status. |
| 8 | Assign Staff to Request — only available staff can be assigned; warns if the department differs from the request category. |
| 9 | Close Request — marks the request Closed and releases the assigned staff member. |
| 10 | Generate Summary Report — counts by category/status/priority, category-by-status matrix, resolution percentage; shown on screen and saved to `report.txt`. |
| 11 | Delete Request — removes a request (with confirmation) and frees its staff member if any. |
| 0 | Exit — saves all data and releases memory. |

Data is also saved **after every change**, not only on exit (FR10).

## 7. Priority rules (automatic, Taha's logic)

| Category | Urgent = Yes | Urgent = No |
|----------|--------------|-------------|
| Fire | 1 — Critical | 2 — High |
| Medical | 1 — Critical | 2 — High |
| Security | 2 — High | 3 — Medium |
| Maintenance | 3 — Medium | 4 — Low |
| IT/Equipment | 3 — Medium | 4 — Low |

## 8. File format

`requests.txt` — `id|category|description|priority|status|requesterId|requesterName|contact|role|staffId|day|month|year`

Example (same format as the proposal):

```text
1001|Fire|Smoke in Lab 3|1|Assigned|201|Ali Khan|0300-1234567|Student|110|12|10|2026
```

`staff.txt` — `id|name|department|available` (available is `1` or `0`)

```text
110|Ahmed Raza|Fire|1
```

If a data file is missing or empty, the program handles it safely (NFR2) and loads any missing default staff. Malformed lines are skipped without crashing.

## 9. Requirements coverage

| ID | How it is satisfied |
|----|---------------------|
| FR1 | Validated main menu (`getChoice()`), repeated with `do-while` until Exit. |
| FR2 | `addRequest()` — unique ID check, category, description, requester, date. |
| FR3 | `calculatePriority(category, urgent)` — automatic priority. |
| FR4 | `displayAll()` and `viewRequest()` with overloaded `displayRecord()`. |
| FR5 | `searchRequest()` — by ID, category, status, requester name. |
| FR6 | `updateRequest()` — description, status, date. |
| FR7 | `addStaff()`, `assignStaff()`, `isAvailable()` — available staff only. |
| FR8 | `closeRequest()` — closes and releases the staff member. |
| FR9 | `generateReport()` — counts by category/status/priority, matrix, resolution %. |
| FR10 | `loadRequests()/loadStaff()` at start-up, `loadDefaultStaff()` for missing defaults; `saveAll()` after every change and on exit. |
| NFR1–NFR7 | Validated input everywhere; missing-file handling; one-job functions; comments + this README; `delete[]` before exit; clear prompts/tables; standard C++ only. |

## 10. Lab concepts used (Labs 1–13)

| Lab | Concept | Where in the code |
|-----|---------|-------------------|
| 1 | Pseudocode, flowchart, arithmetic | Main workflow; resolution percentage |
| 2 | `if`, nested `if`, `switch` | Menu `switch`; priority decisions |
| 3 | `for`, `while`, `do-while` | Menu loop; input validation; record loops |
| 4 | Nested loops | `buildMatrix()` fills the 5×4 matrix |
| 5 | Functions (four types) | `showMenu()`, `printLine()`, `getChoice()`, `calculatePriority()` |
| 6 | Recursion + overloading | `countOpen()` recursive; `displayRecord()` overloaded |
| 7 | Open-ended integration | Add request + auto priority + assignment |
| 8 | 1D and 2D arrays | Name arrays; `int stats[5][4]` |
| 9 | Pointers + dynamic memory | `new Request[capacity]`, `delete[]`; `findRequest()` returns `Request*` |
| 10 | `string` + file I/O | Names/descriptions; `requests.txt`, `staff.txt`, `report.txt` |
| 11 | Structures | `Request`, `Staff` |
| 12 | Nested structures | `Person` and `Date` inside `Request` |
| 13 | Passing structures | By value (`Date`), const reference (`displayRecord`), reference (`closeRequest`) |

## 11. Quick test (complete file)

1. Open menu `7`: the first run shows **15 default staff**, with 3 members in every category.
2. Optional — add another staff member: menu `6` → ID `116`, name `Extra Staff`, department `4` (Fire).
3. Add a request: menu `1` → ID `1001`, category `4` (Fire), description `Smoke in Lab 3`, urgent `Y`, requester `201 / Ali Khan / 0300-1234567 / Student`, date `12/10/2026`. Priority becomes **1 – Critical**.
4. Assign: menu `8` → request `1001`, staff `110` (default Fire staff) or the newly added ID.
5. Report: menu `10` — check the matrix and save to `report.txt`.
6. Close: menu `9` → `1001`. The assigned staff member becomes Available again.
7. Exit with `0`, run again — the data is still there and defaults are not duplicated.

## 12. Troubleshooting

- **"No requests found"** — normal on first run. Add a request first.
- **Program asks for Enter** — after tables/reports, press Enter to return to the menu.
- **Wrong input typed** — the program explains the valid range and asks again; it never crashes.
- **Data files not found** — they are created automatically next to the program. Run the `.exe` from the same folder as the `.cpp` file.
- **Why are 15 staff records present at first run?** — each category has 3 shared default staff (IDs 101–115). Menu `6` can add more.
- **Priority looks different in Zia_Part** — expected: Zia_Part uses a placeholder. The real table is in `Taha_Part.cpp` and the complete file.

## 13. Future improvements (out of scope, as in the proposal)

Graphical interface, web/mobile app, real-time SMS/email notifications, user passwords and encrypted storage, database connectivity.

## 14. References

- Bahria University, Computer Programming Lab Journal (CSL-113 / CEL-120).
- Bahria University, CEA Project Description — Fall 2026.
- cppreference.com — https://en.cppreference.com
- GitHub Docs — https://docs.github.com
