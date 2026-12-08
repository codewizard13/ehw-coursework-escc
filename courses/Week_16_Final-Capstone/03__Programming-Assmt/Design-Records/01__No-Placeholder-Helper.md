Decision ID: D__  (use your next number, for example D04)

Problem or ambiguity:
Some output mixes fixed wording with runtime values: the winner party and
tally, MalformedFileException details, and admin file headings. Rule: all
messages come from the centralized SystemMessage dictionary. It was unclear
whether dynamic output needs a helper (placeholder substitution or
prefix/suffix composition) so that main() and business functions contain no
literal strings at all.

Option A / Option B:
Option A: SystemMessage templates use placeholders (for example "{party}"
and "{count}"), and a helper function substitutes values. A variant is to
store prefix and suffix fragments and compose them in code.
Option B: Store full sentences and labels in SystemMessage. Print dynamic
values directly with cout and allow small literal separators and units
(": ", " - ", " votes", "|", "\n") in code.

My choice and reason:
Option B. Placeholder substitution and message composition go beyond the
string handling we have studied, and they add a helper and more edge cases
to an already complex project. Small literals are cheap on a small local
console program. Wording that users read still lives in one table, so the
single-source-of-truth goal is mostly kept. Rule: full sentences,
prompts, errors, and headings come from SystemMessage. Only separators,
units, punctuation, and line breaks may be literals in code.

Course concept / week:
Weeks 5-7 (functions, strings, references): keep functions focused and
avoid unnecessary string-manipulation helpers.
Week 8 (classes and encapsulation): SystemMessage holds code, audience,
and message.
Weeks 9-11 (OOP choices and errors): use exceptions only where justified.
Weeks 14-15 (AI and integration): reject unnecessary AI-suggested
complexity.

Risk or trade-off:
- A few literals remain in main() and business functions, so the
  "no literal strings anywhere" goal is not fully met.
- Changing the wording of a unit (for example " votes") means editing
  code, not the table.
- Dynamic output is built from separate pieces, so a message's wording
  and its values must be kept in the right order by hand.
- Mitigation: ask the AI to list every literal it used during its
  ambiguities step, and reject any that are full sentences.

Test that will prove this decision works:
T__ : Close the election with 4 valid votes and run the program.
Expected (predicted before running): the winner line is built from a
SystemMessage label plus the party, tally, and short literals, for
example "Winner: Elves - 3 votes".
Check: search the source for string literals in main() and business
functions. Only separators, units, and newlines are allowed. No full
sentence or user-facing wording appears outside buildSystemMessages().
Also confirm the MalformedFileException and admin heading output follow
the same rule.