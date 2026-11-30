## 🧹 Refresher: `cin.clear()` and `cin.ignore()`

These two calls fix a stuck input stream. Use them after a failed numeric read, such as typing `abc` when the program expects an `int`. Both are standard C++ that you've already seen in the course, so the assignment's "previously taught" rule isn't a problem.

## 🔍 What Goes Wrong Without Them

When you type letters where a number belongs, the read fails and `cin` enters a **fail state**. Every later read then does nothing until you reset it. The bad text also stays in the input buffer. Your retry loop would try to read the same text again, so it could fail instantly on every attempt. That would burn through `MAX_ATTEMPTS` without ever asking the user. [learn.modernagecoders](https://learn.modernagecoders.com/resources/cpp/input-output-and-formatting)

## 🛠️ The Two-Step Fix

1. `std::cin.clear();` resets the error flags so `cin` works again. [tutorialspoint](https://www.tutorialspoint.com/article/why-would-we-call-cin-clear-and-cin-ignore-after-reading-input-in-cplusplus)
2. `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');` throws away the rest of the bad line, including the newline. [cpp-next](https://cpp-next.com/blog/cin-in-cpp)

The order matters. Clear first, then ignore. `numeric_limits` needs `#include <limits>`. A shorter form, `std::cin.ignore(1000, '\n');`, also works. It skips at most 1000 characters, which is fine for a console project. [cpp-next](https://cpp-next.com/blog/cin-in-cpp)

## 🧪 Small Illustration

This is an unrelated example (a shelter "number of pets" prompt). It is not your code:

```cpp
int count = 0;                       // holds the number the user types
std::cout << "Pets: ";
if (!(std::cin >> count)) {          // true when the read failed
    std::cin.clear();                // step 1: reset the error flags
    std::cin.ignore(1000, '\n');     // step 2: discard the bad line
    std::cout << "Numbers only.\n";  // tell the user, then let the loop retry
}
```

- `std::cin >> count` tries to read an `int`. The expression gives a "failed" result when the user types letters.
- `!( ... )` flips that, so the `if` body runs only on failure.
- `cin.clear()` and `cin.ignore(...)` repair the stream.
- The message gives feedback, and your loop then counts that as one failed attempt.

## 🔗 How This Fits Your Retry Loop

Each loop pass should count a failure whether the input was the wrong type or a number outside the valid range. So the repair step belongs inside the failure path, before the next pass of the loop.

One related point is worth knowing for your name prompt. If you read a number with `cin >>` and then use `getline` for the name, a leftover newline can make `getline` return an empty string. A `cin.ignore(...)` right after the number read fixes that. If you read both values with `getline`, you can skip this problem. You can also read the candidate choice as a `std::string` and check it yourself. That avoids the fail state entirely.

## ✏️ Exercise

Without copying my example, write your own 5-line snippet for a different prompt. For example, ask for a favorite number from 1 to 5. It should detect a failed read, repair the stream, and print a message. Then answer in your own words: why does clear come before ignore?

## ❓ Check-In

1. Do you plan to read the candidate choice as an `int` (with the repair step) or as a `std::string` (with `getline`)?
2. Paste your snippet when you're ready, and I'll help you check it. Don't paste any compiler errors without the exact message.