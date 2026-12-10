# 🗂️ Design Record D04: Avoiding an Unneeded Voter Class Hierarchy

## 🧭 Decision Context
**Decision ID:** D04

**Scope:** Object-oriented structure for voters, parties, and program messages.

## 🧩 Problem or Ambiguity
The project requirements call for deliberate use of object-oriented concepts, while the course guidance treats inheritance and polymorphism as optional when they do not solve a real design problem. The election has two party choices, but it was not clear that those choices needed separate voter types or virtual behavior.

## ⚖️ Options Considered

### Option A — Add party-specific or role-specific subclasses
Create a base voter class with derived Elves/Dwarves or voter/admin classes and use virtual functions for differing behavior.

### Option B — Use focused classes without a domain inheritance hierarchy
Keep voter state and voting behavior in one `User` class, messages in `SystemMessage`, and file-integrity details in `MalformedFileException`; represent the selected party as data.

## ✅ My Decision and Reason
**Choose Option B.** The recorded project decision is: “In my program, I am not using inheritance or polymorphism because it is not needed.” The two party choices do not require distinct voter state or behavior: `User::castVote()` maps the ballot character to the party string. Encapsulation in focused classes provides the needed object-oriented structure without adding a hierarchy solely to satisfy a checklist.

This decision means no application-specific voter hierarchy or user-defined virtual dispatch. `MalformedFileException` still derives from `std::runtime_error` so it can use standard exception handling; that exception relationship does not introduce party-specific polymorphic behavior.

## 📚 Course Concepts
- **Classes and objects:** `User` encapsulates voter state and operations.
- **Encapsulation:** `SystemMessage` owns message code, audience, and text.
- **Exceptions:** `MalformedFileException` carries file-error information through the standard exception interface.
- **Design trade-offs:** use inheritance only when distinct behavior or a meaningful “is-a” relationship justifies the added structure.

## ⚠️ Risks and Trade-offs
- A single `User` class is less extensible if parties later acquire genuinely different state or behavior.
- If the program grows to include multiple voter roles or party-specific rules, the class design should be revisited rather than adding conditionals indefinitely.
- Avoiding extra classes keeps this capstone's current behavior easier to trace and explain.

## 🔍 Verification Plan
Build the multi-file program with the documented C++17 warning flags. Exercise both ballot choices and confirm each produces the correct party without requiring distinct voter subclasses.

- **A/a:** expect `User::castVote()` to set `"Elves"`.
- **B/b:** expect `User::castVote()` to set `"Dwarves"`.
- Inspect the declarations to confirm that voter data and operations are encapsulated and that no application-specific virtual dispatch is required for these cases.

## 🧾 Observed Outcome / Evidence
The supplied test-results report marks T01 (Elves vote) and T05 (trimmed lowercase `b`, Dwarves vote) **Pass**. The milestone source uses one `User` class for both choices. These results support the current two-party behavior; they do not claim that a future expansion would never benefit from inheritance.

## 🔧 Implementation Impact
Keep party selection as data in `User`; avoid creating derived party classes without a new requirement for different behavior. Retain `SystemMessage` and `MalformedFileException` as focused types. Related tests: T01 and T05.

## 📎 Source Trace
- `..\04__Incremental-Dev-log.md`, **Project Requirements** — records the decision not to use inheritance or polymorphism because it is not needed.
- `..\Capstone-Guide-Artifacts\p09__Artifacts\03__AI-Compile-Milestone\User.h` and `User.cpp` — define the single encapsulated voter class and ballot-to-party mapping.
- `..\Capstone-Guide-Artifacts\p09__Artifacts\03__AI-Compile-Milestone\SystemMessage.h` — defines the message class and standard-runtime-error-derived file exception.
- `..\Capstone-Guide-Artifacts\p09__Artifacts\03__AI-Compile-Milestone\Main.cpp`, header — describes the encapsulated classes used by the application.
- User-supplied `C:\Users\erich\Downloads\Eric-Hepperle-CIS-251-Warren__Assmt-Test-Tables.gsheet.pdf`, T01 and T05 — reports both party-choice scenarios as passing.
