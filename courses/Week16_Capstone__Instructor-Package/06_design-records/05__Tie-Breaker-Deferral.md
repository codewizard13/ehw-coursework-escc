# 🗂️ Design Record D05: Documenting and Deferring the Tie-Breaker

## 🧭 Decision Context
**Decision ID:** D05

**Scope:** Winner selection when Elves and Dwarves have equal vote counts.

## 🧩 Problem or Ambiguity
The election needs a deterministic outcome when the party totals tie. The intended policy is to select the party of the second-to-last voter in chronological order, using `voteEpoch` and then `ID` to order records with equal timestamps. The compile-milestone implementation contains an attempt at this logic, but its header marks the feature nonfunctional.

## ⚖️ Options Considered

### Option A — Complete and verify the tie-break implementation
Resolve the logic defect, test distinct-epoch and equal-epoch cases, and only then present the tie-break as working.

### Option B — Preserve the known limitation and defer correction
Keep the documented intended rule and current attempted implementation, clearly mark the feature as broken, and avoid claiming a tie result is correct.

## ✅ My Decision and Reason
**Choose Option B for this submission.** The `Main.cpp` header states that the second-to-last-voter tie-breaker is known to be broken and was left unresolved due to the deadline. The final blueprint likewise identifies the result as unresolved. Documenting the limitation is more accurate than presenting the attempted behavior as verified.

The intended rule remains the earlier of the final two ballots by `(voteEpoch, ID)`. This is the specification to use if the tie-break is corrected later; it is not a claim that the current implementation meets that specification.

## 📚 Course Concepts
- **Algorithm design:** define a deterministic ordering for the final two voters.
- **Data structures:** use persisted vote timestamps and IDs as chronological keys.
- **Testing and AI oversight:** compare an independently predicted winner with the observed result and treat a mismatch as a defect.
- **Scope and risk management:** record a known limitation rather than making an unverified late change.

## ⚠️ Risks and Trade-offs
- A tied election may announce the wrong party under the current implementation.
- Deferring the repair preserves the rest of the tested voting workflow but leaves a visible functional defect.
- The result must not be described as correct merely because the source contains an attempted chronological comparison.

## 🔍 Verification Plan
1. Run T09 with four valid records, tied party totals, and distinct epochs for the final two voters. Predict the winner from the earlier of those final two ballots before running.
2. After any correction, rerun T09 and confirm the observed winner matches the prediction.
3. Run the equal-epoch case (optional T14) to verify that `ID` breaks timestamp ties consistently.

## 🧾 Observed Outcome / Evidence
The supplied test-results report marks T09 **Fail**. It records the expected winner as Elves and the observed result as Dwarves, with the note that the feature is broken. The report therefore supports the documented deferral; it does not identify a corrected result. T14 is listed as optional and has no result in the supplied report.

## 🔧 Implementation Impact
Keep the tie-break limitation explicit in the source header, blueprint, README, and test evidence until the corrected implementation passes the distinct-epoch and equal-epoch cases. Affected rule: R7. Primary test: T09; follow-up edge case: T14.

## 📎 Source Trace
- `..\Capstone-Guide-Artifacts\p09__Artifacts\03__AI-Compile-Milestone\Main.cpp`, header — identifies the tie-break as nonfunctional and left unresolved due to the deadline.
- `..\Capstone-Guide-Artifacts\p09__Artifacts\03__AI-Compile-Milestone\ElectionUtils.cpp`, `isChronologicallyAfter()` and `declareWinner()` — contains the attempted `(voteEpoch, ID)` ordering and tie path.
- `..\Capstone-Guide-Artifacts\p07__Artifacts\01__Blueprint\06__Blueprint__Final.md`, R7 — states the intended rule and unresolved status.
- User-supplied `C:\Users\erich\Downloads\Eric-Hepperle-CIS-251-Warren__Assmt-Test-Tables.gsheet.pdf`, T09 — reports the expected Elves result and observed Dwarves result.
