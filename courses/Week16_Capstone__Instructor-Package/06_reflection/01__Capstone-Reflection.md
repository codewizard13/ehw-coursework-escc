# Capstone Reflection: Problem Solving, Trade-offs, and AI Oversight

> - - - - - -
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Project:** Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **Student Author:** Eric L. Hepperle
> - - - - - -

I enjoyed the design challenges and creative freedom in this project. I began with my own idea for a simple election simulator and made it a fictional contest between Elves and Dwarves, rather than using real political parties. Defining the basic workflow—one voter per run, validated choices, saved records, duplicate checks, and a clear closing threshold—was my first major problem-solving task.

At first, I wanted one `User` class and to keep the rest of the workflow in `main()`. When the admin diagnostic path took shape, I considered adding an `Admin` class that inherited from `User`. I decided against that because admin mode is a read-only diagnostic path, not a second kind of voter with different voter behavior. The final program uses `User`, `SystemMessage`, and `MalformedFileException` (which derives from `std::runtime_error`); utility functions handle validation and file operations, while `main()` coordinates the run. This gives the program focused responsibilities without adding an application-specific voter hierarchy.

I also weighed using one source file against a multi-file design. A single file would be easier to upload for AI review, but it would become harder to navigate as the program grew. The final layout separates the entry point, voter class, election utilities, messages, and constants. This makes responsibilities easier to find, although the declarations and implementations must stay aligned across files. I chose uppercase snake case for constants such as `VOTER_BASE_TOTAL` and lower camel case for functions and variables such as `hasVoted()` and `fullName`.

The “measure twice, cut once” idea applied to the blueprint. The more clearly I described the rules, loop and exit behavior, file formats, and failure policies, the more useful my implementation prompt became. Google AI Studio’s Gemini surprised me with its speed. I think of an AI assistant like a hound dog: give it a clear scent and direction, and it can find a solution quickly; _**give it vague instructions, and it can reach a plausible near-miss just as quickly.**_ Even with a detailed blueprint and supporting context, Gemini asked me to clarify decisions such as whether to use one file or several. Answering those questions helped me take responsibility for the design instead of treating generated code as automatically correct.

Testing reinforced that responsibility. The supplied results report shows 12 of 13 listed tests passing, but T09 failed: the expected tie-break winner was Elves, while the observed result was Dwarves. I kept the tie-break documented as unresolved due to time constraints. The current test set also has no explicit EOF case, which remains a useful follow-up. Input validation, guard clauses, saved-record checks, verified writes, and selected incident logging demonstrate basic **defensive-programming** and **information-security** ideas, but they do not make this a secure election system.

I learned that AI can accelerate implementation, but it cannot replace a clear specification, design judgment, or observed test evidence. My most important work was deciding what the program should do, evaluating trade-offs, checking the result against those decisions, and being honest about what still does not work.

- - - - - -

**🤖 AI transparency:** I used Perplexity to analyze the vote-data-flow design gap, VS Code Copilot to compare the blueprint with the original skeleton and help draft blueprint material, and Google AI Studio (Gemini) to critique the blueprint and generate the multi-file implementation from my requirements and prompt. I answered clarification questions and made the final decisions about scope, class structure, file policies, and deferring the tie-break. Copilot also helped refine this reflection against the project files. The supplied test report lists 12 of 13 tests as passing and T09 as failing; no explicit EOF test is listed. I do not claim the tie-break is fixed or that AI output alone verifies the program. See the [package AI assistance logs](../04_AI-Assistance-Logs/) and [test table](../03_tests/Eric-Hepperle-CIS-251-Warren__Assmt16-Capstone-Test-Table.gsheet.pdf).