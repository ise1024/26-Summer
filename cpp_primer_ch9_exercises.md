# C++ Primer Chapter 9 Exercises

## Ex 9.1
* **Exercise:** Which is the most appropriate—a `vector`, a `deque`, or a `list`—for the following program tasks? Explain the rationale for your answer. If there is no reason to prefer one or another, explain why.
  * `(a)` Read a fixed number of words, inserting them in the container alphabetically as they are entered. We will see in the next chapter that associative containers are better suited to this problem.
  * `(b)` Read an unknown number of words. Always insert new words at the back. Remove the next value from the front.
  * `(c)` Read an unknown number of integers from a file. Sort the numbers and then print them to standard output.
* **Solution:**

* **(a)** `list` or `forward_list`.
  There is no guarantee that the words are read in alphabetical order, and since `string` is larger than a pointer, a linked-list structure is more advantageous than `vector` for inserting elements in the middle.
  Which of `list` or `forward_list` is more suitable depends on the algorithm used to sort the words in alphabetical order. Because `forward_list` only supports one-way sequential access, the iterator must be reset to `begin()` each time a word is read, whereas `list` does not require that.
  Even if one wanted to store them in an `array` because there is a fixed number of words, one would still have to store them temporarily in a `list` first and then initialize the `array` from the `list`.

* **(b)** `deque`.
  Because elements are always added and removed exclusively at the front and back of the container.

* **(c)** `vector`.
  Even though the numbers need to be sorted, `int` is roughly the same size as a pointer, so there is little advantage to storing them in a linked list. `vector` supports subscripting (random access), making it more convenient to use.

---

## Ex 9.2
* **Exercise:** Define a `list` that holds elements that are `deque`s that hold `int`s.
* **Solution:**

```cpp
list<deque<int>> i_deq_lst;
```

---

## Ex 9.3
* **Exercise:** What are the constraints on the iterators that form iterator ranges?
* **Solution:**

1. `begin` and `end` must point to elements of the same container, or one past the last element of that container.
2. `begin` must not precede `end` in reverse—that is, it must be possible to reach `end` by incrementing `begin` a finite number of times.

---

## Ex 9.4
* **Exercise:** Write a function that takes a pair of iterators to a `vector<int>` and an `int` value. Look for that value in the range and return a `bool` indicating whether it was found.
* **Solution:**

```cpp
bool search_vec(vector<int>::const_iterator begin, vector<int>::const_iterator end, int i) {
    if (begin > end) {
        std::cerr << "invalid input: 'begin > end'" << endl;
        return false;
    }
    while (begin != end) {
        if (*begin == i) {
            return true;
        }
        ++begin;
    }
    return false;
}
```

---

## Ex 9.5
* **Exercise:** Rewrite the previous program to return an iterator to the requested element. Note that the program must handle the case where the element is not found.
* **Solution:**

```cpp
vector<int>::const_iterator search_vec(vector<int>::const_iterator begin, vector<int>::const_iterator end, int i) {
    if (begin > end) {
        std::cerr << "error: invalid input: 'begin > end'" << endl;
        return end;
    }
    while (begin != end) {
        if (*begin == i) {
            return begin;
        }
        ++begin;
    }
    std::cerr << "error: could not find: " << i << " in range." << endl;
    return end;
}
```
> **[Correction]:** Changed the return type from `vector<int>::const_iterator&` to `vector<int>::const_iterator` (by value) to avoid returning a dangling reference to the local parameter `begin` or `end`.

---

## Ex 9.6
* **Exercise:** What is wrong with the following program? How might you correct it?
* **Solution:**

The iterator relational/arithmetic operations listed in Table 3.7 (including `<`) apply only to iterators for `string`, `vector`, `deque`, and `array` (not `list`).

```cpp
while (iter1 != iter2) { /*...*/ }
```

---

## Ex 9.7
* **Exercise:** What type should be used as the index into a `vector` of `int`s?
* **Solution:**

```cpp
vector<int>::size_type
```

---

## Ex 9.8
* **Exercise:** What type should be used to read elements in a `list` of `string`s? To write them?
* **Solution:**

* To read elements:
  ```cpp
  std::string const& // or list<std::string>::const_reference
  ```
* To write elements:
  ```cpp
  std::string& // or list<std::string>::reference
  ```

---

## Ex 9.9
* **Exercise:** What is the difference between the `begin` and `cbegin` functions?
* **Solution:**

`begin` is an overloaded function whose return type (`iterator` or `const_iterator`) is determined by the constness of the container. `cbegin` is a function that always returns a `const_iterator`.

---

## Ex 9.10
* **Exercise:** What are the types of the following four objects?
* **Solution:**

```cpp
vector<int> v1; // vector<int>

const vector<int> v2; // vector<int> const

auto it1 = v1.begin(), it2 = v2.begin();
// it1 is a vector<int>::iterator, it2 is a vector<int>::const_iterator.
// (Note: in a single declaration statement, auto requires all deduced base types to match, so defining it1 and it2 in the same statement is actually a compilation error.)

auto it3 = v1.cbegin(), it4 = v2.cbegin();
// both it3 and it4 are vector<int>::const_iterator.
```
> **[Correction]:** In C++, declaring `auto it1 = v1.begin(), it2 = v2.begin();` in one statement fails to compile because `it1` deduces `iterator` while `it2` deduces `const_iterator`.

---

## Ex 9.11
* **Exercise:** Show an example of each of the six ways to create and initialize a `vector`. Explain what values each `vector` contains.
* **Solution:**

```cpp
vector<int> v; // v is an empty vector.

vector<int> v1(v2); // v1 is a copy of v2.

vector<int> v1 = v2; // v1 is a copy of v2.

vector<int> v1{a, b, c, ...}; // v1 is a copy of {a, b, c, ...}.

vector<int> v1 = {a, b, c, ...}; // v1 is a copy of {a, b, c, ...}.

vector<int> v1(b, e); // v1 is a copy of elements in the range denoted by iterators b and e.
```

---

## Ex 9.12
* **Exercise:** Explain the differences between the constructor that takes a container to copy and the constructor that takes two iterators.
* **Solution:**

The constructor that takes a container to copy requires the container type and element type of the new container to match those of the container being copied. The constructor that takes two iterators only requires the element types in the range to be compatible (convertible, including narrowing conversions).

---

## Ex 9.13
* **Exercise:** How would you initialize a `vector<double>` from a `list<int>`? From a `vector<int>`? Write code to check your answers.
* **Solution:**

```cpp
vector<double> dvec(ilist.begin(), ilist.end()); // ilist is a list<int>

vector<double> dvec(ivec.begin(), ivec.end()); // ivec is a vector<int>
```

---

## Ex 9.14
* **Exercise:** Write a program to assign the elements from a `list` of `char*` pointers to C-style character strings to a `vector` of `string`s.
* **Solution:**

```cpp
list<char const*> clist{"hello", "world"};

vector<string> svec;

svec.assign(clist.begin(), clist.end());
```
> **[Correction]:** Fixed the typo `svecn.assign` to `svec.assign`.

---

## Ex 9.15
* **Exercise:** Write a program to determine whether two `vector<int>`s are equal.
* **Solution:**

```cpp
#include <iostream>
#include <vector>

using std::cout; using std::cin; using std::endl;
using std::vector;

int main() {
    vector<int> ivec1 = {1, 2, 3, 4, 5};
    vector<int> ivec2 = {1, 2, 3, 4, 5};

    if (ivec1 == ivec2) {
        cout << "ivec1 == ivec2" << endl;
    }
    else {
        cout << "ivec1 != ivec2" << endl;
    }

    return 0;
}
```

---

## Ex 9.16
* **Exercise:** Repeat the previous program, but compare elements in a `list<int>` to a `vector<int>`.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <list>

using std::cout; using std::cin; using std::endl;
using std::vector; using std::list;

int main() {
    list<int> ilist = {1, 2, 3, 4, 5};
    vector<int> ivec = {1, 2, 3, 4, 5};

    vector<int> temp(ilist.begin(), ilist.end());

    if (temp == ivec) {
        cout << "ilist == ivec" << endl;
    }
    else {
        cout << "ilist != ivec" << endl;
    }
    return 0;
}
```

---

## Ex 9.17
* **Exercise:** Assuming `c1` and `c2` are containers, what (if any) constraints does the following usage place on the types of `c1` and `c2`?
  ```cpp
  if (c1 < c2)
  ```
* **Solution:**

1. `c1` and `c2` must be the same kind of container and hold elements of the same type.
2. `c1` and `c2` must not be unordered associative containers (nor `std::forward_list` in C++11/14/17, though `<` was added in C++20 before being superseded by `<=>`).
3. An appropriate `<` comparison operator must be defined for the containers' element type.

---

## Ex 9.18
* **Exercise:** Write a program to read a sequence of `string`s from the standard input into a `deque`. Use iterators to write a loop to print the elements in the `deque`.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include <deque>

using std::cout; using std::cin; using std::endl;
using std::string; using std::deque;

int main() {
    deque<string> sdeq;
    string input;

    while (cin >> input) {
        sdeq.push_back(input);
    }

    for (deque<string>::iterator it = sdeq.begin(); it != sdeq.end(); ++it) {
        cout << *it << endl;
    }

    return 0;
}
```

---

## Ex 9.19
* **Exercise:** Rewrite the program from the previous exercise to use a `list`. List the changes you needed to make.
* **Solution:**

Nothing needed to be changed besides replacing `deque` with `list`, because `list` also supports `push_back` as well as iterator `!=` and `++` operations.

```cpp
#include <iostream>
#include <string>
#include <deque>
#include <list>

using std::cout; using std::cin; using std::endl;
using std::string; using std::deque; using std::list;

int main() {
    list<string> slist;
    string input;

    while (cin >> input) {
        slist.push_back(input);
    }

    for (list<string>::iterator it = slist.begin(); it != slist.end(); ++it) {
        cout << *it << endl;
    }

    return 0;
}
```

---

## Ex 9.20
* **Exercise:** Write a program to copy elements from a `list<int>` into two `deque`s. The even-valued elements should go into one `deque` and the odd ones into the other.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include <deque>
#include <list>

using std::cout; using std::cin; using std::endl;
using std::string; using std::deque; using std::list;

int main() {
    list<int> ilist;
    deque<int> even;
    deque<int> odd;

    int input = 0;

    while (cin >> input) {
        ilist.push_back(input);
    }

    for (list<int>::iterator it = ilist.begin(); it != ilist.end(); ++it) {
        if (*it % 2) {
            odd.push_back(*it);
        }
        else {
            even.push_back(*it);
        }
    }

    // check the results
    for (auto i : odd) {
        cout << i << " ";
    }

    cout << endl;

    for (auto i : even) {
        cout << i << " ";
    }

    cout << endl;

    return 0;
}
```

---

## Ex 9.21
* **Exercise:** Explain how the loop from page 345 that used the return value from `insert` to add elements to a `list` would work if we used a `vector` instead.
* **Solution:**

* **Prediction:** It will work the exact same way.
* **Result:** When tested, it produced the same output (each new element is inserted at the front, shifting existing elements back).

---

## Ex 9.22
* **Exercise:** Assuming `iv` is a `vector` of `int`s, what is wrong with the following program? How might you correct it?
* **Solution:**

If `*iter != some_val`, `iter` is never incremented, causing an infinite loop. Even if `*iter == some_val`, after `insert`, `iter` is not advanced past the newly inserted element (and `mid` is invalidated upon reallocation), resulting in an infinite loop.

---

## Ex 9.23
* **Exercise:** In the first program in this section on page 346, what would the values of `val`, `val2`, `val3`, and `val4` be if `c.size()` is `1`?
* **Solution:**

Even when `c.size()` is `1`, nothing special happens—all four variables (`val`, `val2`, `val3`, and `val4`) simply hold the value of that single element in `c`.

---

## Ex 9.24
* **Exercise:** Write a program that fetches the first element in a `vector` using `at`, the subscript operator, `front`, and `begin`. Test your program on an empty `vector`.
* **Solution:**

Depending on the standard library / compiler debug assertions, calling any of them on an empty `vector` terminates with an error/exception:

* Using `at`:
```text
libc++abi: terminating with uncaught exception of type std::out_of_range: vector
zsh: abort      ./primer_ex0921
```

* Using subscript (`v[0]`):
```text
libc++abi: terminating with uncaught exception of type std::out_of_range: vector
zsh: abort      ./primer_ex0921
```

* Using `front()`:
```text
libc++abi: terminating with uncaught exception of type std::out_of_range: vector
zsh: abort      ./primer_ex0921
```

* Dereferencing `begin()` (`*v.begin()`):
```text
libc++abi: terminating with uncaught exception of type std::out_of_range: vector
zsh: abort      ./primer_ex0921
```

---

## Ex 9.25
* **Exercise:** In the program on page 349 that erased a range of elements, what happens if `elem1` and `elem2` are equal? What if `elem2` or both `elem1` and `elem2` are the off-the-end iterator?
* **Solution:**

Nothing is erased. The `erase` function returns an iterator equal to `elem2` (which also equals `elem1`). If both `elem1` and `elem2` are the off-the-end iterator, nothing is erased and the off-the-end iterator is returned.

---

## Ex 9.26
* **Exercise:** Using the following definition of `ia`, copy `ia` into a `vector` and into a `list`. Use the single-iterator form of `erase` to remove the elements with odd values from your `list` and the even values from your `vector`.
* **Solution:**

```cpp
#include <iostream>
#include <list>
#include <vector>
#include <iterator>

using std::cout; using std::cin; using std::endl;
using std::list; using std::vector;
using std::begin; using std::end;

int main() {
    int ia[] = { 0, 1, 1, 2, 3, 5, 8, 13, 21, 55, 89 };
    
    list<int> il(begin(ia), end(ia));
    vector<int> iv(begin(ia), end(ia));

    for (auto it = il.begin(); it != il.end();) {
        if (*it % 2) {
            it = il.erase(it);
        }
        else {
            ++it;
        }
    }

    for (auto it = iv.begin(); it != iv.end();) {
        if ((*it + 1) % 2) {
            it = iv.erase(it);
        }
        else {
            ++it;
        }
    }

    for (auto i : il) {
        cout << i << " ";
    }

    cout << endl;

    for (auto i : iv) {
        cout << i << " ";
    }

    cout << endl;

    return 0;
}
```
> **[Correction]:** In the original code, `il` and `iv` were default-initialized as empty containers without copying `ia` into them. Added `(begin(ia), end(ia))` initializers (and `<iterator>`) so `ia`'s elements are actually copied into `il` and `iv`.

---

## Ex 9.28
* **Exercise:** Write a function that takes a `forward_list<string>` and two additional `string` arguments. The function should find the first `string` and insert the second immediately following the first. If the first `string` is not found, then insert the second `string` at the end of the list.
* **Solution:**

```cpp
#include <iostream>
#include <forward_list>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::forward_list; using std::string;

int main() {
    forward_list<string> sfl = {"hello", "world", "this", "is", "forward", "list"};

    string arg1 = "is";
    string arg2 = "a";

    auto curr = sfl.begin();
    auto prev = sfl.before_begin();

    while (curr != sfl.end()) {
        if (*curr == arg1) {
            prev = sfl.insert_after(curr, arg2);
            break;
        }
        prev = curr;
        ++curr;
    }

    if (curr == sfl.end()) {
        sfl.insert_after(prev, arg2);
    }

    for (auto s : sfl) {
        cout << s << " ";
    }

    cout << endl;

    return 0;
}
```

---

## Ex 9.29
* **Exercise:** Given that `vec` holds 25 elements, what does `vec.resize(100)` do? What if we next wrote `vec.resize(10)`?
* **Solution:**

```cpp
vec.resize(100);
// Adds 75 elements to the back of vec.
// If elements are built-in types, they are value-initialized.
// If elements are class types, they are default-initialized.

vec.resize(10);
// Erases 90 elements from the back of vec.
// Iterators, pointers, and references to the erased elements are invalidated.
```

---

## Ex 9.30
* **Exercise:** What, if any, restrictions does using the version of `resize` that takes a single argument place on the element type?
* **Solution:**

If the element type is a class type, that class must have a default constructor (used when adding new elements).

---

## Ex 9.31
* **Exercise:** The program on page 354 to remove even-valued elements and duplicate odd ones will not work on a `list` or `forward_list`. Why? Revise the program so that it works on these types as well.
* **Solution:**

The iterator arithmetic operations listed in Table 3.7 (including `+=`) apply only to iterators for `string`, `vector`, `deque`, and `array`.

For `list`:
```cpp
list<int> vi = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
auto iter = vi.begin();
while (iter != vi.end()) {
    if (*iter % 2) {
        iter = vi.insert(iter, *iter);
        ++iter; ++iter;
    } else
        iter = vi.erase(iter);
}
```

For `forward_list`, it must be rewritten using `insert_after` and `erase_after` instead of `insert` and `erase` (along with tracking the previous iterator via `before_begin()`).

---

## Ex 9.32
* **Exercise:** In the program on page 354 would it be legal to write the call to `insert` as follows? If not, why not?
  ```cpp
  iter = vi.insert(iter, *iter++);
  ```
* **Solution:**

Illegal (undefined behavior). Because the order of evaluation of arguments in a function call is unspecified, there is a risk that the second argument containing the postfix increment (`*iter++`) is evaluated before the first argument (`iter`).

---

## Ex 9.33
* **Exercise:** In the final example in this section what would happen if we did not assign the result of `insert` to `begin`? Write a program that omits this assignment to see if your expectation was correct.
* **Solution:**

* **Prediction:**
  When `v.insert(begin, 42)` executes, the elements shift in memory, invalidating `begin` (meaning `begin` no longer points to the intended element, and if the `vector` reallocates new memory, the existing `begin` points to deallocated memory where no valid object exists anymore).

---

## Ex 9.34
* **Exercise:** Assuming `vi` is a container of `int`s that includes even and odd values, predict the behavior of the following loop. After you've analyzed this loop, write a program to test whether your expectations were correct.
* **Solution:**

* **Prediction:**
  `iter` needs to advance by two positions after inserting, so advancing by only one position (`++iter`) causes the next iteration to point back to the same element processed in the previous iteration. This results in an infinite loop (runtime error) that repeatedly inserts the same odd element.
  Also, the type specifier for `iter` (`auto`) is missing in the snippet, which causes a compilation error unless `iter` was previously declared.
* **Result:**
  As predicted.

---

## Ex 9.35
* **Exercise:** Explain the difference between a `vector`'s `capacity` and its `size`.
* **Solution:**

`capacity` is the number of elements the `vector` can hold before needing to reallocate more memory, whereas `size` is the number of elements currently stored in the `vector`.

---

## Ex 9.36
* **Exercise:** Can a container have a `capacity` less than its `size`?
* **Solution:**

Impossible. `capacity` is always greater than or equal to `size` because a `vector` must store its elements in contiguous memory, and it cannot hold more elements than its allocated capacity without reallocating memory.

---

## Ex 9.37
* **Exercise:** Why don't `list` or `array` have a `capacity` member?
* **Solution:**

Because `list` does not store elements in contiguous memory (nodes are allocated dynamically one by one), it has no preallocated capacity limit.

Because `array` has a fixed size determined at compile time, there is no need to reserve extra memory space—if one were to speak of its capacity, its `capacity` is always equal to its `size`.

---

## Ex 9.38
* **Exercise:** Write a program to explore how `vector`s grow in the library you use.
* **Solution:**
[TODO]

---

## Ex 9.39
* **Exercise:** Explain what the following program fragment does:
* **Solution:**

It reads `string`s from standard input into `svec` until the user enters EOF or an invalid input, and once the loop ends, it resizes `svec` to `size + size / 2`, appending `size / 2` default-initialized empty `string`s to the back of `svec` (triggering reallocation if necessary).

---

## Ex 9.40
* **Exercise:** If the program in the previous exercise reads 256 words, what is its likely `capacity` after it is resized? What if it reads 512? 1,000? 1,048?
* **Solution:**

* **When 256 words are read:**
  * `size` = `256 + 256 / 2` = `384`
  * `capacity` = `1024`
* **When 512 words are read:**
  * `size` = `512 + 512 / 2` = `768`
  * `capacity` = `1024`
* **When 1,000 words are read:**
  * `size` = `1000 + 1000 / 2` = `1500`
  * `capacity` >= `1500` (typically `2048`)
* **When 1,048 words are read:**
  * `size` = `1048 + 1048 / 2` = `1572`
  * `capacity` >= `1572` (typically `2048`)

---

## Ex 9.41
* **Exercise:** Write a program that initializes a `string` from a `vector<char>`.
* **Solution:**
[TODO]

---

## Ex 9.42
* **Exercise:** Given that you want to read a character at a time into a `string`, and you know that you need to read at least 100 characters, how might you improve the performance of your program?
* **Solution:**

```cpp
string s;
s.reserve(1000); // Or s.reserve(100);
char input{' '};
while (cin.get(input)) { // Use get() to read whitespace characters as well
    s.push_back(input);
}
```

---

## Ex 9.43
* **Exercise:** Write a function that takes three `string`s, `s`, `oldVal`, and `newVal`. Using iterators, and the `insert` and `erase` functions replace all instances of `oldVal` that appear in `s` by `newVal`. Test your function by using it to replace common abbreviations, such as `"tho"` by `"though"` and `"thru"` by `"through"`.
* **Solution:**

### Index-based version using `erase` and `insert`
```cpp
string& func(string& s, string& oldval, string& newval) {
    string::size_type s_index = 0;
    while (s_index != s.size()) {
        string::size_type o_index = 0;
        while (o_index != oldval.size()) {
            if (s_index != s.size() && s[s_index] == oldval[o_index]) {
                ++s_index; ++o_index;
            }
            else {
                break;
            }
            if (o_index == oldval.size()) {
                s_index = s_index - oldval.size();
                s.erase(s_index, oldval.size());
                s.insert(s_index, newval);
                s_index += (newval.size() - 1);
            }
        }
        ++s_index;
    }
    return s;
}
```

### Version using `std::string::find` and `replace`
```cpp
string& func(string& s, string& oldval, string& newval) {
    string::size_type pos = 0;
    while ((pos = s.find(oldval, pos)) != string::npos) {
        s.replace(pos, oldval.size(), newval);
        pos += newval.size();
    }
    
    return s;
}
```

---

## Ex 9.44
* **Exercise:** Rewrite the previous function using an index and `replace`.
* **Solution:**

```cpp
string& func(string& s, string& oldval, string& newval) {
    string::size_type s_index = 0;
    while (s_index != s.size()) {
        string::size_type o_index = 0;
        while (o_index != oldval.size()) {
            if (s_index != s.size() && s[s_index] == oldval[o_index]) {
                ++s_index; ++o_index;
            }
            else {
                --s_index;
                break;
            }
            if (o_index == oldval.size()) {
                s_index = s_index - oldval.size();
                s.replace(s_index, oldval.size(), newval);
                s_index += (newval.size() - 1);
            }
        }
        ++s_index;
    }
    return s;
}
```

---

## Ex 9.45
* **Exercise:** Write a function that takes a `string` representing a name and two other `string`s representing a prefix, such as `"Mr."` or `"Ms."` and a suffix, such as `"Jr."` or `"III"`. Using iterators and the `insert` and `append` functions, generate and return a new `string` with the suffix and prefix added to the given name.
* **Solution:**
[TODO]

---

## Ex 9.46
* **Exercise:** Rewrite the previous exercise using a position and length to manage the `strings`. This time use only the `insert` function.
* **Solution:**
[TODO]

---

## Ex 9.47
* **Exercise:** Write a program that finds each numeric character and then each alphabetic character in the `string` `"ab2c3d7R4E6"`. Write two versions of the program. The first should use `find_first_of`, and the second `find_first_not_of`.
* **Solution:**

### Version 1 (`find_first_of`)
```cpp
using std::cout; using std::cin; using std::endl;
using std::vector; using std::string; using std::list; using std::forward_list;

int main() {
    string s = "ab2c3d7R4E6";
    string alphabets = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    string digits = "1234567890";

    string::size_type pos = 0;
    while ((pos = s.find_first_of(digits, pos)) != string::npos) {
        cout << "found numeric character at index: " << pos
             << ". element is " << s[pos] << endl;
        ++pos;
    }

    pos = 0;

    while ((pos = s.find_first_of(alphabets, pos)) != string::npos) {
        cout << "found alphabet at index: " << pos
             << ". element is " << s[pos] << endl;
        ++pos;
    }

    return 0;
}
```

### Version 2 (`find_first_not_of`)
```cpp
int main() {
    string s = "ab2c3d7R4E6";
    string alphabets = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    string digits = "1234567890";

    string s_inverse;
    string::size_type pos = 0;

    while ((pos = s.find_first_not_of(digits, pos)) != string::npos) {
        s_inverse.push_back(s[pos]);
        ++pos;
    }

    pos = 0;

    while ((pos = s.find_first_not_of(s_inverse, pos)) != string::npos) {
        cout << "found numeric character at index: " << pos
             << ". element is " << s[pos] << endl;
        ++pos;
    }

    pos = 0;
    s_inverse = {};

    while ((pos = s.find_first_not_of(alphabets, pos)) != string::npos) {
        s_inverse.push_back(s[pos]);
        ++pos;
    }

    pos = 0;

    while ((pos = s.find_first_not_of(s_inverse, pos)) != string::npos) {
        cout << "found alphabet at index: " << pos
             << ". element is " << s[pos] << endl;
        ++pos;
    }

    return 0;
}
```

---

## Ex 9.48
* **Exercise:** Given the definitions of `name` and `numbers` on page 365, what does `numbers.find(name)` return?
* **Solution:**

`string::npos`, because `"name"` does not exist in `numbers`.

---

## Ex 9.49
* **Exercise:** A letter has an ascender if, as with `d` or `f`, part of the letter extends above the middle of the line. A letter has a descender if, as with `p` or `g`, part of the letter extends below the line. Write a program that reads a file containing words and reports the longest word that contains neither ascenders nor descenders.
* **Solution:**

Initially, I tried collecting only the indices of alphabetic characters in the text into a `vector` and checking whether `current_index == preceding_index + 1` to detect word boundaries. However, since the program processes data word by word, collecting `string`s directly into a `vector` turned out to be much simpler (though doing so does not track each word's exact character offset in the original text).

```cpp
int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return -1;
    }

    std::ifstream input_file(argv[1]);

    if (!input_file.is_open()) {
        std::cerr << "Cannot open file." << endl;
        return -1;
    }

    vector<string> words;
    string input;

    while (input_file >> input) {
        words.push_back(input);
    }

    string alphabets = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    string ascen_descen = "bdfhkltgjpqy";

    // remove spaces, tabs, punctuations
    for (auto& s : words) {
        string::size_type pos = 0;
        while ((pos = s.find_first_not_of(alphabets, pos)) != string::npos) {
            string::size_type pos_prev = pos - 1;
            s.erase(pos, 1);
            pos = pos_prev + 1;
        }
    }

    string::size_type max_length = 0;
    string const * long_word = nullptr;

    for (auto const& s : words) {
        if (s.find_first_of(ascen_descen) == string::npos) {
            if (s.size() > max_length) {
                max_length = s.size();
                long_word = &s;
            }
        }
    }

    if (max_length != 0) {
        cout << "long_word: " << *long_word << endl
             << "length: " << max_length << endl;
    }
    else {
        cout << "long_word was not found." << endl;
    }

    return 0;
}
```

**Contents of `input_file.txt`:**
```text
Torches are made to light, jewels to wear,
Dainties to taste, fresh beauty for the use,
Herbs for their smell, and sappy plants to bear;
Things growing to themselves are growth's abuse,
  Seeds spring from seeds, and beauty breedeth beauty;
  Thou wast begot; to get it is thy duty.

Upon the earth's increase why shouldst thou feed,
Unless the earth with thy increase be fed?
By law of nature thou art bound to breed,
That thine may live when thou thyself art dead;
  And so in spite of death thou dost survive,
  In that thy likeness still is left alive.
```

**Program Output:**
```text
long_word: increase
length: 8
```

---

## Ex 9.50
* **Exercise:** Write a program to process a `vector<string>` whose elements represent integral values. Produce the sum of all the elements in that `vector`. Change the program so that it sums `string`s that represent floating-point values.
* **Solution:**

### Integral values version
```cpp
int main() {
    vector<string> vec = {"10", "  -20", "30", " +42", "100"};
    long long sum = 0;

    for (auto const& s : vec) {
        sum += stoll(s);
    }

    cout << sum << endl;

    return 0;
}
```

### Floating-point (`double`) version
```cpp
int main() {
    vector<string> vec = {"3.14", " -1.5", "10.0", "2.5e2", "0.5"};
    long double sum = 0;

    for (auto const& s : vec) {
        sum += stod(s);
    }

    cout << sum << endl;

    return 0;
}
```
