# C++ Primer Chapter 3 Exercises

## Ex 3.1
* **Exercise:** Rewrite the exercises from Section 1.4.1 and Section 2.6.2 with appropriate `using` declarations.
* **Solution:**
[TODO]

---

## Ex 3.2
* **Exercise:** Write a program to read the standard input a line at a time. Modify your program to read a word at a time.
* **Solution:**

I wrote something slightly more interesting than what was asked.

```cpp
#include <iostream>
#include <string>

using std::string;
using std::cin, std::cout, std::endl;

int main(){
    string line, text;

    while(getline(cin, line)){
        text = text + "
" + line; // because line does not include a newline, we must write our own.
    }

    cout << text << endl;

    return 0;
}
```

For a program that reads a word at a time, simply replace the `while` loop's condition with `cin >> line`.

---

## Ex 3.3
* **Exercise:** Explain how whitespace characters are handled in the `string` input operator and in the `getline` function.
* **Solution:**

The `>>` operator stops reading when it encounters whitespace and overwrites its right-hand operand with the characters read (excluding whitespace). The `getline` function reads characters including whitespace until it encounters a newline, and overwrites the passed `string` with the characters read (excluding the newline).

---

## Ex 3.4
* **Exercise:** Write a program to read two `string`s and report whether the `string`s are equal. If not, report which of the two is larger. Now, change the program to report whether the `string`s have the same length, and if not, report which is longer.
* **Solution:**

First program:

```cpp
#include <iostream>
#include <string>

using std::string;
using std::cin, std::cout, std::endl;

int main(){
    string s1, s2;
    
    cin >> s1 >> s2;

    if (s1 == s2){
        cout << "The two strings are equal" << endl;
    }
    else{
        if (s1 > s2){
            // s1 >= s2 and s1 <= s2 hold simultaneously if and only if s1 == s2.
            // If s1 != s2, it must be either s1 > s2 or s1 < s2.
            
            cout << "s1 > s2" << endl;
        }
        else {
            cout << "s1 < s2" << endl;
        }
    }

    return 0;
}
```

The second program is a simple task that can be done using `size()`.

---

## Ex 3.5
* **Exercise:** Write a program to read `string`s from the standard input, concatenating what is read into one large `string`. Print the concatenated `string`. Next, change the program to separate adjacent input `string`s by a space.
* **Solution:**

It is not much different from what was done in Ex 3.2.

---

## Ex 3.6
* **Exercise:** Use a range `for` to change all the characters in a `string` to `'X'`.
* **Solution:**

```cpp
#include <iostream>
#include <string>

using std::string;
using std::cin, std::cout, std::endl;

int main(){
    string s;
    getline(cin, s);

    for (auto &c : s){
        c = 'x';
    }

    cout << s << endl;

    return 0;
}
```

---

## Ex 3.7
* **Exercise:** What would happen if you define the loop control variable in the previous exercise as type `char`? Predict the results and then change your program to use a `char` to see if you were right.
* **Solution:**

* **Prediction:** Even if `auto` is changed to `char`, it will run without any issues because `s` only contains `char` elements anyway.
* **Result:** It runs without any issues.
> **[Correction]:** If `auto &c` is changed to a non-reference `char c`, `c` becomes a copy of each character rather than a reference to it, so modifying `c` inside the loop leaves the original `string` `s` unchanged (though the program compiles and runs without error). Using `char &c` modifies `s` as intended.

---

## Ex 3.8
* **Exercise:** Rewrite the program in the first exercise, first using a `while` and again using a traditional `for` loop. Which of the three approaches do you prefer and why?
* **Solution:**

The range `for` version was the most concise, followed by the traditional `for` version. However, while I wrote a program that overwrites all `char` values in `s` (including spaces) with `'x'`, if you were writing a program that checks for whitespace and only overwrites non-whitespace characters with `'x'`, the traditional `for` version might feel more concise than the range `for` version. The difference lies in whether the whitespace condition goes inside the `for`'s `()` or inside its `{}`.

### `while` loop version
```cpp
#include <iostream>
#include <string>

using std::string;
using std::cin, std::cout, std::endl;

int main(){
    string s;
    getline(cin, s);

    decltype(s.size()) index = 0;

    while(index < s.size()){
        s[index] = 'x';
        ++index;
    }
    
    cout << s << endl;

    return 0;
}
```

### Traditional `for` loop version
```cpp
#include <iostream>
#include <string>

using std::string;
using std::cin, std::cout, std::endl;

int main(){
    string s;
    getline(cin, s);

    for(decltype(s.size()) index = 0; index != s.size(); ++index){
        s[index] = 'x';
    }

    cout << s << endl;

    return 0;
}
```

---

## Ex 3.9
* **Exercise:** What does the following program do? Is it valid? If not, why not?
* **Solution:**

`s` is default-initialized as an empty `string`. Since `s.size()` is `0` for an empty `string`, attempting to access a value using a subscript (`s[0]`) always causes undefined behavior.

---

## Ex 3.10
* **Exercise:** Write a program that reads a `string` of characters including punctuation and writes what was read but with the punctuation removed.
* **Solution:**

I thought it would be a simple problem using the `ispunct()` function, but it turned out to be quite tricky.

```cpp
#include <iostream>
#include <string>
#include <cctype>

using std::string;
using std::cin; using std::cout; using std::endl;

int main(){
    string s1, s2;
    getline(cin, s1);

    for(auto c : s1){
        if(!ispunct(c)){
            s2 += c;
        }
    }

    cout << s2 << endl;

    return 0;
}
```

---

## Ex 3.11
* **Exercise:** Is the following range `for` legal? If so, what is the type of `c`?
* **Solution:**

The range `for` loop in the problem is syntactically valid. Any element in `s` (let's call it `d`) has type `const char`, so the range `for` loop is equivalent to doing `auto &c = d;` for each `d`. The type of `c` is automatically deduced as `const char&`.

---

## Ex 3.12
* **Exercise:** Which, if any, of the following `vector` definitions are in error? For those that are legal, explain what the definition does. For those that are not legal, explain why they are illegal.
* **Solution:**

* **(a)** Valid. Defines a `vector` `ivec` of type `vector<vector<int>>` and initializes it as an empty `vector`.
* **(b)** Illegal. A `vector` `svec` of type `vector<string>` cannot be initialized with `ivec` of type `vector<vector<int>>`.
* **(c)** Valid. Defines a `vector` `svec` of type `vector<string>` and initializes it with 10 elements each having the value `"null"`.

---

## Ex 3.13
* **Exercise:** How many elements are there in each of the following `vector`s? What are the values of the elements?
* **Solution:**

* **(a)** No elements (an empty `vector`).
* **(b)** 10 `int`s with value `0`.
* **(c)** 10 `int`s with value `42`.
* **(d)** 1 `int` with value `10`.
* **(e)** 2 `int`s with values `10` and `42`.
* **(f)** 10 empty `string`s.
* **(g)** 10 `string`s with value `"hi"`.

---

## Ex 3.14
* **Exercise:** Write a program to read a sequence of `int`s from `cin` and store those values in a `vector`.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using std::string;
using std::cin; using std::cout; using std::endl;
using std::vector;

int main(){
    vector<int> ivec;

    for (int input = 0; cin >> input;){
        ivec.push_back(input);
    }

    for (auto i : ivec){
        cout << i << " ";
    }

    cout << endl;

    return 0;
}
```

---

## Ex 3.15
* **Exercise:** Repeat the previous program but read `string`s this time.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using std::string;
using std::cin; using std::cout; using std::endl;
using std::vector;

int main(){
    vector<string> svec;

    for (string input; cin >> input;){
        svec.push_back(input);
    }

    for (auto s : svec){
        cout << s << endl;
    }

    return 0;
}
```

---

## Ex 3.16
* **Exercise:** Write a program to print the size and contents of the `vector`s from Exercise 3.13. Check whether your answers to that exercise were correct. If not, restudy Section 3.3.1 until you understand why you were wrong.
* **Solution:**
[TODO]

---

## Ex 3.17
* **Exercise:** Read a sequence of words from `cin` and store the values in a `vector`. After you've read all the words, process the `vector` and change each word to uppercase. Print the transformed elements, eight words to a line.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using std::string;
using std::cin; using std::cout; using std::endl;
using std::vector;

int main(){
    vector<string> svec;
    vector<vector<string>::size_type> index_container;

    for (string input; cin >> input;){
        svec.push_back(input);
    }

    for (vector<string>::size_type index = 0; index != svec.size(); ++index){
        bool changed = false;
        vector<string>::size_type changed_index = 0;

        for (auto &c : svec[index]){
            if (islower(c)){
                c = toupper(c);
                changed_index = index;
                changed = true;
            }
        }

        if (changed){
            index_container.push_back(changed_index);
        }
    }

    for (auto i : index_container){
        cout << i << " ";
    }

    cout << endl;

    unsigned eight_counter = 0;
    for(auto i : index_container){
        cout << svec[i] << " ";
        ++eight_counter;
        if (eight_counter % 8 == 0){
            cout << endl;
        }
    }

    return 0;
}
```

---

## Ex 3.18
* **Exercise:** Is the following program legal? If not, how might you fix it?
* **Solution:**

Illegal. `ivec` is default-initialized as an empty `vector`. Because `ivec.size()` is `0` for an empty `vector`, attempting to access a value using a subscript (`ivec[0]`) always causes undefined behavior.

Use `push_back` instead.

---

## Ex 3.19
* **Exercise:** List three ways to define a `vector` and give it ten elements, each with the value `42`. Indicate whether there is a preferred way to do so and why.
* **Solution:**

The second approach (`ivec2`) was the most convenient.

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using std::string;
using std::cin; using std::cout; using std::endl;
using std::vector;

int main(){
    vector<int> ivec1{42, 42, 42, 42, 42, 42, 42, 42, 42, 42};
    vector<int> ivec2(10, 42);
    vector<int> ivec3;
    for (int i = 0; i != 10; ++i){
        ivec3.push_back(42);
    }

    for(auto i : ivec1){
        cout << i << " ";
    }

    cout << endl;

    for(auto i : ivec2){
        cout << i << " ";
    }

    cout << endl;

    for(auto i : ivec3){
        cout << i << " ";
    }

    cout << endl;

    return 0;
}
```

---

## Ex 3.20
* **Exercise:** Read a set of integers into a `vector`. Print the sum of each pair of adjacent elements. Change your program so that it prints the sum of the first and last elements, followed by the sum of the second and second-to-last, and so on.
* **Solution:**
[TODO]

---

## Ex 3.21
* **Exercise:** Redo the first exercise from Section 3.3.3 using iterators.
* **Solution:**
[TODO]

---

## Ex 3.22
* **Exercise:** Revise the loop that printed the first paragraph in `text` to instead change the elements in `text` that correspond to the first paragraph to all uppercase. After you've updated `text`, print its contents.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using std::string; using std::vector;
using std::cout; using std::cin; using std::endl;

int main(){
    vector<string> text;

    for (auto it = text.begin(); it != text.end() && !it->empty(); ++it){
        for (auto &c : *it){
            c = toupper(c);
        }
        cout << *it << endl;
    }

    return 0;
}
```
> **[Correction]:** In the inner range `for` loop, `for (auto c : *it)` was changed to `for (auto &c : *it)` so that `toupper(c)` modifies the characters inside `text` by reference rather than modifying a local copy.

---

## Ex 3.23
* **Exercise:** Write a program to create a `vector` with ten `int` elements. Using an iterator, assign each element a value that is twice its current value. Test your program by printing the `vector`.
* **Solution:**

```cpp
#include <iostream>
#include <vector>

using std::cout; using std::cin; using std::endl;
using std::vector;

int main(){
    vector<int> ivec = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (auto it = ivec.begin(); it != ivec.end(); ++it){
        *it *= *it;
    }

    for (int i : ivec){
        cout << i << " ";
    }

    return 0;
}
```
> **[Correction]:** Note that the exercise asks to assign each element *twice* its current value (`*it *= 2;`), whereas the code above squares each element (`*it *= *it;`).

---

## Ex 3.24
* **Exercise:** Redo the last exercise from Section 3.3.3 using iterators.
* **Solution:**

I had planned to skip Ex 3.20, but since an exercise came up asking to redo it using iterators, I ended up implementing it after all.

```cpp
#include <iostream>
#include <vector>

using std::cout; using std::cin; using std::endl;
using std::vector;

int main(){
    vector<int> ivec;

    for(int input = 0; cin >> input;){
        ivec.push_back(input);
    }

    auto beg = ivec.begin(), end = ivec.end() - 1;

    while(beg <= end){
        cout << *beg + *end << endl;
        ++beg;
        --end;
    }

    return 0;
}
```
> **[Correction]:** If `ivec` is empty, `ivec.end() - 1` causes undefined behavior. Adding an empty-check (`if (ivec.empty()) return 0;`) prevents this.

---

## Ex 3.25
* **Exercise:** Rewrite the grade clustering program from Section 3.3.3 using iterators instead of subscripts.
* **Solution:**

```cpp
#include <iostream>
#include <vector>

using std::vector;
using std::cout; using std::cin; using std::endl;

int main(){
    vector<unsigned> scores(11, 0);
    unsigned grade;

    while(cin >> grade){
        if (grade <= 100){
            auto it = scores.begin();
            it += grade/10;
            ++ *it;
        }
    }

    for (auto u : scores){
        cout << u << " ";
    }

    cout << endl;

    return 0;
}
```

---

## Ex 3.26
* **Exercise:** In the binary search program on page 112, why did we write `mid = beg + (end - beg) / 2;` instead of `mid = (beg + end) / 2;`?
* **Solution:**

`mid` is an iterator type (specifically `vector<string>::iterator` if `text` is a `vector<string>`), while `(end - beg) / 2` has type `difference_type`, and iterators do not support adding two iterators together (`beg + end` is illegal). Instead, iterators support the `iter + n` operation, so `mid = beg + (end - beg) / 2` is syntactically valid. In `iter + n`, `iter` is an iterator type and `n` is an integral type (`difference_type` is a signed integral type).

---

## Ex 3.27
* **Exercise:** Assuming `txt_size` is a function that takes no arguments and returns an `int` value, which of the following definitions are illegal? Explain why.
* **Solution:**

```cpp
unsigned buf_size = 1024;
```

* **(a)** Illegal. The dimension of an array must be a constant expression.
* **(b)** Valid.
* **(c)** Illegal. `txt_size()` is not a constant expression; it must be marked `constexpr` to be evaluated as a constant expression. (Mathematically, a nullary function taking no inputs and returning an `int` has a singleton domain and thus a constant output, yet C++ requires `constexpr` for compile-time evaluation.)
* **(d)** Illegal. The number of `char` values in the `"fundamental"` string literal is 12 including the null terminator, so it does not fit into `char st[11]`.

---

## Ex 3.28
* **Exercise:** What are the values in each of the following arrays?
* **Solution:**

```cpp
string sa[10]; // sa is an array containing 10 empty strings.

int ia[10]; // Defined in the global namespace, so ia is an array containing 10 ints initialized to 0.

int main() {
    string sa2[10]; // sa2 is an array containing 10 empty strings.

    int ia2[10]; // Defined inside a function body, so ia2 is an array containing 10 ints with undefined values.
}
```

---

## Ex 3.29
* **Exercise:** List some of the drawbacks of using an array instead of a `vector`.
* **Solution:**

First, built-in arrays have a fixed size. Second, whereas `vector` automatically invokes its constructor to initialize elements cleanly, built-in arrays leave elements with uninitialized garbage values if not explicitly initialized. Third, built-in arrays cannot be copy-initialized or assigned directly from another array, and their declaration syntax is cumbersome—especially when `std::array` or `std::vector` exists as a better alternative.

---

## Ex 3.30
* **Exercise:** Identify the indexing errors in the following code.
* **Solution:**

When `ix == array_size`, the subscript goes out of bounds. It should be fixed to `ix < array_size` or `ix != array_size`.

---

## Ex 3.31
* **Exercise:** Write a program to define an array of ten `int`s. Give each element the same value as its position in the array.
* **Solution:**

```cpp
#include <iostream>
#include <array>

using std::cout; using std::cin; using std::endl;

int main(){
    int iarr[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    return 0;
}
```

---

## Ex 3.32
* **Exercise:** Copy the array you defined in the previous exercise into another array. Rewrite your program to use `vector`s.
* **Solution:**

```cpp
#include <iostream>
#include <array>
#include <cstddef>

using std::cout; using std::cin; using std::endl;
using std::array;

int main(){
    int iarr1[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int iarr2[10] = {};

    array<int, 10> iarr3 = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}; // Tried using std::array as well.
    array<int, 10> iarr4 = {};

    for (size_t index = 0; index != 10; ++index){
        iarr2[index] = iarr1[index];
    }

    iarr4 = iarr3; // std::array supports direct copy assignment.

    for (auto i : iarr2){
        cout << i << " ";
    }

    cout << endl;

    for (auto i : iarr3){
        cout << i << " ";
    }

    cout << endl;

    return 0;
}
```

### `vector` version
```cpp
#include <iostream>
#include <vector>
#include <cstddef>

using std::cout; using std::cin; using std::endl;
using std::vector;

int main(){
    vector<int> ivec1{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    vector<int> ivec2(10);

    ivec2 = ivec1;

    for (auto i : ivec2){
        cout << i << " ";
    }

    cout << endl;

    return 0;
}
```

---

## Ex 3.33
* **Exercise:** What would happen if we did not initialize the `scores` array in the program on page 116?
* **Solution:**

An array holding built-in types defined inside a function body will have elements containing garbage (undefined) values if left uninitialized.

---

## Ex 3.34
* **Exercise:** Given that `p1` and `p2` point to elements in the same array, what does the following code do? Are there values of `p1` or `p2` that make this code illegal?
* **Solution:**

It moves `p1` by the distance (offset) from `p1` to `p2`. As long as `p1` and `p2` are valid pointers into the same array (or one past the end), this operation is valid regardless of their values.

---

## Ex 3.35
* **Exercise:** Using pointers, write a program to set the elements in an array to zero.
* **Solution:**

```cpp
#include <iostream>
#include <iterator> // The <iterator> header is required to use begin() and end().
#include <cctype>

using std::cout; using std::endl; using std::end;

int main(){
    int ia[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    for (auto p = ia; p != end(ia); ++p){
        *p = 0;
    }

    for (auto i : ia){
        cout << i << " ";
    }

    return 0;
}
```

---

## Ex 3.36
* **Exercise:** Write a program to compare two arrays for equality. Write a similar program to compare two `vector`s.
* **Solution:**

```cpp
#include <iostream>
#include <iterator>
#include <cstddef>

using std::cout; using std::endl;

int main(){
    int ia1[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int ia2[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int ia3[10] = {1, 2, 3, 4, 5, 6, 7, 9, 0, 8};

    bool same12 = true;
    for (size_t index = 0; index != 10; ++index){
        if(ia1[index] != ia2[index]){
            same12 = false;
        }
    }

    if (same12){
        cout << "ia1 and ia2 are equal." << endl;
    }
    else{
        cout << "ia1 and ia2 are not equal." << endl;
    }

    bool same13 = true;
    for (size_t index = 0; index != 10; ++index){
        if(ia1[index] != ia3[index]){
            same13 = false;
        }
    }
    
    if (same13){
        cout << "ia1 and ia3 are equal." << endl;
    }
    else{
        cout << "ia1 and ia3 are not equal." << endl;
    }

    return 0;
}
```

### `vector` version
```cpp
#include <iostream>
#include <vector>

using std::cout; using std::endl;
using std::vector;

int main(){
    vector<int> ivec1 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    vector<int> ivec2 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    vector<int> ivec3 = {1, 2, 3, 4, 5, 6, 7, 8, 10, 9};

    if(ivec1 == ivec2){
        cout << "ivec1 and ivec2 are equal." << endl;
    }
    else{
        cout << "ivec1 and ivec2 are not equal." << endl;
    }
    
    if(ivec1 == ivec3){
        cout << "ivec1 and ivec3 are equal." << endl;
    }
    else{
        cout << "ivec1 and ivec3 are not equal." << endl;
    }

    return 0;
}
```
