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

    char input = '