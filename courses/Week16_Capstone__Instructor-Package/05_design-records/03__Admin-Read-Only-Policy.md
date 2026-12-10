# 🗂️ Design Record D03: Keeping Admin Diagnostics Read-Only

## 🧭 Decision Context
**Decision ID:** D03

**Scope:** Admin trigger, diagnostic file view, and integrity-error handling.

## 🧩 Problem or Ambiguity
The admin entry is recognized at the first-name prompt. Two policy questions had to be resolved: whether the program should still prompt for a last name, and whether malformed vote data should be appended to `security_log.txt` while an admin is inspecting the files. The diagnostic view also needs both the vote-file and security-log filenames.

## ⚖️ Options Considered

### Option A — Log admin-detected file errors
Skip voter prompts and display the diagnostic view, but append malformed-file or overflow incidents to `security_log.txt` as normal voter flow does.

### Option B — Separate read-only diagnostic flow
Recognize `admin` before requesting a last name, validate the vote file only to display a diagnostic, then show both raw files without writing either file or logging the diagnostic.

## ✅ My Decision and Reason
**Choose Option B.** Any-case `admin` at the first-name prompt skips the last-name and ballot prompts. Admin diagnostics remain strictly read-only and do not log the incident. Pass both filenames to the view so it can inspect and display the vote and security files together.

The admin path is for inspecting the current evidence, not changing it. Preserving both files avoids altering the data an administrator is trying to examine.

## 📚 Course Concepts
- **Functions and parameters:** pass both filenames to the diagnostic-view function rather than relying on hidden global file choices.
- **File I/O and exceptions:** attempt validation, catch malformed-file exceptions for display, and keep diagnostic reads separate from voter-flow logging.
- **Control flow:** recognize the admin command before prompting for voter-only information.

## ⚠️ Risks and Trade-offs
- A malformed file viewed in admin mode does not produce a new audit-log entry; the diagnostic is shown on screen instead.
- Because the view is intentionally read-only, administrators must use the displayed diagnostic and raw contents to investigate without expecting the program to repair or record the issue.

## 🔍 Verification Plan
1. Enter `ADMIN` with a valid vote file. Expect the program to skip the last-name prompt and display diagnostics and the raw contents of both files.
2. Compare the vote and security files before and after the admin view. Expect both to remain unchanged.
3. Repeat with malformed and overflow vote files. Expect a diagnostic and raw file display, with no writes to either file.

## 🧾 Observed Outcome / Evidence
The supplied test-results report marks T13 **Pass**: `ADMIN` skips the last-name prompt, displays a 500-series diagnostic and both files' raw contents, and makes no writes to `security_log.txt`. The malformed and overflow admin scenarios are listed as optional tests T15 and T16; their outcomes are not included in that report.

## 🔧 Implementation Impact
The first-name branch in `main()` calls `displayAdminFileView()` and exits before voter prompts or voting logic. The view takes both filenames, catches `MalformedFileException` for display, and prints both files without calling `logSecurityEvent()`. Affected rule: R8. Related test: T13; optional extensions: T15 and T16.

## 📎 Source Trace
- `..\junk_2.md`, **2.01.01–2.01.03** — records the decisions to skip the last-name prompt, remain read-only without logging, and pass both filenames.
- `..\Capstone-Guide-Artifacts\p09__Artifacts\03__AI-Compile-Milestone\Main.cpp`, first-name/admin branch — recognizes admin and returns before voter flow.
- `..\Capstone-Guide-Artifacts\p09__Artifacts\03__AI-Compile-Milestone\ElectionUtils.cpp`, `displayAdminFileView()` — validates for display, catches the diagnostic, and prints the raw files.
- `..\Capstone-Guide-Artifacts\p07__Artifacts\01__Blueprint\06__Blueprint__Final.md`, R8 — states the admin read-only policy.
- User-supplied `C:\Users\erich\Downloads\Eric-Hepperle-CIS-251-Warren__Assmt-Test-Tables.gsheet.pdf`, T13 — reports the actual admin-view result.
