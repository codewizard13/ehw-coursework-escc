Due Nov 29 11:59pm

20 points possible

# Week 15 Discussion - Capstone Preparation: Architecture, Integration, Documentation, and Demonstration

> What evidence will convince a reviewer that your final project reflects your own C++ understanding even though AI Studio was used?

**Requirements:** Post a substantive response of approximately 200-300 words by Thursday and reply constructively to at least two classmates by Sunday. When code is relevant, use a small code example and explain it in your own words. Cite/link any external source used.

**AI transparency:** If you use an AI assistant to brainstorm, disclose how you used it and identify at least one point you independently verified.


---

# MY ANSWER (DRAFT):

For me, I think a clear notes document as a project supplement about what you used AI for and what decisions/actions you took is a great tool to help convince a reviewer that my final project reflects my own C++ understanding even though AI Studio was used as a helper.

Detailing what role you played and what role AI played, I've learned in this course, can be most effectively captured by keeping a semi-detailed **incremental development log**. Incremental means it shows your whole experience from original program concept, to planning, to initial small implementation, what errors you ran into-failed/insufficient fix attempts, and final solutions, to ... etc ... to final deliverable working code ... step by step. If you change or evaluate different approaches, that is noted in the doc.

Also, another thing is being able to explain on a video step by step how your code works -- In this day where AI can even write and conceive a good sounding rationale/essay/reasoning for you, the most honest way to know if somebody really understands (and therefore, corroborrrate by inference how much input the student/programmer actually did) is, I think, by hearing them explain it from their own mouths. That's why I'm excited about the 2 minute video requirement for the Capstone Final.

Example - for my Capstone project I chose to create simple election simulator. I came up with the original concept and coded the first skeleton on paper first, then used Perplexity and other assistants to help me refine my understanding and identify and gaps??? Ona final review, Perplexity suggested I use a -1 in my `getTotalVotes()` function if the votes file cannot be opened for reading or cannot be read for any reason. Although I don't 100% understand how to determine in the function when a file open can't be read and should return -1, but I understand the purpose for it and where it should go conceptually, and that's a headstart when it comes time to actually implement that check in the code. But that is out-of-scope for this skeleton project. Here's the relevant code snippets showing the function and one ...

```cpp
// 
int main() {

    // ...

  // [RELEVANT COMMENT]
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

    // ...

    return 0;
}

// ...

// Returns: 0 = file missing/empty; N = number of valid lines; -1 = malformed/unreadable
int getTotalVotes(string filename)
{
  // TODO: count lines in the file
  cout << "Getting total votes code goes here ...\n";
  return 0;
}
```

Originally, I had the if totalVotes ... declareWinner() comparison already figured out. But Perplexity's advice about testing for the -1 sentinel value made total sense. Even if you have code you didn't come up with, you should understand what it is doing and wrestle with/pushback on AI when it suggests things that don't make sense. That's what I did and now I agree that we should implement this safety / malformed file check becuse I understand much more the better dued.

[Summarize with something about 'transparency' and ensure developer transparency is mentioned early so this point is a callback at the end]


# AI-ASSISTED DRAFT:

A clear notes document is the best way I know to show a reviewer that my final project reflects my own C++ understanding, even though AI Studio helped. It should say what I used AI for and what decisions I made. I'm being open about my AI use from the start, and I'll come back to that at the end.

## 📝 Keep an Incremental Development Log

A medium-detailed **incremental development log** shows what role I played and what role AI played. It follows the whole path:

- The original program concept.
- Planning and the first small implementation.
- Errors I hit, including failed or insufficient fix attempts, and the final solutions.
- Any approaches I changed or compared, up to the final working code.

As a bonus, the log shows my thinking proce4ssss also ... blah

## 🎥 Explain It in My Own Words

AI can now write a convincing rationale or essay for a student. So the most honest check of real understanding is hearing someone explain their code step by step, in their own voice. That also helps backup there assertiions about how much of the work was theirs. That's why I'm excited about the two-minute video in the Capstone Final.

## 🔍 Example: The `-1` Sentinel

My Capstone project is a simple election simulator. I came up with the concept and wrote the first skeleton on paper. Then I used Perplexity and other assistants to refine my understanding and find gaps.

In a final review, Perplexity suggested that `getTotalVotes()` return `-1` when the votes file can't be opened or read for any reason. I don't know by-heart yet how to detect an unreadable file inside the function. I do understand the purpose and where the check belongs. That gives me a head start for the real implementation, which is outside the scope of this minimal skeleton project.

Here are the relevant snippets:

```cpp
int main() {

    // ...

    // -1 is a sentinel: check it BEFORE comparing to VOTER_BASE_TTL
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

    // ...

    return 0;
}

// ...

// Returns: 0 = file missing/empty; N = number of valid lines; -1 = malformed/unreadable
int getTotalVotes(string filename)
{
    // TODO: count lines in the file
    cout << "Getting total votes code goes here ...\n";
    return 0;
}
```

I had already worked out the `if totalVotes ... declareWinner()` comparison myself. But Perplexity's point about testing for the `-1` sentinel first made sense. Even when code isn't my idea, I should understand what it does. I should also push back when AI suggests something that doesn't make sense. I questioned this suggestion, understood it better, and now agree we should add the safety check for a malformed file.

## 🤝 Transparency Matters

Being open about what AI did, and what I decided, is what makes the log, the video, and the code credible together.

**🤖 AI transparency:** I used Google AI Studio (Gemini) as my primary plan reviewer. I used Perplexity to refine my skeleton, explain concepts such as the `-1` sentinel, and organize and refine the wording of this post. I used Copilot for explanations and a comparison skeleton. I rejected or changed several suggestions, including renaming `users` to `voters`. I did not adopt Copilot's skeleton. I wrote the code and made all final decisions myself. I verified the final results in the test plan by running tests 1-7.

### References:
-  

### #NOTES:
- 