<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Generate a small C++ implementation (v2): My Reply to Gemini (#2)

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator

> - ### **Deliverable:** Prompt Guide, p. 9 #2 — Generate a small C++ implementation

> - **Author:** Eric L. Hepperle
> - **Date Created:** 2026-12-08, 2:22pm
> --- --- ---

> This is one of many **artifacts** based on the assignment steps from page 9 of the [AI Studio Capstone Guide PDF](../../../../01__Getting-Started/CIS_251_AI_Studio_Capstone_Guide.pdf) (aka, "_The Object-Oriented Blueprint & C++ Problem Solver_")

> - These are my clarifications to Gemini's **[questions](./03__Small-Implementation-v2-AI-Reply.md)**.

## **#MY_REPLY:**

**Answers:**


## 1
- **1.02.01:** I don't have a list. You assign them cleanly.
- **1.02.02:**

        **Message policy (decided):** Fixed message text lives in the `SystemMessage`
        table and is retrieved with `getSystemMessage(table, code)`. Do not build
        placeholder substitution or prefix/suffix composition helpers. Dynamic values
        (winner party, vote tally, exception `incidentType`/details, admin headings,
        and raw file lines) may be output next to a looked-up message using plain
        `cout <<` with small literals such as `": "`, `" - "`, `" votes"`, `"|"`, and
        line breaks. Keep these literals short and limited to separators and units.
        Never put full sentences or user-facing wording in `main()` or business
        functions.

        ## Boundaries:

        - **Table:** full sentences, prompts, errors, and headings, such as "Election closed" or "Invalid ballot".
        - **Literal in code:** separators, units, and punctuation, such as `": "`, `" votes"`, and `"\n"`.
        - **Dynamic data:** printed directly, such as `winnerParty`, `count`, `e.what()`, and file lines.

        Example output line: `cout << getSystemMessage(table, 150) << winnerParty << " - " << count << " votes\n";`

        This works because message 150 would end with a label like `"Winner: "`. The wording stays in the table, and the code only adds the value and a small unit.

## 2

- **2.01.01:** DECISION: Any case of admin should skip the last-name prompt
- **2.01.02:** DECISION: It should stay strictly read-only and not log the incident.
- **2.01.03:** DECISION: Admin file view should accept both filenames

## 3

- **3.01:** tracked separately
- **3.02:** Because of the space, lets change MAX_FULL_NAME_LENGTH to 61
- **3.03:** Only one internal hyphen is allowed (eg, here's one valid fullname: `Valerie Russell-Clausell`)

## 4

- **4.01:** CLARIFICATION: 

        ## 🔢 Updated Answer: `VOTER_BASE_TOTAL` Is Configurable

        Since the cap is a constant that could become 209, don't hard-code any ID limits. Tie everything to the constant.

        ## ✅ Recommended Rules

        - **4a. Sequence:** Keep IDs strictly sequential (`id == line number`). `recordVote()` always writes `nextId`, so this holds at any size. 🔒
        - **4b. Upper bound:** Use `1` to `VOTER_BASE_TOTAL`. Drop the `2 * VOTER_BASE_TOTAL` formula. Sequential IDs plus the record cap already limit IDs to `1–VOTER_BASE_TOTAL`, so the doubled range is never used. 🧹
        - **4c. Order of checks:** Check record count first (`> VOTER_BASE_TOTAL` throws `505`). Then check each ID. ⚖️

        ## 📝 Data Dictionary Update

        `id`: `0` (unsaved); `1` to `VOTER_BASE_TOTAL` persisted, strictly sequential in file order.

        ## 🧪 Test Note

        Write tests in terms of `VOTER_BASE_TOTAL`, not the number 4. For example:
        - File with `VOTER_BASE_TOTAL` records: closes cleanly. ✅
        - File with `VOTER_BASE_TOTAL + 1` records: `505`. 🚨
        - IDs with a gap or out of order: malformed. ❌

        My hard-coded example values (such as "4 votes" and the "1–8" range) will need updating in the prompt, the spec, and the tests.

## 5

- **5.01:** Confirmed mapping:

     - `500`: General / unreadable file error (or admin view header)
     - `501`: Blank line or wrong field count (`!= 6`)
     - `502`: Non-numeric or out-of-range `ID` / `voteEpoch` (or empty fields)
     - `503`: `DUPLICATE_IN_FILE`
     - `504`: `SUSPECT_PARTY_CASING` / invalid `party`
     - `505`: `VOTER_BASE_OVERFLOW` (> VOTER_BASE_TOTAL records)
     - `506`: Unreadable `security_log.txt` or log write failure diagnostic


## 6

- **6.01:** Target Build: Multi-File C++17 (g++ -std=c++17 -Wall -Wextra -pedantic) on Windows 11 in VSCODE
- **6.02:** No, a helper is overkill for a this small project. DECISION: We will not be documenting timezone - ensure this change is reflected.

The proposed file structure is approved, given it doesn't overwrite or conflict with the above clarifications/decisions.