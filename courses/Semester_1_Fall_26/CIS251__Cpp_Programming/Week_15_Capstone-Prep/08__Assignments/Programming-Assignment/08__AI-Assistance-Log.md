## 🤖 AI Assistance Log

For the Week 15 milestone, I planned and documented the Simple Election Simulator. I used **Google AI Studio (Gemini)** as the plan reviewer, **Perplexity** as the main helper for drafting and checking the milestone documents, and **VS Code Copilot** as a secondary helper.


I used **Google AI Studio** to:


- Review my five plan documents (requirements, pseudocode, class/function plan, file plan, test plan) for ambiguities, invalid states, and missing boundary cases, and return 18 numbered findings.
- Flag real design gaps, including that `declareWinner()` needs the `users` vector and the newest vote, that `loadUsers` needs a way to build a `User` from saved fields, and that a 5th voter could still vote after 4.



I used **Copilot** to:


- Write its own compile skeleton, which I used only as a comparison point.
- Explain the difference between `castVote()` (stores the vote in the object) and `recordVote()` (writes it to the file).


I used **Perplexity** to:


- Compare Copilot's skeleton with mine, and review my rebuilt skeleton, which found the one-word `cin >>` name, the `getTotalVotes` `bool`-versus-4 comparison, and the `castVote` return values.
- Draft the eight milestone documents and explain `<sstream>` splitting, the `-1` check, the `isValidName` return types, and when to load `users`.
- Explain the `User.castVote()` compile error ("expected unqualified-id before '.' token"): `User` is a class name, not an object, so I created a `currentUser` instance.
- Build the inital test table, check expected results, and draft conventional commit messages.


I rejected or corrected several suggestions:


- **Names and rules:** I rejected renaming `users` to `voters` and discarded the Blueprint v1 names. I replaced the three-word name rule with two separate `getline` strings, `firstName` and `lastName`, and chose the second-to-last voter's party for ties.
- **Scope:** I corrected the claim that STL and `<algorithm>` were off limits, and I allowed `<sstream>`. I also cut the test set from 27 to 10 and merged redundant tests, and corrected a missing-file expectation, because the count is 1 after the first vote, not 0.
- **Copilot's skeleton:** I rebuilt my own skeleton instead of adopting Copilot's. Its `char` choice read accepts "AB" as `A`, and it has no retry loop.


I independently ran and verified the compile and test results, and made all final decisions. I am still reviewing the AI Studio findings, so their accept or reject decisions are not final yet.