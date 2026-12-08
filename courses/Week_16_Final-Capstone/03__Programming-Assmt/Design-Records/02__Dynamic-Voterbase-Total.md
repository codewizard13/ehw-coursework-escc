Decision ID: D02

Problem or ambiguity:
The data dictionary lists the persisted `id` range as 1 to
2 * VOTER_BASE_TOTAL. Rule 5 caps the file at VOTER_BASE_TOTAL records and
treats extra records as VOTER_BASE_OVERFLOW (505). The two limits do not
match. It was also unclear whether loadVoteRecordsFile should require
strictly sequential IDs or only increasing positive IDs.
VOTER_BASE_TOTAL is configurable (4 today, could be 209), so no limit may
be hard-coded.

Option A / Option B:
Option A: IDs must be strictly sequential (id == line number: 1, 2, 3, ...)
and within 1 to VOTER_BASE_TOTAL. The record count is checked first.
Option B: IDs only need to be positive, strictly increasing, and within
1 to 2 * VOTER_BASE_TOTAL. Gaps are allowed.

My choice and reason:
Option A. recordVote() always writes nextId, which is the last ID plus 1,
and the file is append-only. Any gap, repeat, or reorder therefore means
the file was edited or damaged. The check is simple to code and explain
(id == line number). The 2 * VOTER_BASE_TOTAL range is never reached,
because sequential IDs plus the record cap already limit IDs to
1 to VOTER_BASE_TOTAL. The record count is checked before the IDs, so a
file with too many records always reports 505 / VOTER_BASE_OVERFLOW.
Every limit is written in terms of VOTER_BASE_TOTAL, not the number 4.

Course concept / week:
Weeks 3-4 (decisions and loops): validation during a controlled load loop.
Weeks 5-7 (functions, strings, references): loadVoteRecordsFile fills the
users vector through a reference parameter.
Weeks 12-13 (files, vectors): load and validate text data under a stated
malformed-record policy.
Week 8 (classes): User keeps id at 0 until recordVote() succeeds.

Risk or trade-off:
- Strict checking rejects a file that was edited by hand, even if the
  edit was harmless.
- Rejection happens even when the remaining records are valid. This
  follows the guide's rule not to silently accept invalid data.
- The data dictionary row for id must be updated to
  1 to VOTER_BASE_TOTAL, or the spec and code will disagree.
- Existing examples that use 4 votes or the range 1-8 must be revised.

Test that will prove this decision works:
T__ (use VOTER_BASE_TOTAL, not the number 4):
- File with IDs 1..VOTER_BASE_TOTAL in order: loads. Expected: no error,
  election closes cleanly, no security log entry.
- File with VOTER_BASE_TOTAL + 1 records: expected 505 /
  VOTER_BASE_OVERFLOW, logged.
- File with IDs 1, 3 (gap): expected malformed-record error, logged.
- File with IDs 2, 1 (out of order): expected malformed-record error,
  logged.
Predict each result before running, then record the observed result
separately.