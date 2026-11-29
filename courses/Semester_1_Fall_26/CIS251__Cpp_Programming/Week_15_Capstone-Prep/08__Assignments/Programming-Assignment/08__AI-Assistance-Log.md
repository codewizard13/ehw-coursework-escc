# 🤖 AI Assistance Log (Incremental):

## 1.

I wrote the pseudocode algorithm by hand and chose the Election Simulator concept, its rules, the cheat code, and the optional fraud log. I also drafted the original "Initial Design and Planning" stub. I used **Perplexity** to:

- Expand and complete that stub into a full "Initial Design and Planning" section, based on my pseudocode.
- Restructure that section into its own `Design-and-Planning.md`, with clearer sections and a list of changes.
- Add an Inputs and Outputs section, then regroup it into console inputs, console outputs, files, constants, and initialized variables.
- Flag open design issues in my draft: whether to allow odd voter totals, and that standard C++ cannot truly lock `election_results.txt` as read-only.

Perplexity proposed names and starting values for several initialized variables (`choice`, vote counts, percentages, winner, success flag). I treat those as suggestions and will rename the ones I decide to use to match my code. I also declined to set a value for `REGISTERED_VOTERS_TTL` until I decide the odd-versus-even question. I'm leaning toward starting with a 4 person voter base for easy testing.

I reviewed the output against my pseudocode and made all design decisions. No code has been generated yet. I will do all implementation, compilation, and testing myself.


---

## 2.

...