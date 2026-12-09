<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# Algorithmic Blueprint Final: Simple Election Simulator

> **Course:** CIS-251 — C++ Programming | Week 16 | Fall 2026  
> **Author:** Eric L. Hepperle  
> **Blueprint date:** 2026-12-08  
> **Implementation basis:** `p09__Artifacts/03__AI-Compile-Milestone`

## Problem and Rules

This console program records votes for **Elves** or **Dwarves**, prevents a
person from voting more than once, and closes when the recorded vote count
reaches `VOTER_BASE_TOTAL` (currently 4). Each run handles one voter; saved
votes accumulate across runs.

1. **Validate voter input.** Trim spaces and tabs. A first name must be 2–20
   characters, a last name 2–40, and their joined full name no more than 61.
   Name parts accept alphabetic characters and at most one hyphen that is
   neither first nor last. Allow three attempts per name part. A trimmed,
   case-insensitive `admin` at the first-name prompt opens the read-only view.
   End-of-input at a prompt exits without recording a partial vote.
2. **Prevent duplicate votes.** After loading existing records, compare full
   names without regard to case. A duplicate is rejected and logged to
   `security_log.txt`; if logging fails, report that failure and stop.
3. **Validate the ballot.** Trim spaces and tabs; accept exactly one character:
   `A`/`a` for Elves or `B`/`b` for Dwarves. Allow three attempts.
4. **Validate saved votes.** A missing or empty `votes_recorded.txt` means no
   votes. Each nonempty record must have six nonempty pipe-separated fields,
   sequential IDs from 1 through `VOTER_BASE_TOTAL`, a nonnegative numeric
   epoch, an exact `Elves` or `Dwarves` party, and a name not already in the
   file. Blank lines, more than `VOTER_BASE_TOTAL` records, or invalid records
   stop voter processing and are logged. The loader checks stored dates, times,
   and name format only for nonempty fields; it does not revalidate their full
   formats.
5. **Save before counting.** Append `ID|date|time|epoch|fullName|party` to the
   vote file. The date uses `Month d, yyyy` and time uses local 12-hour
   `h:mm:ss am/pm` text, without a timezone label. Ensure a preceding newline
   when needed and verify the write, flush, and close. Add the vote to the
   in-memory collection only after the save succeeds. Security events use
   `EID|date|time|epoch|type|details`.
6. **Close and report.** When the valid vote count reaches `VOTER_BASE_TOTAL`,
   show the tally and majority winner. On a tie, the code attempts to select
   the second-to-last vote by epoch and ID; **`Main.cpp` identifies this
   tie-breaker as nonfunctional.**

## Data and Program Flow

`User` encapsulates voter identity, party, vote state, ID, and timestamp.
`SystemMessage` centralizes voter and admin messages; `MalformedFileException`
reports file-validation errors. `ElectionUtils` supplies input/name helpers,
file loading, duplicate search, event logging, winner reporting, and the
read-only admin view. `Main.cpp` coordinates the workflow; `Constants.h`
defines limits and filenames. The build uses `Main.cpp`, `User.cpp`,
`ElectionUtils.cpp`, and `SystemMessage.cpp`.

**Flow:** Display welcome → check for admin or collect and validate names →
load and validate votes → stop on file error, closed election, or duplicate →
collect a valid ballot → save and verify the record → update the in-memory
`vector<User>` → report the recorded vote and, when the total reaches
`VOTER_BASE_TOTAL`, the tally and winner. Admin skips voting and displays the
vote and security files without writing to them.

> Prepared from Blueprint v3 and aligned to the final compile-milestone source.
