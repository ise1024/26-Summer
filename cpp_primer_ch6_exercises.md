# C++ Primer Chapter 6 Exercises

## Ex 6.1
* **Exercise:** What is the difference between a parameter and an argument?
* **Solution:**

A **parameter** is a variable declared in a function's parameter list when defining the function. An **argument** is a value supplied in a function call that initializes the corresponding parameter.

---

## Ex 6.2
* **Exercise:** Indicate which of the following functions are in error and why. Suggest how you might correct the problems.
* **Solution:**

* **(a)** The function's return type is specified as `int`, yet the function body returns `s`, which is a `string` (return type should be `string`).
* **(b)** A function's return type must be explicitly specified (e.g., `void`).
* **(c)** The same parameter name `v1` cannot be declared twice in the parameter list, and the opening curly brace `{` of the function body is missing.
* **(d)** The function body must be enclosed in a statement block `{}`.

---

## Ex 6.3
* **Exercise:** Write and test your own version of `fact`.
* **Solution:**

```cpp
int fact_alt(int n) {
    int ret = 1;
    for (int val = 1; val <= n; ++val) {
        ret *= val;
    }
    return ret;
}
```

---

## Ex 6.4
* **Exercise:** Write a function that interacts with the user, asking for a number and generating the factorial of that number. Call this function from `main`.
* **Solution:**

```cpp
int fact_interact () {
    int n = 0, ret = 1;
    cout << "Enter a number: " << endl;
    cin >> n;
    while (n > 1) {
        ret *= n--;
    }
    return ret;
}

int main() {
    cout << fact_interact() << endl;

    return 0;
}
```

---

## Ex 6.5
* **Exercise:** Write a function to return the absolute value of its argument.
* **Solution:**

```cpp
double absolute_value(double x) {
    if (x >= 0) { // piecewise definition of the absolute value func.
        return x;
    }
    else {
        return -x;
    }
}

double absolute_value2(double x) { // Using the conditional operator makes it more concise.
    return (x >= 0) ? x : -x;
}
```

---

## Ex 6.6
* **Exercise:** Explain the differences between a parameter, a local variable, and a `static` local variable. Give an example of a function in which each might be useful.
* **Solution:**

A **local variable** is a variable (an object with allocated memory) that exists only while the function is executing. A **parameter** is also a kind of local variable. A **local `static` variable** is created (allocated memory) when execution first passes through its definition and persists until the program terminates.

A local `static` variable has the same lifetime as a global variable, but its scope is restricted to the block in which it is declared.

```cpp
int fact(int n) { // n is both a parameter and a local variable.
    static int cnt = 0; // cnt is a static variable that tracks how many times the function is called.
    ++cnt;

    int ret = 1; // ret is a local variable.
    while (n > 1) {
        ret *= n--;
    }

    return ret;
}
```
> **[Correction]:** In the original code snippet, `static cnt = 0;` omitted the type specifier `int` (`static int cnt = 0;`), which is required in C++.

---

## Ex 6.7
* **Exercise:** Write a function that returns `0` when it is first called and then generates numbers in sequence each time it is called again.
* **Solution:**
[TODO]

---

## Ex 6.8
* **Exercise:** Write a header file named `Chapter6.h` that contains declarations for the functions you wrote for the exercises in Section 6.1.
* **Solution:**

```cpp
#ifndef CHAPTER6_H
#define CHAPTER6_H

// defined in primer_ex0604_wo_main.cpp
int fact(int);
int fact_alt(int);
int fact_interact();

// defined in primer_ex0605_wo_main.cpp
double absolute_value(double);

#endif
```

---

## Ex 6.9
* **Exercise:** Write your own versions of the `fact.cc` and `factMain.cc` files. These files should include your `Chapter6.h` from the exercises in the previous section. Use these files to support your understanding of how your compiler compiles and links several files together.
* **Solution:**

Organized into separate source and header files:
* `primer_ex0604_wo_main.cpp` and `primer_ex0605_wo_main.cpp`: Define the factorial and absolute value functions.
* `Chapter6.h`: Declares those functions.
* `primer_ex0608.cpp`: Includes `"Chapter6.h"` and calls those functions.

---

## Ex 6.10
* **Exercise:** Using pointers, write a function to swap the values of two `int`s. Test the function by calling it and printing the swapped values.
* **Solution:**

```cpp
void swap(int *p, int *q) {
    int temp_p = *p;
    *p = *q;
    *q = temp_p;
}

int main() {
    int i = 0, j = 0;
    cin >> i >> j;

    swap(&i, &j);

    cout << i << " " << j << endl;

    return 0;
}
```

---

## Ex 6.11
* **Exercise:** Write and test your own version of `reset` that takes a reference.
* **Solution:**

```cpp
void reset(int &i, int j) {
    i = j; // Resets i to j
}
```

---

## Ex 6.12
* **Exercise:** Rewrite the program from Exercise 6.10 to use references instead of pointers to swap the value of two `int`s. Which version do you think would be easier to use and why?
* **Solution:**

The reference version is cleaner because you can pass the objects themselves as arguments rather than their addresses.

```cpp
void swap(int &i, int &j) {
    int temp = i;
    i = j;
    j = temp;
}
```

---

## Ex 6.13
* **Exercise:** Assuming `T` is the name of a type, explain the difference between a function declared as `void f(T)` and `void f(T&)`.
* **Solution:**

This depends on how the function is defined rather than just a standalone declaration, because the compiler treats `void f(T)` and `void f(T&)` as two distinct functions. Defining a function with parameter `T` means copy-initializing the parameter from the argument, whereas defining a function with parameter `T&` means binding the reference parameter `T&` directly to the argument.

---

## Ex 6.14
* **Exercise:** Give an example of when a parameter should be a reference type. Give an example of when a parameter should not be a reference.
* **Solution:**

* **When it should be a reference type:** When the argument is large enough that copying it would waste significant memory, or when the argument's type cannot be copied (such as `std::istream` or `std::ostream`).
* **When it should not be a reference type:** When you want to modify the parameter's value locally inside the function without affecting the caller's argument. Using a reference to `const` in this situation would not help because you would still have to make a copy to modify it anyway; simply copy-initializing the parameter from the argument is better.

---

## Ex 6.15
* **Exercise:** Explain the rationale for the type of each of `find_char`'s parameters. In particular, why is `s` a reference to `const` but `occurs` is a plain reference? Why are these parameters references, but the `char` parameter `c` is not? What would happen if we made `s` a plain reference? What if we made `occurs` a reference to `const`?
* **Solution:**

* **Why `s` is a reference to `const`:** Modifying `s` is not the purpose of the function (and copying a large `string` is expensive). Furthermore, making it a reference to `const` allows string literals to be passed as arguments.
* **Why `occurs` is a plain reference:** The function needs to modify the caller's argument (`ctr`) as an additional output (side effect) of running the function.
* **Why `char` parameter `c` is not a reference:** Unlike `s`, `c` is only 8 bits (1 byte) in size, so copy-initializing it incurs no meaningful memory overhead.

---

## Ex 6.16
* **Exercise:** The following function, although legal, is less useful than it might be. Identify and correct the limitation on this function:
  ```cpp
  bool is_empty(string& s) { return s.empty(); }
  ```
* **Solution:**

Because `s` is a plain non-`const` reference, `is_empty` cannot be called with `const string` objects or string literals. Making `s` a reference to `const` resolves this (written below using east-`const` style):

```cpp
bool is_empty(string const & s) { return s.empty(); }
```

---

## Ex 6.17
* **Exercise:** Write a function to determine whether a `string` contains any capital letters. Write a function to change a `string` to all lowercase. Do the parameters you used in these functions have the same type? If so, why? If not, why not?
* **Solution:**

```cpp
bool has_capital (string const & s) {
    for (auto c : s) {
        if (isupper(c)) {
            return true;
        }
    }
    return false;
}

void to_upper(string & s){
    for (auto &c : s) {
        c = toupper(c);
    }
}
```
> **[Correction]:** Note that the second function in the exercise prompt asks to convert a `string` to all **lowercase** (`tolower(c)`), whereas `to_upper` above converts it to uppercase (`toupper(c)`). Also, the parameter types differ because `has_capital` only reads `s` (`string const &`), while `to_upper` modifies `s` in place (`string &`).

---

## Ex 6.18
* **Exercise:** Write declarations for each of the following functions. When you write these declarations, use the name of the function to indicate what the function does.
  * `(a)` A function named `compare` that returns a `bool` and has two parameters that are references to a class named `matrix`.
  * `(b)` A function named `change_val` that returns a `vector<int>::iterator` and takes two parameters: one is an `int` and the other is an iterator for a `vector<int>`.
* **Solution:**

* **(a)**
  ```cpp
  bool compare(const matrix &, const matrix &);
  ```

* **(b)**
  ```cpp
  vector<int>::iterator change_val(int, vector<int>::iterator);
  ```

---

## Ex 6.19
* **Exercise:** Given the following declarations, determine which calls are legal and which are illegal. For those that are illegal, explain why.
* **Solution:**

* **(a)** Illegal. Too many arguments.
* **(b)** Valid.
* **(c)** Valid.
* **(d)** Valid.

---

## Ex 6.20
* **Exercise:** When should reference parameters be references to `const`? What happens if we make a parameter a plain reference when it could be a reference to `const`?
* **Solution:**

Reference parameters should be references to `const` whenever the function does not intend to modify the argument's value, or when you want to allow `const` objects and literals to be passed as arguments.

---

## Ex 6.21
* **Exercise:** Write a function that takes an `int` and a pointer to an `int` and returns the larger of the `int` value or the value to which the pointer points. What type should you use for the pointer?
* **Solution:**
[TODO]

---

## Ex 6.22
* **Exercise:** Write a function to swap two `int` pointers.
* **Solution:**

```cpp
void swap(int*& p, int*& q) {
    int* temp = nullptr;
    temp = p;
    p = q;
    q = temp;
}
```

---

## Ex 6.23
* **Exercise:** Write your own versions of each of the `print` functions presented in this section. Call each of these functions to print `i` and `j` defined as follows: `int i = 0, j[2] = {0, 1};`
* **Solution:**

```cpp
void print(int const * i, size_t size) {
    for (size_t index = 0; index != size; ++index) {
        cout << *i++ << endl;
    }
}
```

---

## Ex 6.24
* **Exercise:** Explain the behavior of the following function. If there are problems in the code, explain what they are and how you might fix them.
  ```cpp
  void print(const int ia[10])
  {
      for (size_t i = 0; i != 10; ++i)
          cout << ia[i] << endl;
  }
  ```
* **Solution:**

In the textbook's original signature `void print(const int ia[10])`, passing an array decays `ia` into a pointer to its first element (`const int*`), and `ia[i]` is equivalent to `*(ia + i)`. If an array with fewer than 10 elements is passed, it causes out-of-bounds undefined behavior. To enforce passing an array of exact size 10, pass it as a reference to an array:

```cpp
void print(int const (&ia)[10]) {
    for (size_t i = 0; i != 10; ++i)
        cout << ia[i] << endl;
}
```

---

## Ex 6.25
* **Exercise:** Write a `main` function that takes two arguments. Concatenate the supplied arguments and print the resulting `string`.
* **Solution:**

```cpp
#include <iostream>

using std::cout; using std::cin; using std::endl;

int main(int argc, char *argv[]) {
    for (size_t index = 1; argv[index]; ++index){
        cout << argv[index]; // Even without explicitly concatenating into a std::string, this produces the exact same output.
    }

    cout << endl;

    return 0;
}
```

---

## Ex 6.26
* **Exercise:** Write a program that accepts the options presented in this section. Print the values of the arguments passed to `main`.
* **Solution:**
[TODO]
> **[Note]:** Unlike Ex 6.25 (which concatenates two arguments into one string), Ex 6.26 simply prints each command-line argument passed to `main` (e.g., `prog -d -o ofile data0`).

---

## Ex 6.27
* **Exercise:** Write a function that takes an `initializer_list<int>` and produces the sum of the elements in the list.
* **Solution:**

```cpp
int sum_init (initializer_list<int> il) {
    int sum = 0;
    for (auto i : il) {
        sum += i;
    }
    return sum;
}
```

---

## Ex 6.28
* **Exercise:** In the second version of `error_msg` that has an `ErrCode` parameter, what is the type of `elem` in the `for` loop?
* **Solution:**

`string const &`

---

## Ex 6.29
* **Exercise:** When you use an `initializer_list` in a range `for` would you ever use a reference as the loop control variable? If so, why? If not, why not?
* **Solution:**

If the elements in the `initializer_list` are large objects, using a plain value as the range-`for` control variable wastes memory by copying each element; using a reference to `const` saves memory. However, for types like `initializer_list<int>`, a `const int&` uses more memory than a `const int` (due to pointer size) and incurs dereferencing overhead, which is worse for performance.

---

## Ex 6.30
* **Exercise:** Compile the version of `str_subrange` as presented on page 223 to see what your compiler does with the indicated errors.
* **Solution:**

For the part labeled `error #1` in the textbook:
```text
non-void function 'str_subrange' should return a value [-Wreturn-type]
```

For the part labeled `error #2`, the compiler initially produced no message, but after fixing `error #1` and recompiling, it issued the error message:
```text
non-void function 'str_subrange' should return a value [-Wreturn-type]
```

---

## Ex 6.31
* **Exercise:** When is it valid to return a reference? A reference to `const`?
* **Solution:**

It is valid when the return type is a reference and it does not refer to a local variable (or temporary object) that is destroyed when the function exits.

As *C++ Primer* notes: *"One good way to ensure that the return is safe is to ask: To what preexisting object is the reference referring?"*

---

## Ex 6.32
* **Exercise:** Indicate whether the following function is legal. If so, explain what it does; if not, correct any errors and then explain it.
* **Solution:**

Valid. To prevent out-of-bounds access, use a reference to an array:

```cpp
int& get (int (&arry)[10], int index) { return arry[index]; }
```

The best approach is to avoid built-in arrays altogether and use `std::array`, which is safer and has a much cleaner syntax (reading the type specifier from right to left makes the type immediately clear):

```cpp
int& stdget(array<int, 10>& stdarr, decltype(stdarr.size()) index) { return stdarr[index]; }
```

---

## Ex 6.33
* **Exercise:** Write a recursive function to print the contents of a `vector`.
* **Solution:**

```cpp
void print_svec(vector<string> const & svec, decltype(svec.size()) index = 0)
// index default initialized to 0.
{
    if (index != svec.size()) {
        cout << svec[index] << endl;
        print_svec(svec, ++index);
    }
    else {
        return;
    }
}
```

---

## Ex 6.34
* **Exercise:** What would happen if the stopping condition in `factorial` were `if (val != 0)`?
* **Solution:**

If the stopping condition were `if (val != 0)`, passing a negative number as an argument would never reach the stopping condition (causing infinite recursion).

---

## Ex 6.35
* **Exercise:** In the call to `factorial`, why did we pass `val - 1` rather than `val--`?
* **Solution:**

If `val--` were used as the argument, the value passed into the recursive call would be the original value of `val` prior to decrementing, so it would never reach the stopping condition.

---

## Ex 6.36
* **Exercise:** Write the declaration for a function that returns a reference to an array of ten `string`s, without using either a trailing return, `decltype`, or a type alias.
* **Solution:**

```cpp
string (&somefunction())[10];
```
> **[Correction]:** The exercise asks for a function returning a reference to an array of ten `string`s (`string (&somefunction())[10];`), whereas the original note wrote `int` (`int (&somefunction(void))[10];`).

---

## Ex 6.37
* **Exercise:** Write three additional declarations for the function in the previous exercise. One should use a type alias, one should use a trailing return, and the third should use `decltype`. Which form do you prefer and why?
* **Solution:**

```cpp
typedef string arrT[10];
arrT& somefunction(int i); // type alias

auto somefunction(int i) -> string(&)[10]; // trailing return type

string arry[10];
decltype(arry)& somefunction(int i); // decltype
```
> **[Correction]:** Updated the element type to `string` and the return types to references (`arrT&`, `string(&)[10]`, and `decltype(arry)&`) to match Ex 6.36 (the original code used `int` and returned pointers `int(*)[10]` / `decltype(arry)*` instead of references).

---

## Ex 6.38
* **Exercise:** Revise the `arrPtr` function on to return a reference to the array.
* **Solution:**

```cpp
decltype(&odd) arrPtr(int i) // or
decltype(odd)& arrPtr(int i) // or
int (&arrPtr(int i))[5]
{
    return (i % 2) ? odd : even; // returns a reference to the array.
}
```
> **[Correction]:** Note that `decltype(&odd)` yields a **pointer** to the array (`int (*)[5]`), whereas `decltype(odd)&` and `int (&arrPtr(int i))[5]` yield a **reference** to the array (`int (&)[5]`).

---

## Ex 6.39
* **Exercise:** Explain the effect of the second declaration in each one of the following sets of declarations. Indicate which, if any, are illegal.
* **Solution:**

* **(a)** Legal; the top-level `const` on the parameter is ignored, so the second declaration simply redeclares the exact same function `int calc(int, int)`.
* **(b)** Illegal. Declaring two functions with the exact same name and parameter list that differ only in their return type is an error.
* **(c)** Valid. This is a valid overloaded function declaration (differing in pointer-to-`const` vs. plain pointer parameter).

---

## Ex 6.40
* **Exercise:** Which, if either, of the following declarations are errors? Why?
* **Solution:**

* **(a)** Valid.
* **(b)** Illegal. Once a parameter has a default argument, all subsequent parameters to its right must also have default arguments.

---

## Ex 6.41
* **Exercise:** Which, if any, of the following calls are illegal? Why? Which, if any, are legal but unlikely to match the programmer's intent? Why?
* **Solution:**

* **(a)** Illegal. Because `int ht` has no default argument, at least one argument must be supplied when calling the function.
* **(b)** Valid.
* **(c)** Legal, but unlikely to match the programmer's intent. The character literal `'*'` will be promoted to `int` and passed as the second argument (`wid`) instead of the third (`bckgrnd`).

---

## Ex 6.42
* **Exercise:** Give the second parameter of `make_plural` (Section 6.3.2, p. 224) a default argument of `'s'`. Test your program by printing singular and plural versions of the words `success` and `failure`.
* **Solution:**

```cpp
string make_plural(size_t ctr, const string &word, const string &ending = "s") {
    return (ctr > 1) ? word + ending : word;
}
```

---

## Ex 6.43
* **Exercise:** Which one of the following declarations and definitions would you put in a header? In a source file? Explain why.
* **Solution:**

* **(a)** Place in a header file because it is an `inline` function (whose definition must be visible in every translation unit that calls it).
* **(b)** Place a declaration in a header file and its definition in a source file so it is not defined multiple times across translation units.

---

## Ex 6.44
* **Exercise:** Rewrite the `isShorter` function from page 211 to be `inline`.
* **Solution:**

```cpp
inline bool isShorter(const string &s1, const string &s2) {
    return s1.size() < s2.size();
}
```

---

## Ex 6.45
* **Exercise:** Review the programs you've written for the earlier exercises in this chapter and decide whether they should be defined as `inline`. If so, do so. If not, explain why they should not be `inline`.
* **Solution:**

Most of the small, non-recursive functions written in this chapter—such as `fact_alt`, `fact_interact`, `absolute_value`, `swap`, `reset`, `has_capital`, `to_upper`, `print`, and `sum_init`—can reasonably be defined as `inline` (though functions containing loops or I/O like `fact_interact` and `print` may not actually be expanded inline by the compiler).

---

## Ex 6.46
* **Exercise:** Would it be possible to define `isShorter` as a `constexpr` function? If so, do so. If not, explain why not.
* **Solution:**

No (in C++11/14/17), because `std::string` is not a literal type (and its `size()` member is not `constexpr` prior to C++20).

---

## Ex 6.47
* **Exercise:** Revise the program you wrote in the exercises in Section 6.3.2 (p. 228) that used recursion to print the contents of a `vector` to conditionally print information about its execution. For example, you might print the size of the `vector` on each call. Compile and run the program with debugging turned on and again with it turned off.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include <vector>
#define NDEBUG // Turn off debugging mode. This line is optional.

using std::cin; using std::cout; using std::endl;
using std::string; using std::vector;

void print_svec(vector<string> const & svec, decltype(svec.size()) index = 0)
// index default initialized to 0.
{
    if (index != svec.size()) {
        #ifndef NDEBUG
        cout << index << " : ";
        #endif
        cout << svec[index] << endl;
        print_svec(svec, ++index);
    }
    else {
        return;
    }
}

int main() {
    vector<string> svec1{"hello", "ise", "c++ primer"};

    print_svec(svec1);

    return 0;
}
```

Output without `NDEBUG` defined:
```text
0 : hello
1 : ise
2 : c++ primer
```

Output with `NDEBUG` defined:
```text
hello
ise
c++ primer
```

---

## Ex 6.48
* **Exercise:** Explain what this loop does and whether it is a good use of `assert`:
  ```cpp
  string s;
  while (cin >> s && s != sought) { } // empty body
  assert(cin);
  ```
* **Solution:**

This `while` loop repeatedly reads `string`s from standard input until the user enters `sought`. However, the `assert(cin);` right below it terminates the program with an error message if the user reaches end-of-file (EOF) before entering `sought`.

Reaching EOF is a normal runtime event that a user can trigger at any time. If the subsequent code relies on `cin` still being valid without handling EOF, then when `NDEBUG` is defined (in a release build), `assert` is compiled out and provides no protection at all. Since EOF is a runtime condition outside the programmer's control, a well-designed program should handle it using normal control flow (`if (!cin)`) rather than `assert`.

---

## Ex 6.49
* **Exercise:** What is a candidate function? What is a viable function?
* **Solution:**

A **candidate function** is any overloaded function with the same name as the called function whose declaration is visible at the point of the call. A **viable function** is a candidate function that satisfies two conditions:
1. It has the same number of parameters as there are arguments in the call (accounting for default arguments).
2. The type of each argument matches the type of the corresponding parameter, or can be implicitly converted to that parameter's type.

---

## Ex 6.50
* **Exercise:** Given the declarations for `f` from page 242, list the viable functions, if any, for each of the following calls. Indicate which function is the best match, or if the call is illegal whether there is no match or why the call is ambiguous.
* **Solution:**

| Function Call | Viable Functions | Best Match |
| :--- | :--- | :--- |
| `(a) f(2.56, 42)` | `f(int, int)`, `f(double, double)` | Ambiguous call |
| `(b) f(42)` | `f(int)`, `f(double, double)` | `f(int)` |
| `(c) f(42, 0)` | `f(int, int)`, `f(double, double)` | `f(int, int)` |
| `(d) f(2.56, 3.14)` | `f(int, int)`, `f(double, double)` | `f(double, double)` |

---

## Ex 6.51
* **Exercise:** Write all four versions of `f`. Each function should print a distinguishing message. Check your answers for the previous exercise. If your answers were incorrect, study this section until you understand why your answers were wrong.
* **Solution:**

For `f(2.56, 42)`, the compiler produces the following error message:

```text
call to 'f' is ambiguous

More than one instance of overloaded function "f" matches the argument list:
    function "f(int, int)" (declared at line 16)
    function "f(double, double)" (declared at line 22)
    argument types are: (double, int)
```

---

## Ex 6.52
* **Exercise:** Given the following declarations, what is the rank of each conversion in the calls listed below?
* **Solution:**

* **(a)** Rank 3: Match through a promotion (`char` to `int`).
* **(b)** Rank 4: Match through an arithmetic conversion (`double` to `int`).

---

## Ex 6.53
* **Exercise:** Explain the effect of the second declaration in each one of the following sets of declarations. Indicate which, if any, are illegal.
* **Solution:**

* **(a)** Legal (overloads on low-level `const` reference).
* **(b)** Legal (overloads on low-level `const` pointer).
* **(c)** Illegal. Adding or removing a top-level `const` on a parameter is treated as an exact match, so the second declaration is an illegal redeclaration of the first.

---

## Ex 6.54
* **Exercise:** Write a declaration for a function that takes two `int` parameters and returns an `int`, and declare a `vector` whose elements have this function pointer type.
* **Solution:**

```cpp
int func(int, int); // function declaration

vector<int(*)(int,int)> fvec; // or

vector<decltype(func)*> fvec2; // or

typedef int (*funcp)(int, int);
vector<funcp> fvec3;
```

---

## Ex 6.55, Ex 6.56
* **Exercise:** Write four functions that add, subtract, multiply, and divide two `int` values. Store pointers to these functions in your `vector` from the previous exercise, and call each element in the `vector` and print their results.
* **Solution:**

```cpp
#include <iostream>
#include <vector>

using std::cout; using std::endl;
using std::vector;

int iadd (int i, int j) {
    return i + j;
}

int isubtract (int i, int j) {
    return i - j;
}

int iproduct (int i, int j) {
    return i*j;
}

int idivide (int i, int j) {
    return i/j;
}

int main(){
    vector<int(*)(int,int)> fvec;
    vector<decltype(iadd)*> fvec2{iadd, isubtract, iproduct, idivide};
    // function automatically converted to pointer to function

    fvec.push_back(iadd), fvec.push_back(isubtract),
    fvec.push_back(iproduct), fvec.push_back(idivide);

    cout << fvec[0] (5, 2) << endl;
    cout << (*fvec[0]) (5, 2) << endl; // equivalent call

    cout << fvec2[1] (5, 2) << endl;
    cout << (*fvec2[1]) (5, 2) << endl; // equivalent call

    return 0;
}
```
> **[Correction]:** Note that the second exercise number in the textbook is **Ex 6.56** (written as `Ex 6.66` in the original note).
