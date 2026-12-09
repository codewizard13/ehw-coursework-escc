| # | Scenario | Input / Setup | Expected Result |
|---|---|---|---|
| T01 | Valid vote, first run | Delete `votes_recorded.txt` & `security_log.txt`; input `Jane`, `Doe`, `A` | Prints `151` + `Elves`. `votes_recorded.txt` has `1\|date\|time\|epoch\|Jane Doe\|Elves`. No `security_log.txt` created. |
| T02 | Name validation & single internal hyphen | `J4ne`, then `Valerie`, then `Russell-Clausell`, then `A` | First attempt prints `103`. `Valerie Russell-Clausell` accepted (`-Jane`, `Ann--Marie`, `Jane-` rejected). |
| T03 | Name retries exhausted | `1`, `2`, `3` at first-name prompt | Prints `103` three times, then `104`, exits with no ballot and no file write. |
| T04 | Duplicate voter | `jane`, `DOE` after `Jane Doe` is in `votes_recorded.txt` | `DUPLICATE_VOTE_ATTEMPT` appended to `security_log.txt`; prints `105`; exits with no ballot. |
| T05 | Ballot trim and case | Valid name, then `  b  ` | Accepted as `Dwarves`; prints `151` + `Dwarves`. |
| T06 | Ballot retries exhausted | Valid name, then `x`, `1`, `""` | Prints `107` three times, then `150`; exits with no record written. |
| T07 | Write failure | Set `votes_recorded.txt` read-only (`attrib +R votes_recorded.txt`); vote as new user | `WRITE_FAILURE` appended to `security_log.txt`; prints `156`; `votes_recorded.txt` unchanged. |
| T08 | Clean close at `VOTER_BASE_TOTAL` | File has records `1..4` (`VOTER_BASE_TOTAL = 4`): 3 `Elves`, 1 `Dwarves`, all names distinct. Run with a valid new name not in the file (`Pat`, `Lee`) and no ballot input. | Prints `152` (closed), then `159` with tally (`Elves 3, Dwarves 1`), then `153` (majority winner: `Elves`). Exits with no ballot prompt. `votes_recorded.txt` is byte-for-byte unchanged. `security_log.txt` is not created or changed. |
| T09 | Tie-break (`voteEpoch` then `id`) | `VOTER_BASE_TOTAL` records tied (`Elves` == `Dwarves`), final two epochs distinct | Distinct epochs: selects earlier of final two by `voteEpoch`. |
| T10 | Overflow | Delete `security_log.txt`. `VOTER_BASE_TOTAL + 1` (5) valid sequential records (`1–5`). Run with a valid new name (`Pat`, `Lee`). | Exception code `505`. `security_log.txt` gets `1\|date\|time\|epoch\|VOTER_BASE_OVERFLOW\|<details>`. Prints `155`. No ballot prompt. `votes_recorded.txt` unchanged. |
| T11 | ID gap | Delete `security_log.txt`. 2 records with IDs `1` and `3`. Run with a valid new name (`Pat`, `Lee`). | Exception code `502`. `security_log.txt` gets `1\|date\|time\|epoch\|INVALID_ID\|<details>`. Prints `155`. No ballot prompt. `votes_recorded.txt` unchanged. |
| T12 | Suspect party casing | Delete `security_log.txt`. 1 record with party `elves`. Run with a valid new name (`Pat`, `Lee`). | Exception code `504`. `security_log.txt` gets `1\|date\|time\|epoch\|SUSPECT_PARTY_CASING\|<details>`. Prints `155`. No ballot prompt. `votes_recorded.txt` unchanged. |
| T13 | Admin read-only view | Enter `ADMIN` at first-name prompt (with valid `votes_recorded.txt`) | Skips last-name prompt, prints `500`-series diagnostic + raw contents of both files, makes **no** writes to `security_log.txt`. |

## Other Optional Tests We Could Do Later

| # | Scenario | Input / Setup | Expected Result |
|---|---|---|---|
| T14 | Tie-break (`voteEpoch` then `id`) equal epochs | `VOTER_BASE_TOTAL` records tied (`Elves` == `Dwarves`), final two epochs equal | Equal epochs: selects smaller `ID` of final two. |
| T15 | Admin, malformed | Enter `ADMIN` at first-name prompt (with malformed `votes_recorded.txt`) | Skips last-name prompt, prints `500`-series diagnostic + raw contents of both files, makes **no** writes to `security_log.txt`. |
| T16 | Admin, overflow | Enter `ADMIN` at first-name prompt (with overflow `votes_recorded.txt`) | Skips last-name prompt, prints `500`-series diagnostic + raw contents of both files, makes **no** writes to `security_log.txt`. |
