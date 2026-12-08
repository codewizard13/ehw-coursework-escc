# 🗂️ AI Assistance Logs — Index

This index records candidate AI-assistance events found in the text files under
`03__Programming-Assmt`. Dates and event order come from those files; no
additional dates, test results, or decisions have been inferred.

## 📋 Exchange Index

| Number | Date | Tool | Purpose | Decision | Evidence status | Source file(s) |
|---|---|---|---|---|---|---|
| 01 | Date not recorded; appears before 2026-12-06 entries | Perplexity (planned) | Clarify how `declareWinner()` receives loaded and newly recorded votes | UNDETERMINED; whether the question was sent is unconfirmed | Planned question only; no prompt or response saved | `../04__Incremental-Dev-log.md` |
| 02 | 2026-12-06, 5:17 am | VS Code Copilot | Find blueprint/skeleton misalignments | Accepted and revised blueprint based on documented alignment work | Prompt and pasted response excerpt saved; no test output | `../04__Incremental-Dev-log.md`, `../100__Election-Sim.cpp` |
| 03 | 2026-12-06, 3:32 pm | VS Code Copilot | Generate Blueprint v1 | UNDETERMINED; later review/edits are documented, initial disposition is not | Tool use and output file noted; prompt and raw response missing | `../04__Incremental-Dev-log.md`, `../05__Blueprint__v1.md` |
| 04 | 2026-12-06, 4:35 pm | Google AI Studio | Critique blueprint ambiguities, invalid states, and boundary cases | UNDETERMINED item by item; answers were later recorded | Prompt, critique, and proposed test table saved; no executed test results | `../06__Blueprint-Critique-Prompt.md`, `../07__Blueprint-Critique-Reply.md`, `../08__Blueprint-Critique-Reply-My-Answers.md` |
| 05 | 2026-12-07, 6:20–6:27 am | Gemini / Google AI Studio | Review student answers and propose Blueprint v2 updates | Accepted recommendations for prompt preparation; implementation not shown | Student answers and AI response saved; no tests recorded | `../08__Blueprint-Critique-Reply-My-Answers.md`, `../09__Blueprint-Critique-Reply-Round-2.md`, `../10__Blueprint-Critique-Reply-My-Answers-Round-2.md` |
| 06 | 2026-12-07, 7:33 pm | Gemini / Google AI Studio | Generate a detailed Copilot prompt for Blueprint v2 | UNDETERMINED whether the generated prompt was used or accepted | User request and generated prompt saved; no v2 output or test results found | `../10__Blueprint-Critique-Reply-My-Answers-Round-2.md` |

## 🔢 Count Check

- Candidate records: **6**, against the minimum of **5** exchanges.
- Five entries document or assert assistant use; four have saved prompt/response
  content, while the initial Blueprint v1 generation is only noted in the
  development log. Entry 01 is a planned question and is not confirmed as an
  exchange.
- The evidence supports five assistant-use events provisionally, but the
  missing Blueprint v1 prompt/response limits what can be independently
  reviewed.

## ✅ Coverage Check

- **At least one accepted suggestion:** Yes. The alignment work following
  Copilot's review is recorded, and the round-two answer explicitly says,
  “I agree to all your recommended options.”
- **At least one rejected suggestion:** Missing. No source clearly identifies a
  specific AI suggestion as rejected.
- **At least one real AI-generated logic error corrected and retested:** Missing.
  The files contain no complete expected-versus-observed mismatch, student
  correction, and successful retest record attributable to AI output.

## 🧩 Gaps List

### Log 01

- [ ] Supply the date and confirm whether the planned Perplexity question was
  sent.
- [ ] Supply the prompt, response, decision, verification method, and any change
  or test resulting from the exchange.

### Log 02

- [ ] Supply any independent test or verification result for the blueprint-to-
  source alignment, if one was performed.
- [ ] Confirm the disposition of Copilot recommendations without a documented
  follow-up: UNDETERMINED whether each was accepted, rejected, or revised.

### Log 03

- [ ] Supply the original Copilot prompt and raw Blueprint v1 response, if
  available.
- [ ] Supply the student's reason for requesting the initial draft and the
  change instructions used during review, if recorded elsewhere.
- [ ] Confirm whether the initial generated blueprint was accepted, rejected,
  or revised and how its accuracy was checked.
- [ ] Identify any affected requirement/test and supply test or verification
  results tied to this generation.

### Log 04

- [ ] State which specific critique recommendations were accepted, rejected, or
  revised when the answers were prepared.
- [ ] Supply any test execution and expected-versus-observed results; the
  critique's proposed test cases are not test observations.

### Log 05

- [ ] Supply any implementation or test evidence showing which round-two
  recommendations were applied after the update plan was approved.

### Log 06

- [ ] Confirm whether the generated prompt was used or accepted.
- [ ] Supply the resulting Blueprint v2 and any review or test evidence, if
  generated.

## 🔎 Possible Exchanges I Did Not Record

- The Perplexity clarification is explicitly planned in the development log,
  but no completed interaction is shown.
- The development log says Copilot generated Blueprint v1, but the original
  prompt and raw response are absent.
- The log discusses compiler warnings and a `filename` parameter change. It
  does not say that an AI assistant was involved in that investigation.
- Questions about `clear()` versus `reset()`, destructors, and consolidating
  blueprints appear in planning notes, but no corresponding prompt/response is
  saved.
- The misalignment report and the C++ TODO comment describe the tie outcome
  differently. The files do not establish this as an AI-caused runtime failure
  with an expected result, observed result, correction, and retest.
- The course checklist asks for a real AI logic error and correction, but no
  qualifying expected-versus-observed test record was found in the reviewed
  text files.
