<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🛠️ Incremental Development Log

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> --- --- ---


## 📋 Initial Design and Planning

This project continues from the compile skeleton I created in Week 15. Before writing anything new, I reviewed all of the instructor feedback and noted the areas where I could improve. Here is a concise list of what was stated.

### 🗒️ Week 13 Feedback

- The common `ttl` abbreviation for variable names reduces clarity. For this capstone assignment, I need to use explicit, descriptive names instead.
- I lost a point for warnings about signed/unsigned comparisons.

To make sure warnings get caught from now on, I updated the CodeRunner extension in my VS Code `settings.json` to compile with the `g++ -std=c++17 -Wall -Wextra -pedantic` options, like this:

```sh
"cpp": "cls && cd $dir && g++ -std=c++17 -Wall -Wextra -pedantic $fileName -o $fileNameWithoutExt && $dir$fileNameWithoutExt",
```

### 🗒️ Week 15 Feedback

- **Design gap:** The plan should specify how `declareWinner()` receives the loaded votes and includes the newly recorded fourth vote. I don't fully understand what that means yet, so I'll ask Perplexity for clarity.

> - [ ] ❓ //TODO: Ask Perplexity for clarity!

- **Unused parameters:** My placeholder functions had 7 unused parameters, which produced warnings. I didn't realize that would be an issue, but the instructor did say the code should compile without warnings.
- **Defunct test IDs:** The class plan refers to TEST IDs from an earlier draft that no longer exist.
- **Misleading placeholder:** The save placeholder prints "Vote recorded!" even though it writes to no file.

### ❓ My Own Questions

- Should I use `clear()` or `reset()` anywhere in here?
- Should I use class destructors? Why or why not?

> - [ ] ❓ //TODO: Should I standardize and finalize my pseudocode/logic blueprint files into a single final blueprint?

## 🧭 Moving Forward

The next step is to start with the compile skeleton and make everything work incrementally, piece by piece. The one challenge I will have is to be mindful of errors I encounter that could fulfill the Logic Problem Solving Capstone Guide and final project checklist requirements.

### 📌 Project Requirements

From my reading, the requirements are basically:

- [ ] 1. Use structured control flow (e.g., `if/else`, `switch`, loops).
- [ ] 2. Include robust input validation so **user errors** don't crash my app.
- [ ] 3. Write custom functions using pass-by-reference and clean data structures (e.g., `vector`, `map`, or custom structs).
- [ ] 4. Solve a non-trivial problem with sound algorithmic logic and structured data flow.
- [ ] 5. Use C++ Essentials 2 concepts effectively (encapsulation, inheritance, polymorphism), chosen deliberately for logical reasons. At least 2 are required, but this is confusing because the AI Studio Capstone Guide says inheritance and polymorphism (and thus virtual functions) are optional. The concepts are:
   - **Classes & objects:** clean encapsulation of data and member functions.
   - **Inheritance:** a logical base class with specialized derived classes.
   - **Polymorphism & virtual functions:** dynamic behavior overridden across derived classes to solve a specific architectural problem.
- [ ] 6. Build well-thought-out class hierarchies (where applicable).
- [ ] 7. Have no logical flaws, edge-case crashes, or architecture I can't explain.
- [ ] 8. Demonstrate the ability to catch AI logic errors, handle edge cases, and refine code through active reasoning rather than blind copy-pasting.
- [ ] 9. Compile without warnings, per instructor feedback.

> **Decision:** In my program, I am not using inheritance or polymorphism because it is not needed.

### 👀 Things I Need to Look Out For

- Summarizing and describing my app's architectural logic, class hierarchies, and design trade-offs.
- Finding a specific moment where Kiro or AI Studio's first draft introduced a logical bug, edge-case failure, or inefficient design.
- Explaining how I used my own reasoning to fix the prompt or correct the logic.
- Answering these reflection questions:
  - What complex rules, data flows, or game mechanics did I model?
  - How did I break a large problem down into manageable classes, functions, and loops?
  - How did I guide the AI assistant?
  - What logical errors did I catch and fix myself?
  - What did I learn about software problem solving?

### ✅ Final App Assignment Checklist

> **CLARIFICATION:** The checklist below relates to the deliverables for the final C++ program. However, there are additional deliverables (e.g., the NotebookLM explainer video, the other video explanation, and a written 1-page synopsis) that are not addressed in this document, per se.

These notes are from the project checklist:

- [ ] Project compiles and runs from clean source.
- [ ] All required C++ features are present for a reason, not merely added to satisfy a checklist.
- [ ] Input validation and failure paths have been tested.
- [ ] File data can be created/read/updated as required.
- [ ] At least **10 documented test cases** include expected and observed outcomes.
- [ ] No API keys, passwords, tokens, or private data are submitted.
- [ ] AI Studio prompts and verification notes are included.
- [ ] I can explain each major function/class and demonstrate how the program meets requirements.
- [ ] README and demonstration evidence are included.


## 🏗️ Incremental Implementation

### 1. Align Pseudocode to Skeleton

My time was severely limited on the Week 15 assignment, so I used AI to help evaluate alternative strategies and worked within the time crunch. Because I designed the original program logic myself, it was easy to spot AI suggestion errors quickly. However, the longer the document an AI produces, the more time it takes to review for issues and inconsistencies. I missed a few things because I hadn't wrangled the assistants into limiting their response length. In my experience, 300-500 words works best.

A challenge I foresee right off the bat is aligning my pseudocode blueprint with the compile skeleton. I want the blueprint to be well-structured and to match the skeleton, and that will take some time before I can start coding in earnest.

---

12/06/26, 5:00 am

> #NOTE: Since I'm on a time crunch to finish this final project, to keep me on track, I"m tracking how long it takes me to do what, therefore, I'll be including timestamps in this log periodically.


---

5:07 am 

- Done migrating blueprint files into own folder for consolidation. The next step is to ask AI to identify any misalignments in the blueprint vs the skeleton, with the latter being the SOT (source of truth)


5:17 am

- VSCODE Copilot identified the misalignments using this prompt:

```sh
#PROMPT:

#attachment:04__Incremental-Dev-log.md #attachment:02__Blueprint/10__Algorithmic-Blueprint.md #attachment:03__Programming-Assmt/100__Election-Sim.cpp

I am a beginning C++ student. My program uses only concepts through classes,
vectors, file I/O, and exceptions. Do not introduce libraries or techniques
outside those topics.

Here is my requirement:
- identify any misalignments in the Algorithmic blueprint vs the skeleton, with the latter being the SOT (source of truth)
```

Here's the result he gave me:

```md
I’ll compare the algorithm steps directly against the skeleton’s declared classes, methods, menus, and file formats, then separate confirmed mismatches from style-only differences.

[... verbose here]

## Confirmed misalignments

The skeleton is the source of truth. The algorithmic blueprint should be revised to match these structures:

1. **Name input is different**
   - Skeleton: asks for **first and last names separately**, validates each with `isValidName`, then combines them (`election_skeleton.cpp`).
   - Blueprint: describes a single full-name prompt and loop (`10__Algorithmic-Blueprint.md`).
   - Update the blueprint to use `firstName` and `lastName`.
   - `isValidName()` checks one name part; the blueprint should also use that definition. The skeleton comment specifies 2+ characters, no spaces, no `|`, and a maximum length (`election_skeleton.cpp`).

2. **The `User` constructor does not currently validate**
   - Skeleton constructor accepts a name without validation (`election_skeleton.cpp`).
   - Blueprint says the constructor rejects invalid names.
   - They may both validate: keep `isValidName()` for input validation and remove the blueprint's constructor-invariant requirement unless constructor validation is deliberately added.

3. **There is only one vote-record file**
   - Skeleton uses `votes_recorded.txt` (`election_skeleton.cpp`).
   - Blueprint invents four files: `already_voted.txt`, `votes_for_elves.txt`, `votes_for_dwarves.txt`, and `election_results.txt` (`10__Algorithmic-Blueprint.md`).
   - The implemented storage format is the pipe-delimited vote record:
     `date|time|epoch|name|party`
   - `already-voted` and party information must therefore come from searching or parsing this same file.

4. **The recorded-vote operation is different**
   - Skeleton: `User::recordVote(filename)` writes one record to the supplied file (`election_skeleton.cpp`).
   - Blueprint: describes appending to separate voter and party files.
   - Remove this multi-file requirement and describe a single append operation.

5. **Function names do not match**
   - Skeleton uses `loadUsers`, `getTotalVotes`, and `declareWinner()` (`election_skeleton.cpp`).
   - Blueprint uses `loadVoters`, `getVotesForParty`, and `reportResults`.
   - `reportResults()` and `getVotesForParty()` do not exist in the skeleton. The blueprint should either remove them or treat them as implementation decisions not represented in the skeleton.

6. **The winner rule is not aligned**
   - Skeleton specifies that ties go to the party of the **second-to-last voter, by epoch** (`election_skeleton.cpp`).
   - Blueprint leaves tie behavior unresolved and uses a more-votes-wins rule (`10__Algorithmic-Blueprint.md`).
   - Use the skeleton's second-to-last-voter tie rule; it must state which second-to-last record is selected and how it is found.

7. **The cheat code is not in the skeleton**
   - Blueprint gives a special Dwarf win rule for `"Rumplestiltskin"` (`10__Algorithmic-Blueprint.md`).
   - Skeleton's `declareWinner()` has no cheat-code logic and no name argument.
   - Remove this from the blueprint unless it is being added to the implementation.

8. **The threshold constant differs**
   - Skeleton defines `VOTER_BASE_TOTAL = 4` (`election_skeleton.cpp`).
   - Blueprint uses an undefined `REGISTERED_VOTERS_TOTAL`.
   - Change to `VOTER_BASE_TOTAL = 4` or consistently rename it to a clearer descriptive name such as `REGISTERED_VOTER_COUNT`.

9. **The menu choice is read only once**
   - Skeleton reads one choice and validates it once; `A` or `B` is accepted case-insensitively through `castVote()` (`election_skeleton.cpp`).
   - Blueprint specifies a loop until a valid choice is entered.
   - Unless a loop is intentionally added, revise the blueprint to match the skeleton's single attempt. `MAX_TRIES = 4` is currently unused and should not be described as active behavior.

10. **Name input has no active retry loop**
    - Skeleton performs one first-name read and one last-name read (`election_skeleton.cpp`).
    - Blueprint describes retrying invalid full names.
    - Remove the name retry loop or explicitly add one to the skeleton and set it to use `MAX_TRIES`.

11. **Result file behavior does not exist**
    - Skeleton never names `election_results.txt`, reads results back, or prints declared totals/percentages.
    - Blueprint does all of those (`10__Algorithmic-Blueprint.md`).
    - Remove the results-file and percentage requirements unless they are added to the implementation.

12. **The duplicate-load flow differs**
    - Skeleton loads `votes_recorded.txt` after constructing the `User` (`election_skeleton.cpp`).
    - It checks duplicate names with `hasVoted()`.
    - Blueprint says to load a separate already-voted vector before checking.
    - In the skeleton implementation, the existing `users` vector can come directly from parsed vote records.

## Skeleton details the blueprint omitted

- Party data: Elves or Dwarves.
- Record metadata: date, time, epoch, name, and party.
- `getEpoch()` and epoch-based tie-break input.
- `castVote(char)` as the class method that validates A/B and stores the party.
- `getTotalVotes()` return codes: `0` missing/empty, `-1` malformed/unreadable, otherwise a count.

## Recommended blueprint changes

A skeleton-aligned main flow should be:

1. Display the welcome banner.
2. Read and validate first and last names.
3. Combine them into `fullName`.
4. Construct `User`.
5. Load `votes_recorded.txt` into `vector<User>`.
6. A missing file means no existing users; malformed data produces an error.
7. Reject the voter if a case-insensitive name match is found.
8. Display the A/B menu.
9. Read and validate one choice.
10. Call `castVote()`.
11. Call `recordVote(votesRecordFilename)`.
12. Count valid vote records.
13. If the count reaches `VOTER_BASE_TOTAL`, call `declareWinner()`.
14. Display the closing message.

This preserves the skeleton's structure and does not introduce separate files, result reporting, retry loops, or a cheat code that are absent from the source of truth.
```

5:37 am

- Cloned the active `100__Election-Sim.cpp` from the historical
  `00__wk-15-ref/election_skeleton.cpp` source.

5:42 am 

- Updated file comment for accuracy and medium detail

6:10 am

- Aligned the active rough draft and both algorithmic-blueprint documents with
  `100__Election-Sim.cpp`.
- Updated the blueprint misalignment report with current paths and current
  source-of-truth terminology.
- Removed active-document assumptions about separate party/already-voted/result
  files, retry loops, and the cheat code.
- Preserved `00__wk-15-ref/` without changes.

6:21 am

- Merged the rough draft and Blueprint v1 into
  `02__Blueprint/10__Algorithmic-Blueprint.md`.
- Restored emoji headings for a more readable final blueprint.
- Made the Algorithmic Blueprint the only blueprint file in
  `02__Blueprint/`.
- Updated the report to identify the merged file as the final blueprint source
  of truth and `100__Election-Sim.cpp` as the project source of truth.



---

6:27 am - 

- Done consolidating blueprint files into one SOT file [02__Algorithmic-Blueprint](/03__Programming-Assmt/02__Algorithmic-Blueprint.md) and housekeeping / folder/file renaming/renumbering for better organization.
- NEXT: Begin building out the CPP file


### 2. Begin Building out the CPP file

6:36 am

#### 2.1 **Addressing the `-Wunused-parameter` Warnings**:

I'm going to look at addressing these errors. What exactly do they mean? Lets find out.

**Full Warning Set:**

```sh
100__Election-Sim.cpp: In member function 'bool User::recordVote(std::string)':
100__Election-Sim.cpp:78:26: warning: unused parameter 'filename' [-Wunused-parameter]
   78 |   bool recordVote(string filename)
      |                   ~~~~~~~^~~~~~~~
100__Election-Sim.cpp: In function 'bool isValidName(const std::string&)':
100__Election-Sim.cpp:201:32: warning: unused parameter 'name' [-Wunused-parameter]
  201 | bool isValidName(const string &name)
      |                  ~~~~~~~~~~~~~~^~~~
100__Election-Sim.cpp: In function 'bool loadUsers(const std::string&, std::vector<User>&)':
100__Election-Sim.cpp:208:30: warning: unused parameter 'filename' [-Wunused-parameter]
  208 | bool loadUsers(const string &filename, vector<User> &users)
      |                ~~~~~~~~~~~~~~^~~~~~~~
100__Election-Sim.cpp:208:54: warning: unused parameter 'users' [-Wunused-parameter]
  208 | bool loadUsers(const string &filename, vector<User> &users)
      |                                        ~~~~~~~~~~~~~~^~~~~
100__Election-Sim.cpp: In function 'bool hasVoted(const std::vector<User>&, std::string)':
100__Election-Sim.cpp:214:35: warning: unused parameter 'users' [-Wunused-parameter]
  214 | bool hasVoted(const vector<User> &users, string name)
      |               ~~~~~~~~~~~~~~~~~~~~^~~~~
100__Election-Sim.cpp:214:49: warning: unused parameter 'name' [-Wunused-parameter]
  214 | bool hasVoted(const vector<User> &users, string name)
      |                                          ~~~~~~~^~~~
100__Election-Sim.cpp: In function 'int getTotalVotes(std::string)':
100__Election-Sim.cpp:228:26: warning: unused parameter 'filename' [-Wunused-parameter]
  228 | int getTotalVotes(string filename)     |                   ~~~~~~~^~~~~~~~
```

Ok, now let's looks the `filename` parameter.

Aha - I resolved the warning simply by printing the filename -- the key was just to call the parameter in the function body.


---

6:46 am

My approache now is just going to be start at the top of `main()` and work my way down.

---



6:53 am

- Created `03__Programming-Assmt/03__Class-Func-Plan.md` from the consolidated
  Algorithmic Blueprint and active `100__Election-Sim.cpp`.
- Added shell-formatted examples for every current and planned console output
  or file-record format.
- Standardized class headings with `🧍` and function headings/output sections
  with `🧩`.

7:01 am

- Updated only the Console Output Plan section in
  `03__Programming-Assmt/03__Class-Func-Plan.md`.
- Added detailed ornaments, grouped status blocks, and user-friendly layouts
  for prompts, validation errors, file errors, vote recording, winner states,
  tie handling, and program closure.
- Kept the output plan aligned with the current source: no result file,
  percentages, candidate names, or regular-voter totals were introduced.


---

#### 2.2: **`displayWelcome()`**

Added better user-friendly self-commenting output.

**Original:**

```sh
******** START PROGRAM *************
Welcome!
```

**Updated:**

```sh
************* START PROGRAM **************
*                                        *
*  Welcome! Election Simulator is ready. *
*                                        *
------------------------------------------
```

---


7:20 am

#### 2.3 **`loadUsers()`**

NEXT! - Pausing AFK temporarily

---


3:06 pm - Resuming log

- #DECISION: I'm thinking it would be useful to add a unique ID to each vote record, first column `ID`

3:13 pm 

- Replaced `_TTL` with `_TOTAL` and `_LEN` with `_LENGTH` for clarity

3:32 pm

- Done using VSCODE Copilot to generate `Blueprint__v1.md`. Currently reviewing for accuracy.

3:54 pm

- #DECISION: Confirmed the tie rule: when vote counts tie, the second-to-last voter's party wins.
- Aligned the assignment Markdown documents with this rule and the C++ TODO comment.

4:03 pm

- Clarified the blueprint's `castVote()` invariant and documented that `MAX_TRIES` is intended for retries but is not implemented.
- Added a TODO to decide how to handle malformed records, duplicate IDs/names, and `|` characters in fields.
- Removed the source and revision note from the blueprint.

4:15 pm

- Numbered the blueprint rules R1–R7 and noted the question of how to handle equal-epoch votes.
- Added an explanation of what the data dictionary documents.
- Updated the planned vote-record format to include `ID` as its first field.

---

12/06/26, 4:49 pm

- Added `06__Blueprint-Critique-Prompt.md`, which preserves the Google AI Studio
  request to review the election blueprint for ambiguous rules, invalid states,
  and missing boundary cases using only CIS 251 topics. It asks for review
  questions and a requirements-to-tests table, not replacement design or code.

- Added `07__Blueprint-Critique-Reply.md`, containing the critique's numbered
  questions about name and ballot validation, file errors, vote thresholds,
  tie-breaking, IDs, `User` invariants, record loading, and EOF handling, plus
  test scenarios mapped to the blueprint rules.

12/07/26, 5:09 am

- Revised `07__Blueprint-Critique-Reply.md` with detailed hierarchical numbering
  (for example, question and sub-question numbers) so the student's answers can
  refer to specific issues. The update also makes the recommendations and
  requirements-to-tests scenarios easier for a third party to cross-reference.

5:27 am

- Renamed `20__Links-Resources.md` to `zz__Links-Resources.md` so the numbered
  critique documents can use the sequence without renaming the resource page.
  The page's contents remain unchanged; its new name places general course
  reference links after the assignment's numbered planning and review document artifacts.

6:02 am

- Refactored and pruned project folder for better streamlined organization and no fluff

6:22 am

- Added my answers to the blueprint critique in
  `08__Blueprint-Critique-Reply-My-Answers.md`. This records my proposed
  decisions and requests for clarification on name rules, retries, vote
  thresholds, tie-breaking, ID values, file integrity, error handling, and
  cached vote data. The critique's test table is explicitly left unchanged.

6:28 am

- Added a second round of Gemini critique replies in
  `09__Blueprint-Critique-Reply-Round-2.md`. The response weighs alternatives
  and gives examples for ID assignment, error-code numbering, trimming and line
  endings, admin diagnostics, and duplicate-record policy. It also proposes a
  section-by-section Blueprint v2 update plan without editing project files.

7:42 pm

- Added a prompt for generating Blueprint v2 to
  `10__Blueprint-Critique-Reply-My-Answers-Round-2.md`. The file captures my
  approval of the round-two recommendations and Gemini's detailed, self-contained
  Copilot prompt for creating `12__Blueprint__v2.md` only. It specifies the
  desired rules, data dictionary, class/function contracts, and algorithm,
  while prohibiting implementation code and deferring the test-traceability
  table.

---

8:52 pm

- Housecleaning: remove wk 15 ref folder and add wk 15 reference links to `Links-Resources.md`
- Add `WIP` tag to `AI-Assistance-Logs` folder to indicate these files still have unanswered questions and incomplete, and should not be submitted as finished artifacts!

---

[OTHER DETAILS MISSING HERE]

---

12/08/26, 12:06 pm

- #GOTCHA: `git add`/`git commit` failed with "Filename too long" #ERROR for
  `courses/Semester_1_Fall_26/CIS251__Cpp_Programming/Week_16_Final-Capstone/
  03__Programming-Assmt/Capstone-Guide-Artifacts/p09__Artifacts/
  01__AI-Blueprint-Critique/10__Blueprint-Critique-Reply-My-Answers-Round-2.md`
- **#FIX:** moved the repo two folders up (`courses`) to shorten the path.
- Then moved the blueprint critique files from the blueprint artifacts
  folder into the blueprint critique artifacts folder.


3:10 pm 

- **OBSERVATION:** AI caught way more issues than I did! It suggested many things, but I think it made improved architecture and helped give me options for strategies to choose from. For example, Gemini suggested a multi-file approach. Honestly, I know the definition of a header file, but I've not used them much in this class. But for organization purposes, I thought separate cpp and .h files was a better approach. Also, AI got rid of a lot of the superfluous console decoration I had in my unabridged blueprint in the output examples section. Also, Gemini suggested way more guard clauses and situations than I had originally considered. I thought I covered almost everything -- I wasn't even close.