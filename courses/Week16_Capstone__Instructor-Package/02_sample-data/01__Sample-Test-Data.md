<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">


<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)


> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)


# 🗂️ Sample Data: Fictional Vote and Security Log Records


> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator


> - ### **Deliverable:** Sample data (fictional records) for the supporting submission ZIP


> - **Author:** Eric L. Hepperle
> - **Date Created:** 2026-12-08, 8:34pm
> --- --- ---


> This is one of many **artifacts** supporting the [AI Studio Capstone Guide PDF](../../../../01__Getting-Started/CIS_251_AI_Studio_Capstone_Guide.pdf) (aka, "_The Object-Oriented Blueprint & C++ Problem Solver_").


> - All names below are fictional. No real voter, student, or client data is used.
> - Examples assume `VOTER_BASE_TOTAL = 4`. Epochs are Unix timestamps for December 8, 2026, in CST (UTC-6).


## 📄 File Formats

**`votes_recorded.txt`**: one record per line, 6 pipe-delimited fields:

```
ID|dateVotedStr|timeVotedStr|voteEpoch|fullName|party
```

**`security_log.txt`**: one incident per line, 6 pipe-delimited fields:

```
EID|date|time|epoch|incidentType|details
```


## ✅ S01: Valid Closed Election (3 Elves, 1 Dwarves)

Use for the clean-close test (#8) and the persistence round trip.

```
1|December 8, 2026|9:00:00 am CST|1796742000|Ann Lee|Elves
2|December 8, 2026|9:05:30 am CST|1796742330|Bob Kay|Dwarves
3|December 8, 2026|9:12:45 am CST|1796742765|Cy Fox|Elves
4|December 8, 2026|9:20:10 am CST|1796743210|Di Roe|Elves
```

Expected winner: `Elves` (3 to 1).


## ⚖️ S02: Tie, Distinct Final Epochs

Use for tie-break test #9 (first half).

```
1|December 8, 2026|9:00:00 am CST|1796742000|Ann Lee|Elves
2|December 8, 2026|9:05:30 am CST|1796742330|Bob Kay|Dwarves
3|December 8, 2026|9:12:45 am CST|1796742765|Cy Fox|Elves
4|December 8, 2026|9:20:10 am CST|1796743210|Di Roe|Dwarves
```

Final two ballots are IDs 3 and 4. ID 3 has the earlier epoch, so the winner is `Elves`.


## ⚖️ S03: Tie, Equal Final Epochs

Use for tie-break test #9 (second half).

```
1|December 8, 2026|9:00:00 am CST|1796742000|Ann Lee|Elves
2|December 8, 2026|9:05:30 am CST|1796742330|Bob Kay|Dwarves
3|December 8, 2026|9:12:45 am CST|1796742765|Cy Fox|Elves
4|December 8, 2026|9:12:45 am CST|1796742765|Di Roe|Dwarves
```

Final two ballots share an epoch, so the smaller ID (3) is used. The winner is `Elves`.


## 🚨 S04: Overflow (5 Records)

Use for test #10 (expected code `505`, `VOTER_BASE_OVERFLOW`).

```
1|December 8, 2026|9:00:00 am CST|1796742000|Ann Lee|Elves
2|December 8, 2026|9:05:30 am CST|1796742330|Bob Kay|Dwarves
3|December 8, 2026|9:12:45 am CST|1796742765|Cy Fox|Elves
4|December 8, 2026|9:20:10 am CST|1796743210|Di Roe|Dwarves
5|December 8, 2026|9:31:00 am CST|1796743860|Ed Lin|Elves
```


## 🚨 S05: ID Gap

Use for test #11 (expected code `502`, `INVALID_ID`).

```
1|December 8, 2026|9:00:00 am CST|1796742000|Ann Lee|Elves
3|December 8, 2026|9:05:30 am CST|1796742330|Bob Kay|Dwarves
```


## 🚨 S06: Suspect Party Casing

Use for test #12 (expected code `504`, `SUSPECT_PARTY_CASING`).

```
1|December 8, 2026|9:00:00 am CST|1796742000|Ann Lee|elves
```


## 🔒 S07: Security Log After One Incident

Example of the expected `security_log.txt` after a duplicate vote attempt on S01 (test #4 style).

```
1|December 8, 2026|9:35:00 am CST|1796744100|DUPLICATE_VOTE_ATTEMPT|Attempted duplicate vote by Ann Lee
```


## 🧪 Usage Notes

- Copy a sample into `votes_recorded.txt` before a test. Never test on your only copy.
- Delete `security_log.txt` before each test so `EID` starts at `1`.
- Samples S01 to S06 map to tests #8 to #12. The full expected results are in the test table.
