# C++ Primer Chapter 1 Exercises

## Ex 1.1
* **Exercise:** Review your compiler's documentation and determine what file naming conventions it uses. Compile and run the `main` program from page 2.
* **Solution:**
  * **Compiler Name:** Apple clang
  * **Version:** 14.0.3
  * **Compilation Target:** `arm64-apple-darwin22.1.0` (Apple Silicon M1/M2/M3 chipset)
  * There is no file extension when creating an executable file. Compiling `hello.cpp` creates a file named `hello`.

---

## Ex 1.2
* **Exercise:** Change the program to return `-1` (commonly treated as a failure indicator by the OS). Recompile and rerun your program to see how your system treats a failure indicator from `main`.
* **Solution:**

When compiling and running the code below:

```cpp
int main()
{
    return -1;
}
```

The program runs and terminates normally. It simply returned `-1` to the OS. When I entered `echo $?` in the terminal to check the return value of the `main` function, `255` was output. macOS handles the exit status code returned by a program as an 8-bit unsigned integer. According to *C++ Primer*, an 8-bit unsigned type (such as `unsigned char`) can only hold values from `0` to `255`. If an out-of-range value is assigned, the remainder (modulo) divided by the total number of values that type can hold (`256`) is assigned. Since `-1` is an out-of-range value:

`-1 = -1 * 256 + 255`

As a result, `255` is assigned.

---

## Ex 1.3
* **:** Write a program to print `"Hello, World"` on the standard output.
* **Solution:**

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello, World" << std::endl;
    return 0;
}
```

---

## Ex 1.4
* **Exercise:** Write a program that uses the multiplication operator (`*`) to print the product of two numbers instead of their sum.
* **Solution:**

```cpp
#include <iostream>

int main()
{
    std::cout << "Enter two numbers: " << std::endl;
    int v1 = 0, v2 = 0;
    std::cin >> v1 >> v2;
    std::cout << "The product of " << v1 << " and " << v2 << " is " << v1*v2 << std::endl;
    return 0;
}
```

---

## Ex 1.5
* **Exercise:** Rewrite the previous program to use a separate `std::cout` statement to print each operand.
* **Solution:**

```cpp
#include <iostream>

int main()
{
    std::cout << "Enter two numbers: " << std::endl;
    int v1 = 0, v2 = 0;
    std::cin >> v1 >> v2;
    std::cout << "The product of ";
    std::cout << v1;
    std::cout << " and ";
    std::cout << v2;
    std::cout << " is ";
    std::cout << v1*v2;
    std::cout << std::endl;
    return 0;
}
```

---

## Ex 1.6
* **Exercise:** Explain whether a given multi-line `std::cout` program fragment is legal, and fix it if it is not.
* **Solution:**

In line 2 and line 3, the left-hand operands that should appear before the `<<` operator are missing. It should be fixed as follows:

```cpp
std::cout << "The sum of " << v1;
std::cout << " and " << v2;
std::cout << " is " << v1 + v2 << std::endl;
```

When compiled and executed, it outputs the following:
`The sum of (variable) and (variable) is (sum of the two variables)`

---

## Ex 1.7
* **Exercise:** Compile a program that has incorrectly nested block comments (`/* */`).
* **Solution:**

```cpp
/*
* comment pairs /* */ cannot nest.
* "cannot nest" is considered source code,
* as is the rest of the program
*/

int main()
{
    return 0;
}
```

When I compiled the code above, it did not compile properly.

---

## Ex 1.8
* **Exercise:** Indicate which of the four given output statements involving comments and quotes are legal, and predict and test what they produce.
* **Solution:**

All statements except the 3rd statement (below) compile and execute normally. However, because there is no `std::endl`, the program terminates without a newline, so the Mac zsh terminal prints `%` and forces a line break.

```cpp
std::cout << /* "*/" */;
```

In the statement above, the right-hand operand that should appear after the `<<` operator is missing.
> **[Correction]:** Actually, the `*/` inside the string literal `"*/"` closes the block comment `/*`. This leaves `" */` outside the comment, meaning the second double quote opens an unclosed string literal (causing a missing terminating `"` character error) rather than simply missing an operand.

---

## Ex 1.9
* **Exercise:** Write a program that uses a `while` loop to sum the numbers from `50` to `100`.
* **Solution:**

```cpp
#include <iostream>

int main(){
    int sum = 0, val = 50;
    while(val <= 100){
        sum += val;
        ++val;
    }
    std::cout << "The sum of 50 to 100 inclusive is " << sum << std::endl;
    return 0;
}
```

---

## Ex 1.10
* **Exercise:** Use the decrement operator (`--`) to write a `while` loop that prints the numbers from `10` down to `0`.
* **Solution:**

```cpp
#include <iostream>

int main(){
    int val = 10;
    while(val >= 0){
        std::cout << val << std::endl;
        --val;
    }
    return 0;
}
```

---

## Ex 1.11
* **Exercise:** Write a program that prompts the user for two integers and prints each number in the range specified by those two integers.
* **Solution:**

```cpp
#include <iostream>

int main(){
    int v1 = 0, v2 = 0;
    std::cout << "Enter two integers: " << std::endl;
    std::cin >> v1 >> v2;
    while(v1 <= v2){
        std::cout << v1 << std::endl;
        ++v1;
    }
    return 0;
}
```

**Note:** When entering values in the order `v1 v2` in the terminal, `v1 <= v2` must hold. If you enter `100 50`, nothing is output.

---

## Ex 1.12
* **Exercise:** Determine what a given `for` loop summing from `-100` to `100` does, and find the final value of `sum`.
* **Solution:**

The `for` loop in the problem adds all numbers from `-100` to `100`. When the loop finishes, `sum` has the value `0`.

---

## Ex 1.13
* **Exercise:** Rewrite the exercises from Section 1.4.1 (Ex 1.9, Ex 1.10, and Ex 1.11) using `for` loops.
* **Solution:**

Rewriting the code for Ex 1.9, Ex 1.10, and Ex 1.11 using `for` loops:

### Ex 1.9 (with `for`)
```cpp
#include <iostream>

int main(){
    int sum = 0;
    for(int val = 50; val <= 100; ++val){
        sum += val;
    }
    std::cout << "The sum of 50 to 100 inclusive is " << sum << std::endl;
    return 0;
}
```

### Ex 1.10 (with `for`)
```cpp
#include <iostream>

int main(){
    for(int val = 10; val >= 0; --val){
        std::cout << val << std::endl;
    }
    return 0;
}
```

### Ex 1.11 (with `for`)
```cpp
#include <iostream>

int main(){
    std::cout << "Enter two integers: " << std::endl;
    int v1 = 0, v2 = 0;
    std::cin >> v1 >> v2;

    for(int val = v1; val <= v2; ++val){
        std::cout << val << std::endl;
    }

    return 0;
}
```

---

## Ex 1.14
* **Exercise:** Compare and contrast the loops written with `for` and `while` in the previous two exercises, noting the advantages and disadvantages of each.
* **Solution:**

Using a `for` loop had the advantage of not having to define a variable inside the `main` function before writing the loop. Conversely, in the case of Ex 1.11 (with `for`), I had already defined `v1` and `v2` to receive input from the user, yet I had to define another local variable named `val` inside the `for` loop.

---

## Ex 1.15
* **Exercise:** Write programs that contain the common syntax, type, and declaration errors discussed on page 16 to become familiar with the compiler's error messages.
* **Solution:**

If you make mistakes like those shown on p. 16, it fails to compile altogether. I modified the source code of Ex 1.11 (with `for`) with the incorrect examples below and tried compiling them.

### Example 1
```cpp
//error: missing ) in parameter list for main
int main({
```

**Error messages (3):**
```text
primer_ex01133.cpp:3:1: error: main cannot be declared as global variable
int main({
^
primer_ex01133.cpp:3:10: error: expected expression
int main({
         ^
primer_ex01133.cpp:13:2: error: expected ';' after top level declarator
}
 ^
 ;
3 errors generated.
```

**Analysis:**
When `)` was omitted from `int main(){`, the compiler interpreted it as a declaration trying to define a global variable named `main` and initialize it with curly braces (`int main = {...}`). The first error message states that `main` cannot be used as the name of a global variable because that name is only allowed for functions. The second error message states that an expression required inside `{}` when initializing a variable with `{}` is missing. The third error message states that a semicolon `;` is missing at the end of the top-level declarator `int main = {...}`.

### Example 2
```cpp
//error: used colon, not a semicolon, after endl
std::cout << "Read each file." << std::endl:
```

**Error message (1):**
```text
primer_ex01133.cpp:4:53: error: expected ';' after expression
    std::cout << "Enter two integers: " << std::endl:
                                                    ^
                                                    ;
1 error generated.
```

**Analysis:**
It states that `;` is missing after the problematic expression.

### Example 3
```cpp
//error: missing quotes around string literal
std::cout << Update master. << std::endl;
```

**Error messages (5):**
```text
primer_ex01133.cpp:4:23: error: expected ';' after expression
    std::cout << Enter two integers:  << std::endl;
                      ^
                      ;
primer_ex01133.cpp:4:18: error: use of undeclared identifier 'Enter'
    std::cout << Enter two integers:  << std::endl;
                 ^
primer_ex01133.cpp:4:24: error: unknown type name 'two'
    std::cout << Enter two integers:  << std::endl;
                       ^
primer_ex01133.cpp:4:36: error: expected ';' at end of declaration
    std::cout << Enter two integers:  << std::endl;
                                   ^
                                   ;
primer_ex01133.cpp:4:39: error: expected expression
    std::cout << Enter two integers:  << std::endl;
                                      ^
5 errors generated.
```

### Example 4
```cpp
//error: second output operator is missing
std::cout << "Write new master." std::endl;
```

**Error messages (2):**
```text
primer_ex01133.cpp:4:39: error: expected ';' after expression
    std::cout << "Enter two integers:"   std::endl;
                                      ^
                                      ;
primer_ex01133.cpp:4:42: error: reference to overloaded function could not be resolved; did you mean to call it?
    std::cout << "Enter two integers:"   std::endl;
                                         ^~~~~~~~~
/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/c++/v1/ostream:1037:1: note: possible target for call
endl(basic_ostream<_CharT, _Traits>& __os)
^
2 errors generated.
```

**Analysis:**
The second error message states that it cannot determine which version of the function `std::endl`—which is overloaded into multiple versions inside the standard library—is being referred to. In C++, when an overloaded function is used alone without parentheses `()`, surrounding context is needed to determine which function it refers to; here, the error occurred because `<<` was omitted. `did you mean to call it?` informs you that if you intended to call the function, you should write it like `endl(basic_ostream<_CharT, _Traits>& __os)`.

### Example 5
```cpp
//error: missing ; on return statement
return 0
```

**Error message (1):**
```text
primer_ex01133.cpp:12:13: error: expected ';' after return statement
    return 0
            ^
            ;
1 error generated.
```

**Analysis:**
It states that a semicolon `;` is missing after the `return` statement.

---
## Ex 1.16
* **Exercise:** Write your own version of a program that prints the sum of a set of integers read from `std::cin`.
* **Solution:**

I made this using `for` instead of `while`.

```cpp
#include <iostream>

int main(){
    int sum = 0;

    for(int val = 0; std::cin >> val;){
        sum += val;
    }

    std::cout << std::endl << "Sum is: " << sum << std::endl;

    return 0;
}
```

---

## Ex 1.17, Ex 1.18
* **Exercise:** Analyze what happens in the consecutive-count program (Section 1.4.4) when all input values are equal and when there are no duplicate values, then compile and run the program with those inputs.
* **Solution:**

* First, running this program causes a runtime error. The first error is that if you input numbers regardless of order, such as `1 3 2 3 3 2`, the program processes each integer sequentially, resulting in the following output:
```text
1 occurs 1 times
3 occurs 1 times
2 occurs 1 times
3 occurs 2 times
2 occurs 1 times
```
Because the program reads input values sequentially, reusing `curVal` and `cnt` for all integers forces it to reset the frequency count of the previous integer whenever a new integer appears in the sequence. To solve this, you would need to create new variables acting as `curVal` and `cnt` each time a new integer is read to store its frequency.
The second error is that when the `while` loop executes `std::cin >> val` inside its condition for the last time, the loop does not terminate until the user inputs EOL (End-of-File).
Since the statement that prints `cnt` for the last processed integer is outside the `while` loop, `cnt` is not printed until the loop terminates.
To avoid this, you must indicate the end of the sequence with an invalid type input (such as `a`), like `1 2 2 3 4 4 4 a`.

Returning to the exercise questions: if you input identical numbers (e.g., `1 1 1 1 1 1`), it outputs:
```text
1 occurs 6 times
```
If there are no duplicate numbers (e.g., `1 2 3 4 5 6`), it outputs:
```text
1 occurs 1 times
2 occurs 1 times
3 occurs 1 times
4 occurs 1 times
5 occurs 1 times
6 occurs 1 times
```
> **[Correction]:** In C++, this behavior (counting consecutive identical inputs rather than total frequency across unsorted inputs, and waiting for EOF) is a **logic error** or intended program behavior—not a **runtime error** (which refers to crashes, segmentation faults, or exceptions during execution). Also, "EOL" (End-of-Line) is written in the original text where **EOF** (End-of-File, e.g., `Ctrl+D` on macOS) is meant.

---

## Ex 1.19
* **Exercise:** Revise the program from Ex 1.11 (which printed numbers in a range) so that it handles input in which the first number is smaller than the second.
* **Solution:**

```cpp
#include <iostream>

int main(){
    int v1 = 0, v2 = 0;
    std::cout << "Enter two integers: " << std::endl;
    std::cin >> v1 >> v2;

    // Modified the code so that the program prints values between the two integers even when v1 > v2.
    if(v1 > v2){
        int temp = v1;
        v1 = v2;
        v2 = temp;
    }

    while(v1 <= v2){
        std::cout << v1 << std::endl;
        ++v1;
    }
    return 0;
}
```

---

## Ex 1.20
* **Exercise:** Use the `Sales_item.h` header to write a program that reads a set of book sales transactions and writes each transaction to the standard output.
* **Solution:**

I made the example shown in the textbook work with a `while` loop.

```cpp
#include <iostream>
#include "Sales_item.h"

int main(){
    Sales_item book;

    while(std::cin >> book){
        std::cout << book << std::endl;
    }
   
    return 0;
}
```

---

## Ex 1.21
* **Exercise:** Write a program that reads two `Sales_item` objects that have the same ISBN and produces their sum.
* **Solution:**

```cpp
#include <iostream>
#include "Sales_item.h"

int main(){
    Sales_item item1, item2;
    std::cin >> item1 >> item2;
   
    if(item1.isbn()==item2.isbn()){
        item1 = item1 + item2;
        std::cout << item1 << std::endl;
    }
    else{
        std::cout << "ISBN must be the same" << std::endl;
    }

    return 0;
}
```

---

## Ex 1.22
* **Exercise:** Write a program that reads several transactions for the same ISBN and writes the sum of all the transactions that were read.
* **Solution:**

```cpp
#include <iostream>
#include "Sales_item.h"

int main(){
    Sales_item item;
    std::cin >> item;

    for(Sales_item temp; std::cin >> temp;){
        if(temp.isbn()==item.isbn()){
            item += temp;
        }
        else{
            std::cout << "ISBN must be the same" << std::endl;
        }
    }

    std::cout << item << std::endl;

    return 0;
}
```

---

## Ex 1.23
* **Exercise:** Write a program that reads several transactions and counts how many transactions occur for each ISBN.
* **Solution:**

```cpp
#include <iostream>
#include "Sales_item.h"

int main(){
    Sales_item currItem, Item;

    if(std::cin >> currItem){
        int cnt = 1;

        while(std::cin >> Item){
            if(Item.isbn() == currItem.isbn()){
                ++cnt;
            }
            else{
                std::cout << cnt << " transactions occured for " << currItem.isbn() << std::endl;
                currItem = Item;
                cnt = 1;
            }
        }
        std::cout << cnt << " transactions occurred for " << currItem.isbn() << std::endl;
    }
    return 0;
}

```

---

## Ex 1.24
* **Exercise:** Test the program from Ex 1.23 by giving multiple transactions representing multiple ISBNs, with the records for each ISBN grouped together.
* **Solution:**
[TODO]

---

## Ex 1.25
* **Exercise:** Using the `Sales_item.h` header, compile and execute the bookstore program presented in Section 1.6.
* **Solution:**

It seems to be a simple problem where you just compile and run the code given in the example.

```cpp
#include <iostream>
#include "Sales_item.h"

int main(){
    Sales_item total;

    if (std::cin >> total){
        Sales_item trans;
        while (std::cin >> trans){
            if (total.isbn()==trans.isbn()){
                total += trans;
            }
            else{
                std::cout << total << std::endl;
                total = trans;
            }
        }
        std::cout << total << std::endl;
        return 0;
    }
    else{
        std::cerr << "No data?!" << std::endl;
        return -1;
    }
}
```
