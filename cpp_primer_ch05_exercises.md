# C++ Primer Chapter 5 Exercises

## Ex 5.1
* **Exercise:** What is a null statement? When might you use a null statement?
* **Solution:**

A null statement is a statement that does nothing (`;`). It is useful when the language syntax requires a statement, but the program's logic does not need one.

---

## Ex 5.2
* **Exercise:** What is a block? When might you use a block?
* **Solution:**

A block (compound statement) is a sequence of statements enclosed by curly braces (`{}`) that is treated as a single statement. Statements inside a block are executed sequentially. It is used when the syntax requires a single statement, but the program logic requires executing multiple statements.

---

## Ex 5.3
* **Exercise:** Use the comma operator to rewrite the `while` loop from Section 1.4.1 so that it no longer requires a block. Explain whether this rewrite improves or diminishes the readability of this code.
* **Solution:**

```cpp
while (val <= 10) sum += val, ++val;
```

It diminishes readability because it is not immediately clear at a glance which statements are executed sequentially inside the `while` loop, and there is no room to add inline comments for individual statements.

---

## Ex 5.4
* **Exercise:** Explain each of the following examples, and correct any problems you detect.
  * `(a) while (string::iterator iter != s.end()) { /* . . . */ }`
  * `(b) while (bool status = find(word)) { /* . . . */ } if (!status) { /* . . . */ }`
* **Solution:**

* **(a)** `while (string::iterator iter != s.end()) {/*...*/}`
  * Because `iter` is newly defined on every iteration (and is not even initialized), it can never reach the termination condition `s.end()`.
  ```cpp
  string::iterator iter = s.begin();
  while (iter != s.end()) { /*...*/ ++iter; } // Increment iter on the last line of the block scope.
  ```

* **(b)**
  ```cpp
  while (bool status = find(word)) {/*...*/}
  if (!status) {/*...*/}
  ```
  * `status` is only in scope inside the `while` statement; the `if` statement must be placed inside the `while` block (or `status` must be declared outside the loop).

---

## Ex 5.5
* **Exercise:** Using an `if–else` statement, write your own version of the program to generate the letter grade from a numeric grade.
* **Solution:**

```cpp
#include <iostream>a
#include <vector>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::vector; using std::string;

int main(){
    const vector<string> table = {"F", "D", "C", "B", "A"}; // Does not include "A++".

    unsigned grade = 0;
    cin >> grade;
    
    string lettergrade;

    if (grade != 100) {
        if (grade >= 60){
            lettergrade = table[(grade - 50)/10];
            if (grade % 10 >= 3) {
                if (grade % 10 > 7){
                    lettergrade += "+"; // Scores from 98 to 100 all receive A+.
                }
            }
            else{
                lettergrade += "-";
            }
        }
        else{
            lettergrade = table[0];
        }
    }
    else {
        lettergrade = table[4] + "+"; // Directly append "+" for a score of 100.
    }

    cout << lettergrade << endl;

    return 0;
}
```
> **[Correction]:** In the original code snippet, an opening brace `{` was missing after `if (grade % 10 >= 3)`, causing a mismatched closing brace `}` before `else { lettergrade += "-"; }`. The missing opening brace has been added so the code compiles properly.

---

## Ex 5.6
* **Exercise:** Rewrite your grading program to use the conditional operator in place of the `if–else` statement.
* **Solution:**
[TODO]

---

## Ex 5.7
* **Exercise:** Correct the errors in each of the following code fragments:
  * `(a) if (ival1 != ival2) ival1 = ival2 else ival1 = ival2 = 0;`
  * `(b) if (ival < minval) minval = ival; occurs = 1;`
  * `(c) if (int ival = get_value()) cout << "ival = " << ival << endl; if (!ival) cout << "ival = 0
";`
  * `(d) if (ival = 0) ival = get_value();`
* **Solution:**

* **(a)** A semicolon `;` is missing after `ival1 = ival2`.
* **(b)** `occurs = 1;` is placed outside the `if` statement (it should be grouped inside a `{}` block with `minval = ival;`).
* **(c)** The condition of the first `if` already evaluates to `true` if `get_value()` returns a nonzero value and `false` if `0`, and `ival` goes out of scope after the first `if`. Using `else` instead of `if (!ival)` fits the control flow properly.
* **(d)** Assigning `0` to `ival` causes the `if` condition to always evaluate to `false`.
  ```cpp
  if (ival == 0)
      ival = get_value();
  ```

---

## Ex 5.8
* **Exercise:** What is a "dangling `else`"? How are `else` clauses resolved in C++?
* **Solution:**

In nested `if` statements, the problem of determining which `if` a particular `else` matches is called a **dangling `else`**. C++ resolves this with the rule that an `else` is matched with the closest preceding unmatched `if`. To avoid ambiguity, explicitly define the scope of each conditional branch using curly braces `{}`.

---

## Ex 5.9
* **Exercise:** Write a program using a series of `if` statements to count the number of vowels in text read from `cin`.
* **Solution:**

```cpp
#include <iostream>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::string;

int main() {
    unsigned a_cnt = 0, e_cnt = 0, i_cnt = 0, o_cnt = 0, u_cnt = 0, other = 0;

    char input = '\0';

    while (cin >> input) {
        if (input == 'a') {
            ++a_cnt;
        }
        else {
            if (input == 'e') {
                ++e_cnt;
            }
            else {
                if (input == 'i') {
                    ++i_cnt;
                }
                else {
                    if (input == 'o') {
                        ++o_cnt;
                    }
                    else {
                        if (input == 'u') {
                            ++u_cnt;
                        }
                        else {
                            ++other;
                        }
                    }
                }
            }
        }
    }

    cout << a_cnt << " " << e_cnt << " " << i_cnt << " " << o_cnt << " " << u_cnt
         << " " << other << endl;

    return 0;
}
```

---

## Ex 5.10
* **Exercise:** There is one problem with our vowel-counting program as we've implemented it: It doesn't count capital letters as vowels. Write a program that counts both lower- and uppercase letters as the appropriate vowel.
* **Solution:**

Simply stack both uppercase and lowercase `case` labels together, such as:
```cpp
case 'A': case 'a':
    ++aCnt;
    break;
```

---

## Ex 5.11
* **Exercise:** Modify our vowel-counting program so that it also counts the number of blank spaces, tabs, and newlines read.
* **Solution:**

Add `case` labels for `' '`, `'	'`, and `'
'` (and use `std::noskipws` or `cin.get()` so whitespace characters are not skipped).

---

## Ex 5.12
* **Exercise:** Modify our vowel-counting program so that it counts the number of occurrences of the following two-character sequences: `ff`, `fl`, and `fi`.
* **Solution:**

```cpp
#include <iostream>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::string;

int main() {
    unsigned ff = 0, fl = 0, fi = 0;
    char input = '\0';

    while (cin >> input){
        if (input == 'f'){
            cin >> input;
            switch (input){
                case 'f':
                    ++ff; break;
                case 'l':
                    ++fl; break;
                case 'i':
                    ++fi; break;
            }
        }
    }

    cout << ff << " " << fl << " " << fi << endl;

    return 0;
}
```
> **[Correction]:** Note that if the input contains `"fff"`, the inner `cin >> input;` consumes the second `'f'`, causing the outer loop to skip checking the overlapping `"ff"` pair starting at the second `'f'`. Tracking the previous character in a separate variable handles overlapping sequences cleanly.

---

## Ex 5.13
* **Exercise:** Each of the programs in the highlighted text on page 184 contains a common programming error. Identify and correct each error.
* **Solution:**

* **(a)** `break;` is missing in the `case` branches.
* **(b)** Jumping from outside the scope of an initialized variable (i.e., before its declaration) into its scope (such as in `default:`) is illegal.
* **(c)** Because the comma operator evaluates and yields its right-hand operand, `case 1, 3, 5, 7, 9:` is equivalent to writing `case 9:` (and similarly `case 10:` for the even branch); each value needs its own `case` label.
* **(d)** [TODO]
> **[Correction]:** For **(d)**, the issue in the textbook is that `case` labels must be constant expressions (`constexpr`), whereas `ival`, `jval`, and `kval` are non-`const` variables.

---

## Ex 5.14
* **Exercise:** Write a program to read `string`s from standard input and look for duplicated words. The program should find places in the input where one word is followed immediately by itself. Keep track of the largest number of times a single repetition occurs and which word is repeated. Print the maximum number of duplicates, or else print a message saying that no word was repeated.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::vector; using std::string;

int main() {
    // Read strings from standard input, store them in svec.
    vector<string> svec;
    string input;
    while (cin >> input) {
        svec.push_back(input);
    }

    // max_repeat counts the largest number of times a single repetition occurs.
    // current_repeat counts the number of times current word occurs.
    unsigned max_repeat = 0, current_repeat = 1;

    // most tracks the word that occurred largest number of times in a row.
    // before tracks the word occurred right before the current word.
    string most;
    string before;

    // Set up a control variable for the while loop.
    decltype(svec.size()) index = 0;

    while(index != svec.size()){
        if (svec[index] == before){
            ++current_repeat;
            if (current_repeat > max_repeat){
                max_repeat = current_repeat;
                most = svec[index];
            }
        }
        else {
            current_repeat = 1;
        }
        before = svec[index];
        ++index;
    }

    if (max_repeat < 2) {
        cout << "No word was repeated." << endl;
    }
    else {
        cout << most << " occurred " << max_repeat << " times." << endl;
    }

    return 0;
}
```

---

## Ex 5.15
* **Exercise:** Explain each of the following loops. Correct any problems you detect.
  * `(a) for (int ix = 0; ix != sz; ++ix) { /* . . . */ } if (ix != sz) // . . .`
  * `(b) int ix; for (ix != sz; ++ix) { /* . . . */ }`
  * `(c) for (int ix = 0; ix != sz; ++ix, ++sz) { /* . . . */ }`
* **Solution:**

* **(a)** Because `ix` is only in scope inside the `for` loop, it cannot be accessed after the loop finishes. Either declare `ix` before the `for` loop, or move the `if` statement inside the `for` loop's body.
* **(b)** `ix` is uninitialized, and the init-statement is missing inside the `for` header (missing semicolon).
  ```cpp
  for (int ix = 0; ix != sz; ++ix) {/*...*/}
  ```
* **(c)** If `sz` is incremented alongside `ix` (`++ix, ++sz`), the loop will never reach its termination condition (`ix == sz`) unless `ix == sz` was already true initially; remove `++sz` from the expression.

---

## Ex 5.16
* **Exercise:** The `while` loop is particularly good at executing while some condition holds; when we need to read values until end-of-file, for example. The `for` loop is generally thought of as a step loop: An index steps through a range of values in a collection. Write an idiomatic use of each loop and then rewrite each using the other loop construct. If you could use only one loop, which would you choose? Why?
* **Solution:**

If I could only use one, I would choose the `for` loop. A `for` loop allows you to define a control variable scoped strictly inside the loop, or define the control variable outside and leave the init-statement as a null statement. In contrast, a `while` loop forces you to define the control variable outside the loop. Considering that parts of the header can be omitted, the `for` loop offers much greater flexibility.

---

## Ex 5.17
* **Exercise:** Given two `vector`s of `int`s, write a program to determine whether one `vector` is a prefix of the other. For `vector`s of unequal length, compare the number of elements of the smaller `vector`.
* **Solution:**

Note that this program always evaluates to `True` if either `ivec1` or `ivec2` is an empty `vector`.

```cpp
#include <iostream>
#include <vector>

using std::vector;
using std::cout; using std::cin; using std::endl;

int main() {
    vector<int> ivec1;
    vector<int> ivec2;
    int input = 0;

    cout << "input for ivec1 (enter q and press Enter to finish): " << endl;

    while (cin >> input) {
        ivec1.push_back(input);
    }

    cin.clear(); cin.ignore();

    cout << "input for ivec2 (enter q and press Enter to finish): " << endl;

    while (cin >> input) {
        ivec2.push_back(input);
    }

    for (decltype(ivec1.size()) index = 0;
         index != ivec1.size() && index != ivec2.size();
         ++index)
    {
        if (ivec1[index] != ivec2[index]) {
            cout << "False (none of the vectors is a prefix of the other)" << endl;
            return 0;
        }
    }

    if (ivec1.size() == ivec2.size()) {
        cout << "True (ivec1 equals ivec2)" << endl;
    }
    else {
        if (ivec1.size() > ivec2.size()){
            cout << "True (ivec2 is a prefix of ivec1)" << endl;
        }
        else {
            cout << "True (ivec1 is a prefix of ivec2)" << endl;
        }
    }

    return 0;
}
```

---

## Ex 5.18
* **Exercise:** Explain each of the following loops. Correct any problems you detect.
  * `(a) do int v1, v2; cout << "Please enter two numbers to sum:" ; if (cin >> v1 >> v2) cout << "Sum is: " << v1 + v2 << endl; while (cin);`
  * `(b) do { // . . . } while (int ival = get_response());`
  * `(c) do { int ival = get_response(); } while (ival);`
* **Solution:**

* **(a)** Error. Multiple statements in a `do-while` body must be enclosed inside a `{}` block.
* **(b)** A `do-while` statement does not allow variable declarations inside its condition.
* **(c)** A variable used in the `while` condition cannot be defined inside the body of the `do-while` loop (it must be defined before the `do` block).

---

## Ex 5.19
* **Exercise:** Write a program that uses a `do while` loop to repetitively request two `string`s from the user and report which `string` is less than the other.
* **Solution:**

This can be implemented by slightly modifying the program in Section 5.4.4 that reads two integers and prints their sum so that it compares two `string`s instead.

---

## Ex 5.20
* **Exercise:** Write a program to read a sequence of `string`s from the standard input until either the same word occurs twice in succession or all the words have been read. Use a `while` loop to read the text one word at a time. Use the `break` statement to terminate the loop if a word occurs twice in succession. Print the word if it occurs twice in succession, or else print a message saying that no word was repeated.
* **Solution:**

```cpp
#include <iostream>
#include <string>

using std::string;
using std::cout; using std::cin; using std::endl;

int main() {
    string input;
    string before;
    bool repeat = false;

    while (cin >> input) {
        if (input == before) {
            repeat = true;
            break;
        }
        before = input;
    }

    if (repeat) {
        cout << input << " was repeated twice." << endl;
    }
    else {
        cout << "No word was repeated." << endl;
    }

    return 0;
}
```

---

## Ex 5.21
* **Exercise:** Revise the program from the exercise in Section 5.5.1 so that it looks only for duplicated words that start with an uppercase letter.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include <cctype> // Added <cctype> header

using std::string;
using std::cout; using std::cin; using std::endl;

int main() {
    string input;
    string before;
    bool repeat = false;

    while (cin >> input) {
        if (!isupper(input[0])) { // Skip words that do not start with an uppercase letter
            before = input;
            continue;
        }

        if (input == before) {
            repeat = true;
            break;
        }
        before = input;
    }

    if (repeat) {
        cout << input << " was repeated twice." << endl;
    }
    else {
        cout << "No word was repeated." << endl;
    }

    return 0;
}
```
> **[Correction]:** In the original code, `if (isupper(input[0]))` skipped words starting with an *uppercase* letter (checking only lowercase duplicates), which is the opposite of the exercise prompt. Changing the condition to `if (!isupper(input[0]))` (and updating `before = input;` before `continue;`) checks only duplicated words starting with an uppercase letter.

---

## Ex 5.22
* **Exercise:** The last example in this section that jumped back to `begin` could be better written using a loop. Rewrite the code to eliminate the `goto`.
* **Solution:**

```cpp
int sz = 0;
while (sz = get_size(), sz <= 0) {
}

for (int sz = get_size(); sz <= 0; sz = get_size()) {
}

for (int sz = 0; sz = get_size(), sz <= 0; ) {
}
```
> **[Correction]:** In the third snippet, `get_size` was missing parentheses (`get_size()`), which has been fixed so it compiles properly.

---

## Ex 5.23
* **Exercise:** Write a program that reads two integers from the standard input and prints the result of dividing the first number by the second.
* **Solution:**

```cpp
#include <iostream>

using std::cout; using std::cin; using std::endl;

int main() {
    int i = 0, j = 0;
    
    cin >> i >> j;

    cout << i/j << endl;

    return 0;
}
```

---

## Ex 5.24
* **Exercise:** Revise your program to throw an exception if the second number is zero. Test your program with a zero input to see what happens on your system if you don't `catch` an exception.
* **Solution:**

```cpp
#include <iostream>
#include <stdexcept>

using std::cout; using std::cin; using std::endl;
using std::runtime_error;

int main() {
    int i = 0, j = 0;

    while (cin >> i >> j) {
        if (j != 0) {
            cout << i/j << endl;
            return 0;
        }
        else {
            throw runtime_error("Denominator cannot be zero.");
        }
    }

    return 0;
}
```

When entering `4 0`:

Because no matching `catch` handler is found, execution is transferred to the `terminate` function, and the program aborts with the following message:

```text
libc++abi: terminating with uncaught exception of type std::runtime_error: Denominator cannot be zero.
zsh: abort      ./primer_ex0523
```

---

## Ex 5.25
* **Exercise:** Revise your program from the previous exercise to use a `try` block to `catch` the exception. The `catch` clause should print a message to the user and ask them to supply a new number and repeat the code inside the `try`.
* **Solution:**

```cpp
#include <iostream>
#include <stdexcept>

using std::cout; using std::cin; using std::endl;
using std::runtime_error;

int main() {
    int i = 0, j = 0;

    while (cin >> i >> j) {
        try{
            if (j != 0) {
                cout << i/j << endl;
                return 0;
            }
            else {
                throw runtime_error("Denominator cannot be zero.");
            }
        } catch (runtime_error err) {
            cout << err.what()
                 << "
Try Again? Enter y or n" << endl;
            char c;
            cin >> c;
            if (!cin || c == 'n') {
                break;
            }
        }
    }

    return 0;
}
```
