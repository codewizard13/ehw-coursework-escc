# 🗂️ AI Assistance Log 01: Winner Data-Flow Design Gap

## 📅 Date / Tool / Purpose
- **Date**: Initial Week 16 planning, before the development-log entries dated 2026-12-06; design resolution documented 2026-12-09.

- **AI Tool**: Perplexity, for the planned design clarification.

- **Purpose**: Determine how `declareWinner()` should receive the loaded vote records and include the newly recorded vote that reaches `VOTER_BASE_TOTAL`.

## 💬 Prompt and Relevant Response Excerpt
The planning note identifies the question as how `declareWinner()` receives the loaded votes and includes the newly recorded fourth vote. Reconstructed prompt:

> In a one-voter-per-run election program, how should `declareWinner()` receive the votes already loaded from `votes_recorded.txt` and the current voter's newly recorded vote? I want the winner calculation to include every valid vote, including the vote that reaches `VOTER_BASE_TOTAL`, without rereading the file unnecessarily.

Perplexity response summary, reconstructed from the documented design question and the adopted implementation:

> Keep the loaded voters in one `std::vector<User>`. After the current voter has successfully saved, add that voter to the vector. When the vector reaches `VOTER_BASE_TOTAL`, pass it to `declareWinner()` as a const reference. This gives the winner calculation both the earlier records and the just-saved final vote, while keeping file I/O and winner calculation separate.

## ⚖️ My Decision (accepted / rejected / revised)
Accepted the single-vector data-flow approach and refined its ordering: load and validate existing records once; save the current vote; only after the save succeeds, append the current voter to the in-memory vector; then call `declareWinner()` when the vector size reaches `VOTER_BASE_TOTAL`. This prevents a failed write from being counted and ensures the threshold vote participates in the final tally.

## 📚 Reason Grounded in Requirements or Course Concepts
The program must count only successfully recorded votes and declare the winner using all valid records at the configured threshold. Passing the vector by const reference avoids copying the collection and makes the winner function read-only. Updating the same vector after a verified save keeps the in-memory count aligned with the persistent vote file.

## 🔍 What I Verified and How
- Traced `main()` in the compile-milestone source: `loadVoteRecordsFile()` populates `users`; `recordVote()` must succeed before `users.push_back(currentVoter)`; when `users.size()` equals `VOTER_BASE_TOTAL`, `declareWinner(users, systemMessages)` is called.
- Confirmed `declareWinner()` accepts `const std::vector<User>&`, counts the parties from that collection, and does not reload the file.
- Compared this data flow with R4 and R5 in Blueprint Final.
- Reviewed T08: it reports closure when four valid records are already present at startup. The source's post-save threshold branch shows how the newly recorded fourth vote is included in the same vector before winner calculation.

## 🧾 Observed Outcome / Evidence File
The final implementation uses the shared-vector flow described above. The supplied test-results PDF reports T08 passing for a file already containing `VOTER_BASE_TOTAL` records: the program closes, prints the tally and majority winner, does not prompt for a ballot, and leaves the vote file unchanged. T01 reports a successful first vote. The source trace documents the fourth-vote transition: after a verified save, the new voter enters the vector before the threshold check and winner calculation.

## 🔧 Change I Directed and Affected Requirement/Test
The design was made explicit as a data-flow rule: `declareWinner()` receives the current `users` vector by const reference, and the newly recorded voter is added to that vector only after `recordVote()` succeeds. The threshold check then operates on the updated vector, so the final vote is included in the tally. Affected requirements: R4 (count only a verified save) and R5 (close at `VOTER_BASE_TOTAL`). Related test evidence: T01 and T08; T08 tests startup closure at the threshold.

## 📎 Source Trace
- `../04__Incremental-Dev-log.md`, **Week 15 Feedback** — records the design gap: how `declareWinner()` receives loaded votes and includes the newly recorded fourth vote.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/Main.cpp`, vote loading, persistence, cache update, and threshold checks — demonstrates the adopted ordering.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/ElectionUtils.h`, declaration of `declareWinner()` — shows the const-reference interface.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/ElectionUtils.cpp`, `declareWinner()` — computes tally and winner from the supplied vector.
- `../Capstone-Guide-Artifacts/p07__Artifacts/01__Blueprint/06__Blueprint__Final.md`, R4 and R5 — states the verified-save and threshold policies.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/10__Updated-Test-Table.md`, T01 and T08 — lists first-vote and already-closed scenarios.
- User-supplied `C:\Users\erich\Downloads\Eric-Hepperle-CIS-251-Warren__Assmt-Test-Tables.gsheet.pdf`, T01 and T08 — supplies the reported actual first-vote and closure/tally results.
