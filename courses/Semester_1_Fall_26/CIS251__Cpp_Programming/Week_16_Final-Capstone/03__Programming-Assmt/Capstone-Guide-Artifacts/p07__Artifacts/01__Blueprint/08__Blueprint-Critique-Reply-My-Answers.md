<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🧐 Blueprint Critique Reply — My Answers: Google AI Studio

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **AI Assistant:** Google AI Studio
> - **Blueprint Critique date:** 2026-12-07, 6:20 am
> --- --- ---

> Below are my answers to Gemini's critique reply.  

# CORRECTIONS & CLARIFICATIONS & ANSWERS & DECISIONS:

- const MIN_NAME_PART_LENGTH = 2 // 2 chars min lengt
- const SECURITY_LOG_FILENAME = "security_log.txt"
- Whenever I ask you for suggestions, read as I don't know how to proceed, so give me suggestions with alternatives and briefly weigh pros and cons. Also, use up to 2 simple example case studies for illustration.
- Error messages should not be one-offs. Instead, they should be part of dict-type collection so they are reusable and quickly editable in a single location.
- Don't ask me any more questions and don't update any files, but present an update plan to me of what you plan to change, for my review and approval.
- Always prefer struct class over struct to help avoid naming collisions
- DECISION: PRIME DIRECTIVE: Load file as few times as possible. Whenever possible, load valid file in a mapped collection (vector?) and then refer to collection as the data source. This is rudimentary caching to improve performance + remove failure noded (multipel unnecessary file accessses). The file should be reread only after a change. Let's not overcomplicate this C++ intro course capstone project.

## 1.

- 1.01: Suggest a build-in trim() approach. Briefly weigh pros/cons.
- 1.02: Restrict to upper and lowercase letters and hyphen. Exclude all other punctuation in names
- 1.03: Max full name limit = 60; First Name max = 20 char, Last Name max = 40 char // that should handle most common names -- longer names should give an 'Sorry, but names can only be max 60 characters long'-type msg.

## 2.

- 2.01: Trigger exception and write to security log and display on screen. However, user fullName 'admin' is the only user who can see fully detailed errors, and read the whole file contents (read-only). Regular voters should receive a vague error message like 'Sorry, there is a problem with the voter record file. Please try again later' 

## 3.

- 3.01: Refer to previous trim() decision
- 3.02: For v1 it should implement the max tries loop for data input where typos and entry errors are anticipated (eg., name mpartes, voter choice letter, etc.)

## 4.

- 4.01: Yes. Let me clarify the desired decision flow:

IF count eq voter base total, that means the correct amount of voters have voted and voting ends
    Therefore, end the election and declare winner.
    If its a tie, then
        the second to last voters party wins. Rationale: all things being equal, whoever voted earliest out of the last two votes was the early bird who gets the worm [maybe streamline this explanation?]
    OTHERWISE, the party with the most votes wins.
    DECLARE WINNER & OUTPUT ELECTION RESULTS
OTHERWISE the election is still open

IN EITHER CASE, thank user for voting and close program

- 4.02: If there are >=VOTER_BASE_TOTAL+1 votes in the voter file, display an error like 'Sorry, we found irregularities with the vote record. Voting is closed while we sort this out. Please try again later', and log this incident to the "security_log.txt" as somethign like 'total votes recorded exceeds voter base'. If votes count == VOTER_BASE_TOTAL display message like 'the election has ended' and run display results. Don't log this to the security log.


## 5.

- 5.01.01: The program intent is to update/append the voter record file sequentially only -- no rand access insertions. No deletions from the file are ever allowed either. So, my original thought was if there were duplicate epochs, we could then compare the ID colum, which represents the defacto insertion order. But your question shows me that logic breaks when the file is malformed.

Decision: For robust checking/validation, I thik after user full name validation we should do an `if(!isMalformedFile(filename)) check and if the users is a normal voter we will just say something like 'sorry there is a problem with the voting records database ...' or 'Sorry, we found irregularities with the vote record. Voting is closed while we sort this out. Please try again later'. But for the admin user we'll say something more detailed like 'Malformed File Exception: [errorcode_int_num]: [Error description.]' ... We should create as a vector of arrays or structs -- maybe a custom systemMessage struct that can hold any messages and an associated code number?

Question: In variable naming, whats' the conventional C++ way to differentiate strings from structs? eg `strFruits` vs `strFruits`??

- 5.01.02: Clarify - This is a constant so the intent is that it will not change. Identify the use cases where this could be violated. Help me understand with examples.

## 6.

- 6.01: ID should be added to data dict. Its an unsigned int. Range 0 to 2xVOTER_BASE_TOTAL; its sequential record number, similar to MYSQL auto id. Persistence is that it is written to the vote record file, or clarify yourself.

## 7.

- 7.01: Please clarify with example use cases.
- 7.02: For both sub bullets, same question to you Gemini: Clarify the use cases where that would happen.
- 7.03: Gemini: Clarify the use cases where that would happen.

## 8.

- 8.01: ???
- 8.02: Compare pros/cons for me.
- 8.03: DECISION: loadUsers() reads and validates the vote record file. If not malformed, results are strored in a vector of user struct class instances. Use const ref filename arg?

## 9.

- 9.01: DECISION: loadUsers() should be renamed for clarity to something more like `loadVoteRecordFile(filename)` and assigned to users vector, maybe

voteRecords = loadVoteRecordsFile(filename) else throw exception that file could not be loaded/processed? I presume there might be an instance where the file is successfully read into the stream, but unable to be mapped to the users vector?

- 9.02: DECISION: Create an error state integer status table and use exceptions for admin user, but simple conditional error msg for normal users. Admin msgs will simple have a different int code start, eg normal msgs will initialize with 000, but admin msgs will begin with 500


## 10.

- 10.01: Exceptions + the custom error table I described earlier.
- 10.02: loadVoteRecordFile() if the file is empty I don't see how thats a problem - can you clarify with example use cases?
- 10.03: Suggestions?? Perhaps there is a built-in trim() function that differentiates/configure which whitespace chars get trimmed?


## 11.

- 11.01.05: mute based on earlier clarifications.
- 11.01.06: Yes. Strict match. Rationale: Nobody should ever be manually editing the voter records file. Party is selected by a/A or b/B -- the the program automatically writes the party name to the user object / records file with the correct formatting. Any other different capitalizations (eg, ELVES, eLves, elves, eLVEs, etc.) is suspect and should be logged to the security log.

## 12. For both of the sub-bullets: Suggestions?? Best/conventional practice? use case examples?


## 13. Suggestions?? Is something like 'Sorry, the program ended unexpectedly` sufficient??

NOTE: The Requirements-to-Tests Traceability Table is expected to change based on answers to the above questions, however make no changes to the table for now.










































