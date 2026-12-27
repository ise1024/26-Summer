# C++ Primer Chapter 4 Exercises

## Ex 4.1
* **Exercise:** What is the value returned by `5 + 10 * 20 / 2`?
* **Solution:**

`105` (`int`)

---

## Ex 4.2
* **Exercise:** Using Table 4.12 (p. 166), parenthesize the following expressions to indicate the order in which the operands are grouped:
  * `(a) * vec.begin()`
  * `(b) * vec.begin() + 1`
* **Solution:**

* **(a)** `* vec.begin()`
  * `()` is the function call operator.
  * `.` is the member selector operator.
  * `*` is the dereference operator.
  * Using square brackets to avoid confusion with function call parentheses: `[ * [ [ vec.begin ] () ] ]`

* **(b)** `* vec.begin() + 1`
  * `[ [ * [ [ vec.begin ] () ] ] + 1 ]`

---

## Ex 4.3
* **Exercise:** Order of evaluation for most of the binary operators is left undefined to give the compiler opportunities for optimization. This strategy presents a trade-off between efficient code generation and potential pitfalls in the use of the language by the programmer. Do you consider that an acceptable trade-off? Why or why not?
* **Solution:**
[TODO]

---

## Ex 4.4
* **Exercise:** Parenthesize the following expression to show how it is evaluated. Test your answer by compiling the expression (without parentheses) and printing its result.
* **Solution:**

```cpp
( ( ( (12 / 3) * 4 ) + (5 * 15) ) + ( (24 % 4) / 2 ) )
```

---

## Ex 4.5
* **Exercise:** Determine the result of the following expressions:
  * `(a) -30 * 3 + 21 / 5`
  * `(b) -30 + 3 * 21 / 5`
  * `(c) 30 / 3 * 21 % 5`
  * `(d) -30 / 3 * 21 % 4`
* **Solution:**

* **(a)** `-86`
* **(b)** [TODO]
* **(c)** [TODO]
* **(d)** [TODO]

---

## Ex 4.6
* **Exercise:** Write an expression to determine whether an `int` value is even or odd.
* **Solution:**

Since passing an lvalue to an operation that takes an rvalue operand is valid, assuming `int i` is defined:

```cpp
bool odd = true;
odd = i % 2; // The expression on the right-hand side of = evaluates to 0 if i is even, and a nonzero value if i is odd.
```

---

## Ex 4.7
* **Exercise:** What does overflow mean? Show three expressions that will overflow.
* **Solution:**

Exceeding the representable range:

```cpp
char c = 150; // Arithmetic overflow: the computed value exceeds the range of values that the type can represent.
unsigned u = -1; // Arithmetic overflow (wrap-around for unsigned types).
s[5]; // s is a string initialized by "hello". // Buffer overflow.
```

In context, the question was asking about the meaning of arithmetic overflow. Arithmetic overflow and buffer overflow are different: arithmetic overflow occurs when a computed value falls outside the range of values that a given type can represent, whereas buffer overflow refers to an iterator or index accessing memory outside its permitted range.
> **[Correction]:** In C++, `unsigned u = -1;` is well-defined modulo arithmetic (wrapping around to `UINT_MAX`) rather than undefined signed overflow, though it exceeds the unsigned type's direct range. Also, `char c = 150;` causes signed overflow (implementation-defined behavior) if `char` is signed on the platform.

---

## Ex 4.8
* **Exercise:** Explain when operands are evaluated in the logical `AND`, logical `OR`, and equality operators.
* **Solution:**

The logical operators `&&` and `||` always evaluate their left-hand operand first. The necessary and sufficient condition for the right-hand operand to be evaluated is that the left-hand operand does not determine the result of the operation (short-circuit evaluation). The `==` operator evaluates both operands when they can be converted to a comparable common type (smaller types are converted to larger types to prevent loss of information).

---

## Ex 4.9
* **Exercise:** Explain the behavior of the condition in the following `if`:
  ```cpp
  const char *cp = "Hello World";
  if (cp && *cp)
  ```
* **Solution:**

```cpp
const char *cp = "Hello World"; // A string literal is an array, and in most expressions an array converts to a pointer to its first char. cp points to the const char 'H'.
if (cp && *cp) // Since cp is not nullptr, cp is nonzero. The char 'H' pointed to by *cp is also nonzero. Thus, the condition evaluates to true.
```

---

## Ex 4.10
* **Exercise:** Write the condition for a `while` loop that would read `int`s from the standard input and stop when the value read is equal to `42`.
* **Solution:**

```cpp
int i = 0;
while ( cin >> i && i != 42 ) {/* ... */}
```

---

## Ex 4.11
* **Exercise:** Write an expression that tests four values, `a`, `b`, `c`, and `d`, and ensures that `a` is greater than `b`, which is greater than `c`, which is greater than `d`.
* **Solution:**

```cpp
if ( c > d && b > c && a > b )
```

---

## Ex 4.12
* **Exercise:** Assuming `i`, `j`, and `k` are all `int`s, explain what `i != j < k` means.
* **Solution:**

```cpp
i != j < k
```

The expression above evaluates `j < k` first. The subexpression `j < k` yields `true` if `j` is less than `k`, and `false` otherwise. The `!=` operator converts the resulting `true` or `false` to `int` (`1` or `0`), and compares it with the value of `i`. If it equals `i`, the expression yields `false`; otherwise, it yields `true`.

---

## Ex 4.13
* **Exercise:** What are the values of `i` and `d` after each assignment?
  ```cpp
  int i; double d;
  (a) d = i = 3.5;
  (b) i = d = 3.5;
  ```
* **Solution:**

* **(a)** `d = i = 3.5;` // `i` is `3`, `d` is `3.0` (`3`)
* **(b)** `i = d = 3.5;` // `i` is `3`, `d` is `3.5`

---

## Ex 4.14
* **Exercise:** Explain what happens in each of the `if` tests:
  ```cpp
  if (42 = i) // ...
  if (i = 42) // ...
  ```
* **Solution:**

* `if (42 = i)`: Invalid expression. The left-hand operand of `=` must be a modifiable lvalue.
* `if (i = 42)`: The expression inside the parentheses assigns `42` to `i` and yields `i`. Since `42` is a nonzero integer, it converts to `true` (`bool`).

---

## Ex 4.15
* **Exercise:** The following assignment is illegal. Why? How would you correct it?
  ```cpp
  double dval; int ival; int *pi;
  dval = ival = pi = 0;
  ```
* **Solution:**

`pi` has type `int*` and `ival` has type `int`, so `pi` cannot be assigned to `ival`.

```cpp
pi = &ival; // Or pi = 0; separately
dval = ival = 0;
```

---

## Ex 4.16
* **Exercise:** Although the following are legal, they probably do not behave as the programmer expects. Why? Rewrite the expressions as you think they should be.
  * `(a) if (p = getPtr() != 0)`
  * `(b) if (i = 1024)`
* **Solution:**

* **(a)**
  ```cpp
  if ( p = getPtr() != 0 )
  ```
  Because the `!=` operator has higher precedence than `=`, `0` or `1` is assigned to `p` regardless of the pointer returned by `getPtr()`.

  ```cpp
  if ( (p = getPtr()) != 0 ) // Should be fixed like this.
  ```

* **(b)**
  ```cpp
  if ( i = 1024 )
  ```
  The expression inside the parentheses assigns `1024` to `i`, which makes `i` a nonzero value that converts to `true`, so the `if` condition is always true.

  ```cpp
  if ( i == 1024 ) // This is likely what was intended.
  ```
> **[Correction]:** In **(a)**, the original note omitted parentheses after `getPtr` (`getPtr` instead of `getPtr()`), which has been corrected to `(p = getPtr()) != 0`.

---

## Ex 4.17
* **Exercise:** Explain the difference between prefix and postfix increment.
* **Solution:**

Prefix increment increments its operand and yields the incremented operand (as an lvalue). Postfix increment yields a copy of the operand's original value (as an rvalue) and then increments the operand.

---

## Ex 4.18
* **Exercise:** What would happen if the `while` loop on page 148 that prints the elements from a `vector` used the prefix increment operator?
* **Solution:**

If the prefix increment operator were used, it would start printing from the second element. Moreover, if `v` contains no negative values, `++pbeg` would reach `v.end()` at the end of the loop, and dereferencing `++pbeg` would cause out-of-bounds undefined behavior.

---

## Ex 4.19
* **Exercise:** Given that `ptr` points to an `int`, that `vec` is a `vector<int>`, and that `ival` is an `int`, explain the behavior of each of these expressions. Which, if any, are likely to be incorrect? Why? How might each be corrected?
  * `(a) ptr != 0 && *ptr++`
  * `(b) ival++ && ival`
  * `(c) vec[ival++] <= vec[ival]`
* **Solution:**

* **(a)** `ptr != 0 && *ptr++`
  * Valid, because the `&&` operator evaluates its left-hand operand first. The expression means: `(ptr is not nullptr) AND (the dereferenced value of ptr is nonzero)`, and `ptr` is incremented immediately afterward.

* **(b)** `ival++ && ival`
  * Valid, because the `&&` operator evaluates its left-hand operand first. The expression means: `(ival is nonzero) AND (ival + 1 is nonzero)`.

* **(c)** `vec[ival++] <= vec[ival]`
  * Invalid (undefined behavior), because whether `ival++` or `ival` is evaluated first is undefined. It should be fixed as follows:
  ```cpp
  vec[ival] <= vec[ival + 1];
  ++ival;
  ```

---

## Ex 4.20
* **Exercise:** Assuming that `iter` is a `vector<string>::iterator`, indicate which, if any, of the following expressions are legal. Explain the behavior of the legal expressions and why those that aren't legal are in error.
* **Solution:**

* **(a)** `*iter++;` // Valid. Dereferences `iter` and increments `iter`.
* **(b)** `(*iter)++;` // Invalid. The object pointed to by `iter` is of type `string`, and `string` cannot be incremented.
* **(c)** `*iter.empty();` // Invalid. `iter` is an iterator (not an object with an `empty` member), and `.` has higher precedence than `*`.
* **(d)** `iter->empty();` // Valid. Equivalent to `(*iter).empty()`; calls the `empty` member of the object pointed to by `iter`.
* **(e)** `++*iter;` // Invalid. The object pointed to by `iter` is of type `string`, and `string` cannot be incremented.
* **(f)** `iter++->empty();` // Valid. Calls `empty()` on the object `iter` originally pointed to, and increments `iter`. (Note that `++iter->empty();` is invalid because `iter->empty()` yields a `bool` rvalue.)
> **[Correction]:** In **(f)**, `iter++->empty()` is equivalent to `(*iter++).empty()` (calling `empty()` on the current string and advancing `iter`), rather than `((*iter).empty())++` (since `empty()` returns a `bool`, which cannot be post-incremented in modern C++).

---

## Ex 4.21
* **Exercise:** Write a program to use a conditional operator to find the elements in a `vector<int>` that have odd value and double the value of each such element.
* **Solution:**

```cpp
#include <iostream>
#include <vector>

using std::vector;
using std::cout; using std::endl;

int main(){
    vector<int> ivec{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (auto &i : ivec){
        i = (i % 2) ? i * 2 : i ;
    }

    return 0;
}
```

---

## Ex 4.22
* **Exercise:** Extend the program that assigned high pass, pass, and fail grades to also assign low pass for grades between 60 and 75 inclusive. Write two versions: one version that uses only conditional operators; the other should use one or more `if` statements. Which version do you think is easier to understand and why?
* **Solution:**

```cpp
finalgrade = (grade > 90) ? "high pass"
    : (grade > 75) ? "pass"
    : (grade < 60) ? "fail" : "low pass";
```

---

## Ex 4.23
* **Exercise:** The following expression fails to compile due to operator precedence. Using Table 4.12 (p. 166), explain why it fails. How would you fix it?
* **Solution:**

```cpp
string s = "word";
string pl = s + ((s[s.size() - 1] == 's') ? "" : "s");
```

---

## Ex 4.24
* **Exercise:** Our program that distinguished between high pass, pass, and fail depended on the fact that the conditional operator is right associative. Describe how that operator would be evaluated if the operator were left associative.
* **Solution:**

In mathematics, ternary operations are written in standard function notation with explicit parentheses and commas, such as $f(x, y, z)$, and logical branches like the conditional operator are visually separated using a large curly brace (piecewise definition). Because there is little room for ambiguity, syntax parsing rules are unnecessary, aside from conventions for binary operations like $a - b - c = (a - b) - c$ (left-associative) and $a^{b^c} = a^{(b^c)}$ (right-associative).

When writing code, symbols are written sequentially in a single line, requiring strict parsing rules. In programming, left/right associativity is a parsing rule that intervenes when ambiguity arises in grouping operators of the same precedence.

The conditional operator is right-associative. If it were left-associative, the expression:

```cpp
finalgrade = (grade > 90) ? "high pass"
    : (grade > 75) ? "pass"
    : (grade < 60) ? "fail" : "low pass";
```

would be grouped as:

```cpp
finalgrade =
    ( ( (grade > 90) ? "high pass" : (grade > 75) )
    ? "pass" : (grade < 60) )
    ? "fail" : "low pass";
```

Note that if written as below, no ambiguity arises in the inner branch, though right-associativity still governs nested conditional operators:

```cpp
finalgrade = (grade <= 90) ? (grade < 60) ? "fail" : "pass" : "high pass";
```
> **[Correction]:** Note that in C++, *most* binary operators are actually **left-associative** (such as arithmetic, relational, and logical operators), while assignment and conditional operators are right-associative.

---

## Ex 4.25
* **Exercise:** What is the value of `~'q' << 6` on a machine with 32-bit `int`s and 8-bit `char`s, that uses Latin-1 character set in which `'q'` has the bit pattern `01110001`?
* **Solution:**

| Expression | Bit Pattern |
| :--- | :--- |
| `'q'` | `01110001` |
| `~'q'` | `24 higher-order bits all 1` `10001110` |
| `~'q' << 6` | `18 higher-order bits all 1` `10001110` `000000` |

Grouped into 1-byte (8-bit) units:

| Expression | Bit Pattern (Byte-aligned) |
| :--- | :--- |
| `'q'` | `01110001` |
| `~'q'` | `24 higher-order bits all 1` `10001110` |
| `~'q' << 6` | `16 higher-order bits all 1` `11100011` `10000000` |
> **[Correction]:** In the byte-aligned table's last row, shifting `...11111111 10001110` left by 6 bits produces `...11111111 11100011 10000000` (with `1` in the MSB of the lowest byte rather than `0`, corresponding to `-7296` in two's complement).

---

## Ex 4.26
* **Exercise:** In our grading example in this section, what would happen if we used `unsigned int` as the type for `quiz1`?
* **Solution:**
[TODO]

---

## Ex 4.27
* **Exercise:** What is the result of each of these expressions?
  ```cpp
  unsigned long ul1 = 3, ul2 = 7;
  (a) ul1 & ul2
  (b) ul1 | ul2
  (c) ul1 && ul2
  (d) ul1 || ul2
  ```
* **Solution:**
[TODO]

---

## Ex 4.28
* **Exercise:** Write a program to print the size of each of the built-in types.
* **Solution:**

```cpp
#include <iostream>

using std::cout, std::endl;

int main(){
    cout << sizeof (bool) << endl
    << sizeof (char) << endl
    << sizeof (wchar_t) << endl
    << sizeof (char16_t) << endl
    << sizeof (char32_t) << endl
    << sizeof (short) << endl
    << sizeof (int) << endl
    << sizeof (long) << endl
    << sizeof (long long) << endl
    << sizeof (float) << endl
    << sizeof (double) << endl
    << sizeof (long double) << endl;

    return 0;
}
```

---

## Ex 4.29
* **Exercise:** Predict the output of the following code and explain your reasoning. Now run the program. Is the output what you expected? If not, figure out why.
* **Solution:**

* **Prediction:**
  * `8` (since `32 / 4`)
  * `2` (since `8 / 4`)

* **Actual output:**
  * `10`
  * `2`

`sizeof` does not convert an array into a pointer. `sizeof(ia) / sizeof(*ia)` yields the number of elements in the array.

---

## Ex 4.30
* **Exercise:** Using Table 4.12 (p. 166), parenthesize the following expressions to match the default evaluation:
  * `(a) sizeof x + y`
  * `(b) sizeof p->mem[i]`
  * `(c) sizeof a < b`
  * `(d) sizeof f()`
* **Solution:**

* **(a)** `(sizeof x) + y`
* **(b)** `sizeof ((p->mem)[i])` // Left-associative
* **(c)** `(sizeof a) < b`
* **(d)** `sizeof (f())`

---

## Ex 4.31
* **Exercise:** The program in this section used the prefix increment and decrement operators. Explain why we used prefix and not postfix. What changes would have to be made to use the postfix versions? Rewrite the program using postfix operators.
* **Solution:**

Functionally, there is no difference whether prefix increment or postfix increment is used here. However, using postfix increment wastes memory and computation time because it must create and return a copy of the original value.

---

## Ex 4.32
* **Exercise:** Explain the following loop:
  ```cpp
  constexpr int size = 5;
  int ia[size] = {1,2,3,4,5};
  for (int *ptr = ia, ix = 0;
       ix != size && ptr != ia+size;
       ++ix, ++ptr) { /* ... */ }
  ```
* **Solution:**

The loop continues until `ix` reaches `5` (`size`) and `int* ptr` points to one past the last element in `ia`, incrementing both `ix` and `ptr` on each iteration.

---

## Ex 4.33
* **Exercise:** Using Table 4.12 (p. 166) explain what the following expression does:
  ```cpp
  someValue ? ++x, ++y : --x, --y
  ```
* **Solution:**

Because the comma operator `,` has the lowest precedence of all operators, the expression is grouped as:

```cpp
(someValue ? ++x, ++y : --x), --y // This expression always yields --y as its result.
```

---

## Ex 4.34
* **Exercise:** Given the variable definitions in this section, explain what conversions take place in the following expressions:
  * `(a) if (fval)`
  * `(b) dval = fval + ival;`
  * `(c) dval + ival * cval;`
* **Solution:**

* **(a)** `if (fval)` // `fval` is converted to `bool`.
* **(b)** `dval = fval + ival;` // `ival` is converted to `float`, then the result of the addition is converted to `double`.
* **(c)** `dval + ival * cval;` // `cval` is promoted to `int`, then the result of the product is converted to `double`.

---

## Ex 4.35
* **Exercise:** Given the following definitions, identify the implicit type conversions, if any, that take place:
  ```cpp
  char cval; int ival; unsigned int ui;
  float fval; double dval;
  (a) cval = 'a' + 3;
  (b) fval = ui - ival * 1.0;
  (c) dval = ui * fval;
  (d) cval = ival + fval + dval;
  ```
* **Solution:**

* **(a)** `cval = 'a' + 3;` // `'a'` is promoted to `int`, then the result of the addition is converted to `char`.
* **(b)** `fval = ui - ival * 1.0;` // `ival` is converted to `double`, then `ui` is converted to `double` (since `1.0` is a `double` literal), and the result of the right-hand side expression is converted to `float`.
* **(c)** `dval = ui * fval;` // `ui` is converted to `float` (or `double` depending on size), and the result of `ui * fval` is converted to `double`.
* **(d)** `cval = ival + fval + dval;` // `ival` is converted to `float`, the result of `ival + fval` is converted to `double`, and the final result is converted to `char`.
> **[Correction]:** In **(b)**, `1.0` is a `double` literal (not `float`), so `ival` and `ui` are both converted to `double` during the arithmetic evaluation before the final `double` result is narrowed to `float` upon assignment to `fval`.

---

## Ex 4.36
* **Exercise:** Assuming `i` is an `int` and `d` is a `double`, write the expression `i *= d` so that it does integral, rather than floating-point, multiplication.
* **Solution:**

```cpp
i *= static_cast<int>(d); // Or static_cast<long long>(d)
```

---

## Ex 4.37
* **Exercise:** Rewrite each of the following old-style casts to use a named cast:
  ```cpp
  int i; double d; const string *ps; char *pc; void *pv;
  (a) pv = (void*)ps;
  (b) i = int(*pc);
  (c) pv = &d;
  (d) pc = (char*) pv;
  ```
* **Solution:**
[TODO]

---

## Ex 4.38
* **Exercise:** Explain the following expression:
  ```cpp
  double slope = static_cast<double>(j/i);
  ```
* **Solution:**

Cast the result of `j / i` to `double` using `static_cast` and then assign it to `slope`.

Note that if the intention was to avoid truncating the remainder during integer division, it should have been written as `double slope = static_cast<double>(j) / i;`.
