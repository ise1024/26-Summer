# C++ Primer Chapter 2 Exercises

## Ex 2.1
* **Exercise:** What are the differences between `int`, `long`, `long long`, and `short`? Between an `unsigned` and a `signed` type? Between a `float` and a `double`?
* **Solution:**

`int`, `long`, `long long`, and `short` are all types that represent integers. C++ only guarantees the size hierarchy of integer types, leaving it up to the compiler to determine the actual number of bits for each type. The size hierarchy is as follows: `short <= int <= long <= long long`.

An `unsigned` type represents non-negative integers (including `0`). A `signed` type represents positive integers, negative integers, and `0`. For example, an `unsigned char` (or `uint8_t`) is allocated 8 bits and represents 256 non-negative integers from `0` to `255`. A `signed char` (or `int8_t`) uses 1 bit to indicate the sign, guaranteeing a range of at least `-127` to `+127`; since `+0 = -0`, one value can be saved, allowing some environments to represent `-128` to `+127`.

`float` is a signed floating-point type that typically uses 32 bits and can represent about 6 to 7 significant decimal digits. `double` uses the same representation with 64 bits and can represent more significant decimal digits. Floating-point representation expresses a binary number in the form $x \times 2^y$ ($1 \le x < 2$, where $y$ is an integer) and stores $x$ and $y$.

---

## Ex 2.2
* **Exercise:** To calculate a mortgage payment, what types would you use for the rate, principal, and payment? Explain why you selected each type.
* **Solution:**

You can either use `double` for all three variables, or scale the interest rate (e.g., `5.25%` $\rightarrow$ `525`) to use integer types. When using integer types for all three variables, you can eliminate binary floating-point inaccuracies, but you must keep two things in mind:
1. Scaling increases the magnitude of the numbers, so use `long long` to prevent integer overflow.
2. In C++, arithmetic operations between integers yield an integer result, so you need to design the calculation to properly round off remainders truncated during division.

---

## Ex 2.3
* **Exercise:** What output will the following code produce?
* **Solution:**

Expected output:

```text
// 32
// 2^32 - 1 - 42 = 429496725
// 32
// -32
// 0
// 0
```

---

## Ex 2.4
* **Exercise:** Write a program to check whether your predictions were correct. If not, study this section until you understand what the problem is.
* **Solution:**

Actual output:

```text
32
4294967264
32
-32
0
0
```

There was a mistake when predicting the output of the second line. In reality, `10 - 42 = 0 - 42 = 2^32 - 32 = 4294967264`.

---

## Ex 2.5
* **Exercise:** Determine the type of each of the following literals. Explain the differences among the literals in each of the four examples.
* **Solution:**

Note that `u8"a"` was originally a `char` string, but starting from C++20 it is a `char8_t` string. Since *C++ Primer* (5th Edition) was published prior to C++20, it states that `u8"a"` is also a `char` string literal. The prefix `u8` enforces UTF-8 encoding.

### (a)
| Literal | Type |
| :--- | :--- |
| `'a'` | `char` |
| `L'a'` | `wchar_t` |
| `"a"` | `char` string |
| `L"a"` | `wchar_t` string |

### (b)
| Literal | Type |
| :--- | :--- |
| `10` | `int` |
| `10u` | `unsigned` |
| `10L` | `long` |
| `10uL` | `unsigned long` |
| `012` | `int` |
| `0xC` | `int` |

### (c)
| Literal | Type |
| :--- | :--- |
| `3.14` | `double` |
| `3.14f` | `float` |
| `3.14L` | `long double` |

### (d)
| Literal | Type |
| :--- | :--- |
| `10` | `int` |
| `10u` | `unsigned` |
| `10.` | `double` |
| `10e-2` | `double` |

---

## Ex 2.6
* **Exercise:** What, if any, are the differences between the following definitions: `int month = 9, day = 7;` and `int month = 09, day = 07;`?
* **Solution:**

`9` and `7` are ordinary `int` literals. `07` is treated as an octal integer, which fits within an `int` literal. `09` is an invalid octal number, so it causes a compilation error.

---

## Ex 2.7
* **Exercise:** What values do these literals represent? What type does each have?
* **Solution:**

* **(a)** Value: `"Who goes with Fergus? 
"` / Type: `char` string
* **(b)** Value: `31.4` / Type: `long double`
* **(c)** Value: `1024` / Type: `float`
* **(d)** Value: `3.14` / Type: `long double`
> **[Correction]:** In **(c)**, `1024f` is actually invalid syntax because the `f` suffix can only be applied to floating-point literals (e.g., `1024.f` or `1024.0f`), not integer literals.

---

## Ex 2.8
* **Exercise:** Using escape sequences, write a program to print `2M` followed by a newline. Modify the program to print `2`, then a tab, then an `M`, followed by a newline.
* **Solution:**

```cpp
#include <iostream>

int main(){
    std::cout << "2M
" << std::endl; // Using 
 
    std::cout << "2	M
" << std::endl; // Using octal-based escape sequences for everything this time
    return 0;
}
```

---

## Ex 2.9
* **Exercise:** Explain the following definitions. For those that are illegal, explain what's wrong and how to correct it.
* **Solution:**

### (a)
The right-hand operand of the `>>` operator must be an object. Defining an uninitialized integer inside the `main` function gives it an undefined value. It should be fixed as follows:

```cpp
int input_value = 0;
std::cin >> input_value;
```

However, since it will be overwritten anyway, initialization might not strictly matter. There is another approach: by writing the code as below, instead of initializing a variable and later assigning the user's input via `std::cin`, the user can specify the value at the time the variable is initialized:

```cpp
#include <iostream>

int getIntInput(){
    int input = 0;
    std::cout << "Enter a number: " << std::endl;
    std::cin >> input;
    return input;
}

int main(){
    const int input_value = getIntInput();

    std::cout << input_value << std::endl;

    return 0;
}
```

### (b)
Using list initialization (`{}`) prohibits narrowing conversions, which results in a compilation error.
```cpp
double i = {3.14};
```

### (c)
If `wage` and `double_salary` are already defined, it works without any issues.
> **[Correction]:** Note that in the textbook's expression `double salary = wage = 9999.99;`, `wage` is the variable that must already be defined beforehand (`salary` is being defined here).

### (d)
The code itself is valid, though initializing an `int` variable with a `double` literal causes a loss of precision (truncation).

---

## Ex 2.10
* **Exercise:** What are the initial values, if any, of each of the following variables?
* **Solution:**

```cpp
std::string global_str; // Empty. Notably, global variables have their objects constructed even before the main function runs.
int global_int;         // 0

int main(){
    int local_int;         // Garbage (undefined) value
    std::string local_str; // Empty. Standard library objects are always initialized by invoking their constructors.
}
```

---

## Ex 2.11
* **Exercise:** Explain whether each of the following is a declaration or a definition.
* **Solution:**

* **(a)** definition
* **(b)** definition
* **(c)** declaration

---

## Ex 2.12
* **Exercise:** Which, if any, of the following names are invalid?
* **Solution:**

* **(a)** `double` cannot be used as an identifier.
* **(b)** It compiles, though it is recommended not to start user-defined identifiers with `_`.
* **(c)** `-` cannot be used.
* **(d)** Identifiers must begin with a letter or `_`.
* **(e)** Valid.

---

## Ex 2.13
* **Exercise:** What is the value of `j` in the following program?
* **Solution:**

`100`

---

## Ex 2.14
* **Exercise:** Is the following program legal? If so, what values are printed?
* **Solution:**

`100 45`

---

## Ex 2.15
* **Exercise:** Which of the following definitions, if any, are invalid? Why?
* **Solution:**

* **(a)** Valid.
* **(b)** The initializer for a non-`const` reference must be an lvalue.
* **(c)** The type of a reference must match the type of the object to which it is bound.
* **(d)** Since the object a reference refers to cannot be changed later, it must be initialized when defined.

---

## Ex 2.16
* **Exercise:** Which, if any, of the following assignments are invalid? If they are valid, explain what they do.
* **Solution:**

* **(a)** Valid.
* **(b)** Valid. Type conversion occurs from `int` to `double`.
* **(c)** Valid. Type conversion occurs from `double` to `int`.
* **(d)** Valid. Type conversion occurs from `double` to `int`.

---

## Ex 2.17
* **Exercise:** What does the following code print?
* **Solution:**

`10 10`

---

## Ex 2.18
* **Exercise:** Write code to change the value of a pointer. Write code to change the value to which the pointer points.
* **Solution:**

```cpp
#include <iostream>

int main(){
    int* p1 = nullptr;
    int i1 = 10;
    
    p1 = &i1;
    std::cout << *p1 << std::endl;

    *p1 = 5;
    std::cout << i1 << std::endl;

    return 0;
}
```

---

## Ex 2.19
* **Exercise:** Explain the key differences between pointers and references.
* **Solution:**

A pointer is an object, whereas a reference is not an object—it is a syntactic alias. Because a reference cannot be rebound to refer to a different object, failing to provide an initializer when defining it causes a compilation error.

---

## Ex 2.20
* **Exercise:** What does the following program do?
* **Solution:**

```cpp
int i = 42;

i = i * i;
```

---

## Ex 2.21
* **Exercise:** Explain each of the following definitions. Indicate whether any are illegal and, if so, why.
* **Solution:**

* **(a)** Compilation error because the base type of the pointer (`double`) does not match the type of the object it points to (`int`).
* **(b)** A pointer of type `int*` cannot be initialized with a value of type `int`.
* **(c)** Valid.

---

## Ex 2.22
* **Exercise:** Assuming `p` is a pointer to `int`, explain the following code: `if (p)` and `if (*p)`.
* **Solution:**

Evaluating the conditions of the `if` statements below:
* `if (p)`: Evaluates to `true` if `p` is not `nullptr`.
* `if (*p)`: Evaluates to `false` if the value of the `int` variable pointed to by `p` is `0`, and `true` otherwise.

---

## Ex 2.23
* **Exercise:** Given a pointer `p`, can you determine whether `p` points to a valid object? If so, how? If not, why not?
* **Solution:**

Without examining other parts of the source code, you cannot determine whether `p` points to a valid object. The compiler does not report errors when using (dereferencing) uninitialized pointers, `nullptr`, `void*` pointers, or invalid pointers.
> **[Correction]:** Note that dereferencing a `void*` pointer directly *does* cause a compilation error because the compiler does not know the type or size of the underlying object; the rest of the statement regarding uninitialized or dangling pointers holds true.

---

## Ex 2.24
* **Exercise:** Why is the initialization of `p` legal but that of `lp` illegal?
* **Solution:**

Any pointer type can be converted to `void*`. However, in general, a pointer can only be initialized with a value of the same pointer type (an object can belong to only one type). In the case of `lp`, the pointer type is `long*` while the type of `&i` is `int*`, which triggers a compilation error stating that a `long*` entity cannot be initialized with a value of type `int*`.

---

## Ex 2.25
* **Exercise:** Determine the types and values of each of the following variables.
* **Solution:**

### (a)
| Variable | Type | Value |
| :--- | :--- | :--- |
| `ip` | `int*` | `nullptr` if global; otherwise indeterminate |
| `r` | `int` | Compilation error (cannot initialize an `int&` reference with `ip` of type `int*`) |
> **[Correction]:** In `int* ip, &r = ip;`, the type of `r` is `int&` (a reference to `int`), not `int`.

### (b)
| Variable | Type | Value |
| :--- | :--- | :--- |
| `i` | `int` | `0` if global; otherwise indeterminate |
| `ip` | `int*` | `nullptr` |

### (c)
| Variable | Type | Value |
| :--- | :--- | :--- |
| `ip` | `int*` | `nullptr` if global; otherwise indeterminate |
| `ip2` | `int` | `0` if global; otherwise indeterminate |

---

## Ex 2.26
* **Exercise:** Which of the following are legal? For those that are illegal, explain why.
* **Solution:**

* **(a)** A `const` variable must generally be initialized (except when declared using `extern`).
* **(b)** Valid.
* **(c)** Valid.
* **(d)** Since `sz` is `const`, its value cannot be modified.

---

## Ex 2.27
* **Exercise:** Which of the following initializations are legal? Explain why.
* **Solution:**

* **(a)** The initializer for a non-`const` reference must be an lvalue.
* **(b)** Valid, assuming `i2` is an `int`.
* **(c)** Valid.
* **(d)** Valid, assuming `i2` is an `int`.
* **(e)** Valid, assuming `i2` is an `int`.
* **(f)** Strictly speaking, there is no such thing as a `const` reference (it means a reference to `const`). Also, a reference must be initialized.
* **(g)** Valid, assuming `i` is an `int`.

---

## Ex 2.28
* **Exercise:** Explain the following definitions. Identify any that are illegal.
* **Solution:**

* **(a)** Illegal. A `const` pointer must be initialized (must be done explicitly when defined as a local variable).
* **(b)** Illegal. A `const` pointer must be initialized.
* **(c)** Illegal. A `const` object must be initialized.
* **(d)** Illegal. A `const` pointer must be initialized.
* **(e)** Valid.

---

## Ex 2.29
* **Exercise:** Using the variables in the previous exercise, which of the following assignments are legal? Explain why.
* **Solution:**

Assuming the uninitialized variables in the previous exercise were properly initialized:

* **(a)** Valid.
* **(b)** Illegal. Cannot assign the value of a pointer-to-`const` to a non-`const` pointer.
* **(c)** Illegal. Cannot assign the address of a `const int` to a non-`const` pointer.
* **(d)** Valid.
* **(e)** Illegal. Cannot modify the value of a `const` pointer.
* **(f)** Illegal. Cannot modify the value of a `const` object.

---

## Ex 2.30
* **Exercise:** For each of the following declarations indicate whether the object being declared has top-level or low-level `const`.
* **Solution:**

```cpp
const int v2 = 0; int v1 = v2; // v2 has top-level const (non-pointers cannot have low-level const).

int *p1 = &v1, &r1 = v1; // Neither p1 nor r1 has top-level or low-level const.

const int *p2 = &v2, *const p3 = &i, &r2 = v2;
// p2 has low-level const; p3 has both top-level and low-level const; r2 has low-level const.
```
> **[Correction]:** In the original note for the first line, it stated `v1 has top level const`, which was a typo for `v2` (`v1` is a plain non-`const` `int`).

---

## Ex 2.31
* **Exercise:** Given the declarations in the previous exercise determine whether the following assignments are legal. Explain how the top-level or low-level `const` applies in each case.
* **Solution:**

```cpp
r1 = v2; // Legal. Top-level const of v2 is ignored.

p1 = p2; // Illegal. Low-level const must match; const int* cannot be converted to int*.

p2 = p1; // Legal. int* can be converted to const int*.

p1 = p3; // Illegal. Low-level const must match; const int* cannot be converted to int*.

p2 = p3; // Legal. Top-level const of p3 is ignored.
```

---

## Ex 2.32
* **Exercise:** Is the following code legal or not? If not, how might you make it legal?
* **Solution:**

```cpp
int null = 0, *p = null; // Error: cannot initialize an entity of type int* with a value of type int.

int null = 0, *p = &null; // This is how it should be written (or *p = nullptr).
```

---

## Ex 2.33
* **Exercise:** Using the variable definitions from this section, determine what happens in each of these assignments.
* **Solution:**

* `a = 42;` Valid. `a` is an `int`.
* `b = 42;` Valid. `b` is an `int` (top-level `const` in `ci` is ignored).
* `c = 42;` Valid. `c` is an `int` (`cr` is an alias for `ci`, whose top-level `const` is ignored).
* `d = 42;` Illegal. `d` is an `int*`.
* `e = 42;` Illegal. `e` is a `const int*`.
* `g = 42;` Illegal. `g` is a `const int&`; a new value cannot be assigned to a reference to `const`.

---

## Ex 2.34
* **Exercise:** Write a program containing the variables and assignments from the previous exercise to verify your predictions.
* **Solution:**

I wrote the code as shown below and tested everything from `a` to `g`. Just as predicted above, compilation errors occur for `d`, `e`, and `g`, and the error reasons match my predictions.

```cpp
#include <iostream>

int main(){
    int i = 0, &r = i;

    auto a = r;

    const int ci = i, &cr = ci;

    auto b = ci;

    auto c = cr;

    auto d = &i;

    auto e = &ci;

    auto &g = ci;

    std::cout << a << std::endl;
    a = 42;
    std::cout << a << std::endl;

    return 0;
}
```

---

## Ex 2.35
* **Exercise:** Determine the types deduced in each of the following definitions. Once you've figured out the types, write a program to see whether you were correct.
* **Solution:**

```cpp
const int i = 42; // i is a const int.

auto j = i; // j is an int.

const auto &k = i; // k is a const int&. (auto &k = i; would also have worked without issues.)

auto *p = &i; // & of a const int gives a low-level const. p is a const int*.

const auto j2 = i, &k2 = i; // j2 is a const int. k2 is a const int&.
```

---

## Ex 2.36
* **Exercise:** In the following code, determine the type of each variable and the value each variable has when the code finishes.
* **Solution:**

```cpp
int a = 3, b = 4; // a and b are ints.

decltype(a) c = a; // c is an int.

decltype((b)) d = a; // d is an int& bound to a.

++c; // c has the value 4. a has the value 3.

++d; // a has the value 4.
```

---

## Ex 2.37
* **Exercise:** Assignment is an example of an expression that yields a reference type. Determine the type and value of each variable in this code.
* **Solution:**

```cpp
int a = 3, b = 4;

decltype(a) c = a; // c is an int and has the value 3.

decltype(a = b) d = a; // d is an int& bound to a (and has the value 3).
```

---

## Ex 2.38
* **Exercise:** Describe the differences in type deduction between `decltype` and `auto`. Give an example of an expression where `auto` and `decltype` will deduce the same type and an example where they will deduce different types.
* **Solution:**

When a reference appears on the right-hand side of `=`, `auto` deduces the type of the object to which the reference refers. In contrast, when a reference is placed inside parentheses in `decltype`, it deduces a reference type. Furthermore, if the expression inside `decltype`'s parentheses is an lvalue expression, `decltype` always deduces a reference type.

```cpp
int i = 0; // i is an int.
int &r = i; // r is an int& bound to i.

auto j1 = i; // j1 is an int. In this case, there is no difference from decltype.
decltype(i) j2 = i; // j2 is an int.

auto k1 = r; // k1 is an int. auto deduces the type of i (which r refers to), whereas
decltype(r) k2 = i; // k2 is an int& bound to i. decltype deduces the type of r itself.

int *p = &i;
auto l1 = *p; // l1 is an int. auto simply deduces the type of i because *p yields the object i.
decltype(*p) l2; // Error! l2 is an int& and must be initialized. decltype deduces a reference type because *p is an lvalue expression.
```

---

## Ex 2.39
* **Exercise:** Compile the following program to see what happens when you forget the semicolon after a class definition. Remember the message for future reference.
* **Solution:**

It kindly informs you that a `;` is expected after the class definition.

---

## Ex 2.40
* **Exercise:** Write your own version of the `Sales_data` class.
* **Solution:**
[TODO]

---

## Ex 2.41
* **Exercise:** Use your `Sales_data` class to rewrite the exercises in Section 1.5.1, Section 1.5.2, and Section 1.6. For now, you should define your `Sales_data` class in the same file as your `main` function.
* **Solution:**
[TODO]

---

## Ex 2.42
* **Exercise:** Write your own version of the `Sales_data.h` header and use it to rewrite the exercise from Section 2.6.2.
* **Solution:**

I created a header file named `Sales_data.h`. The source code for `Sales_data.h` is as follows:

```cpp
#ifndef SALES_DATA_H
#define SALES_DATA_H

#include <string>

struct Sales_data {
    std::string bookNo;
    unsigned units_sold = 0;
    double revenue = 0.0;
};

#endif
```

I applied `Sales_data.h` to the example code in Section 2.6.2 and it worked properly. Earlier, I had defined the class in the same file without creating a separate header file.
