Due Nov 29 11:59pm

20 points possible

# Week 15 Discussion - Capstone Preparation: Architecture, Integration, Documentation, and Demonstration

> What evidence will convince a reviewer that your final project reflects your own C++ understanding even though AI Studio was used?

**Requirements:** Post a substantive response of approximately 200-300 words by Thursday and reply constructively to at least two classmates by Sunday. When code is relevant, use a small code example and explain it in your own words. Cite/link any external source used.

**AI transparency:** If you use an AI assistant to brainstorm, disclose how you used it and identify at least one point you independently verified.


---

# MY ANSWER (DRAFT):

# 🗳️ My Answer

I think students should do their best to be transparent about their AI use, so I'm doing that here and will come back to it at the end. The best way I know to show a reviewer that my final project reflects my own C++ understanding, even though AI Studio helped, is a clear **incremental development log**, and if possible, a verbal walkthrough either by video or in-person. They should explain what I used AI for and what decisions I made.

## 📝 Keep an Incremental Development Log

A medium-detailed **incremental development log** shows what role I played and what role AI played. It follows my whole path:

- The original program concept.
- Planning and the first small implementation.
- Errors I hit, including failed fix attempts, and the final solutions.
- Any approaches I changed or compared, up to the final working code.

As a bonus, the log shows my thinking process, including why I accepted or rejected each AI suggestion.

## 🎥 Explain It in My Own Words

AI can write a convincing rationale for a student, so I think the most honest check of understanding is hearing me explain my code step by step, in my own voice. That's why I'm excited about the two-minute video in the Capstone Final.

## 🔍 Example: The `-1` Sentinel

For my simple election simulator, I wrote the first skeleton on paper, then used Perplexity and other assistants to find gaps. In a final review, Perplexity suggested that `getTotalVotes()` return `-1` when the votes file can't be opened or read. I don't know by heart yet how to detect an unreadable file, but I understand the purpose and where the check belongs. The implementation is outside the scope of this minimal skeleton.

```cpp
// main(): check the -1 sentinel BEFORE comparing to VOTER_BASE_TTL
int totalVotes = getTotalVotes(votesRecordFilename);
if (totalVotes == -1)
{
    cout << "Error: the voter records are damaged\n";
    return 1;
}
if (totalVotes == VOTER_BASE_TTL)
{
    declareWinner();
}

// Returns: 0 = file missing/empty; N = number of valid lines; -1 = malformed/unreadable
int getTotalVotes(string filename)
{
    // TODO: count lines in the file
    return 0;
}
```

I had already planned the `declareWinner()` comparison, but testing for `-1` first made sense. Even when code isn't my idea, I should understand it and push back when a suggestion doesn't make sense. I questioned this one, understood it better, and now agree we should add the check.

## 🤝 Transparency Matters

Being open about what AI did, and what I decided, is what makes my log, my video, and my code credible together.

**🤖 AI transparency:** I used Perplexity mainly to refine and tighten this discussion draft, and secondarily to explain the `-1` sentinel and review my skeleton. Google AI Studio (Gemini) was my primary plan reviewer, and Copilot gave explanations and a comparison skeleton. I rejected or several suggestions, such as renaming `users` to `voters` and adopting Copilot's skeleton. I wrote the code and made all final decisions myself. I verified the final results by running tests T01-T07 in the test plan.


### References:
-  

### #NOTES:
- 