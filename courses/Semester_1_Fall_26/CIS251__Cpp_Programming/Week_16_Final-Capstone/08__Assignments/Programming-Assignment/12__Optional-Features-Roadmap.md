# 🗺️ Optional Features Roadmap

## ⏸️ Deferred Until Core Works

- **Cheat code:** If the final voter is "Rumplestiltskin", the Dwarves win even if the Elves led. Append "CHEATCODE 'Rumplestiltskin' APPLIED: Election stolen from Elves and given to Dwarves" only when it changes the outcome. The "final voter" is the last of `REGISTERED_VOTERS_TTL` (e.g., the 10th of 10, or the 20th of 20).
- **Fraud log:** The original idea was to log a name, using `<ctime>`, on the 3rd repeat vote attempt. It is now tied to the retry limit. A user gets 3 retries (4 tries total). On the 4th, warn that one more wrong attempt locks them out and logs possible voter fraud.
- **Fraud log format:** The first column is the date-time, formatted `dddd, MMMM D, YYYY | h:mm A`. The second column is the user's full name. The delimiter is `" | "` for easy Markdown and CSV conversion.
- **Admin User:** `Admin` is the only other special username. If `Admin` is the user, then he can view the current status and a report including the private variables, but without any write access.

## 🧩 Candidate Helpers

- **`join(delim, vector)`:** This is a custom helper for building delimited lines. It is worth writing if it is used for both vote records and the fraud log. Otherwise skip it.
- **Pipe validation:** Reject any name containing `|` and tell the user why.

## 📌 Decided Baseline

- **`User` fields:** Full name, party, voted-already flag, and ctime date-time voted.
- **Voter total:** Starts at 4 for testing. This allows a 2–2 tie, so a tie rule is still needed.
- **Name rule:** Exactly three words (first, middle, last), none a single character. "Abe M. Vagoda" and "Abe Vagoda" are both rejected.
- **Other items:** The results file is read-only after the winner is declared. `User` is a true class.

---


