# 🗂️ Design Record D02: Enforcing the Dynamic Voter-Base Limit

## 🧭 Decision Context
**Decision ID:** D02

**Scope:** Vote-file record count and persisted vote IDs.

## 🧩 Problem or Ambiguity
The data dictionary listed the persisted `id` range as 1 to `2 * VOTER_BASE_TOTAL`, while Rule 5 capped the file at `VOTER_BASE_TOTAL` records and treated additional records as `VOTER_BASE_OVERFLOW` (`505`). The limits did not match. It was also unclear whether `loadVoteRecordsFile()` should require sequential IDs or only increasing positive IDs. Since `VOTER_BASE_TOTAL` is configurable (4 currently, but potentially 209), neither limit should be hard-coded.

## ⚖️ Options Considered

### Option A — Sequential IDs bounded by the voter-base total
Require each ID to equal its line number (`1, 2, 3, ...`) and remain within `1` to `VOTER_BASE_TOTAL`. Check the record count before validating IDs.

### Option B — Increasing IDs with gaps allowed
Require only positive, strictly increasing IDs within `1` to `2 * VOTER_BASE_TOTAL`.

## ✅ My Decision and Reason
**Choose Option A.** `recordVote()` writes `nextId`, which is one greater than the last ID, and the vote file is append-only. A gap, repeat, or reorder therefore indicates edited or damaged data. Checking `id == line number` is straightforward to implement and explain.

The `2 * VOTER_BASE_TOTAL` range is unnecessary: sequential IDs and the record cap already constrain valid IDs to `1` through `VOTER_BASE_TOTAL`. Check the count first so a file exceeding the configured record limit consistently reports `505 / VOTER_BASE_OVERFLOW`. Express every limit in terms of `VOTER_BASE_TOTAL`, not the current value `4`.

## 📚 Course Concepts
- **Weeks 3–4 — Decisions and loops:** validate records during a controlled file-loading loop.
- **Weeks 5–7 — Functions, strings, and references:** `loadVoteRecordsFile()` fills the `users` vector through a reference parameter.
- **Weeks 12–13 — Files and vectors:** load and validate text data under an explicit malformed-record policy.
- **Week 8 — Classes:** `User` keeps its ID at `0` until `recordVote()` succeeds.

## ⚠️ Risks and Trade-offs
- Strict checking rejects a file edited by hand, even if the change was harmless.
- Rejection applies even when the remaining records are valid; this follows the rule not to silently accept invalid data.
- The data-dictionary ID range must be updated to `1` through `VOTER_BASE_TOTAL` to keep the specification aligned with the implementation.
- Existing examples using four votes or the range `1–8` must be revised when the configured threshold changes.

## 🔍 Verification Plan
Use `VOTER_BASE_TOTAL` in each setup rather than hard-coding `4`. Predict each result before running, then record the observed result separately.

1. **Exactly `VOTER_BASE_TOTAL` sequential records:** expect a successful load and clean election closure with no security-log entry.
2. **`VOTER_BASE_TOTAL + 1` records:** expect code `505` / `VOTER_BASE_OVERFLOW`, logged.
3. **IDs `1, 3`:** expect a malformed-record error for the gap, logged.
4. **IDs `2, 1`:** expect a malformed-record error for out-of-order IDs, logged.

## 🧾 Observed Outcome / Evidence
The supplied test-results report marks the related cases T08 (threshold already reached), T10 (overflow), and T11 (ID gap) as passing. T11 uses IDs `1` and `3` and reports malformed-file code `502` / `INVALID_ID`. The `2, 1` out-of-order case remains part of the verification plan above.

## 🔧 Implementation Impact
Validate the file's record count before checking IDs. For each in-range record, require its parsed ID to equal its one-based line number and remain at most `VOTER_BASE_TOTAL`. Keep the limit configuration-based in the loader, data dictionary, examples, and tests. Related implementation: `Constants.h`, `ElectionUtils.cpp`, and the vote-file data dictionary. Related test cases: T08, T10, and T11.

## 📎 Source Trace
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/Constants.h` — defines the configurable `VOTER_BASE_TOTAL`.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/ElectionUtils.cpp`, `isMalformedFile()` — checks overflow before record IDs and requires sequential IDs within the configured limit.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/User.cpp`, `recordVote()` — appends the provided next ID and sets the object's ID after a verified save.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/10__Updated-Test-Table.md`, T08, T10, and T11 — lists threshold, overflow, and gap test scenarios.
- User-supplied `C:\Users\erich\Downloads\Eric-Hepperle-CIS-251-Warren__Assmt-Test-Tables.gsheet.pdf`, T08, T10, and T11 — reports actual results for the threshold, overflow, and ID-gap cases.
