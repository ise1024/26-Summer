# C++ Primer Chapter 12 Exercises

## Study Notes: Dynamic Memory, Smart Pointers, and `allocator`

* `new` and `delete` are built-in operators in C++.
* Starting in C++14, `std::make_unique` was added to the `<memory>` header.
* `shared_ptr` stores its custom deleter in an external control block (where the reference count is kept), whereas `unique_ptr` stores its custom deleter as a direct member of the `unique_ptr` object itself.
* Because `unique_ptr` takes the custom deleter's type as a template parameter, changing the custom deleter changes the class type of the `unique_ptr`—this design enables compile-time optimization (such as Empty Base Class Optimization (EBCO) and inlining the deleter call).
* Be careful to distinguish the pointer type specifier `*` in declarations from the dereference operator `*` in expressions (a consequence of C/C++'s "declaration mimics use" syntax).
* `std::weak_ptr` is needed to break circular (bidirectional) references where two objects hold `shared_ptr`s to each other, preventing their reference counts from ever reaching zero and causing memory leaks. Bidirectional references occur frequently in practical designs, such as DOM/HTML trees in web browsers, neural networks, and general graph structures.
* Across C++17 and C++20, the `construct` and `destroy` member functions were deprecated and removed from `std::allocator` (replaced by `std::allocator_traits::construct`/`destroy` or `std::construct_at`/`std::destroy_at`).

---

## Ex 12.1
* **Exercise:** How many elements do `b1` and `b2` have at the end of this code?
* **Solution:**

`b1` has 4 elements and `b2` has 0 elements (`b2` is destroyed when leaving the inner block).
> **[Correction]:** In the textbook's snippet, `b1` starts with 3 elements (`{"a", "an", "the"}`) and `b2.push_back("about")` adds a 4th element to the shared `vector`, so `b1` has **4** elements (not 3) after `b2` goes out of scope.

---

## Ex 12.2
* **Exercise:** Write your own version of the `StrBlob` class including the `const` versions of `front` and `back`.
* **Solution:**

```cpp
#ifndef STRBLOB_H
#define STRBLOB_H

#include <vector>
#include <string>
#include <memory>
#include <stdexcept>

struct StrBlob {
    // type definition
    typedef std::vector<std::string>::size_type size_type;

    // constructors
    StrBlob(): data( std::make_shared<std::vector<std::string>>() ) {}
    StrBlob(std::initializer_list<std::string> il):
        data( std::make_shared<std::vector<std::string>>(il) ) {}

    // reuse vector operations
    size_type size() const { return data->size(); }
    bool empty() const { return data->empty(); }
    void push_back(std::string const& t) { data->push_back(t); }
    void pop_back() {
        check(0, "pop_back on empty StrBlob");
        data->pop_back();
    }
    std::string& front() {
        check(0, "front on empty StrBlob");
        return data->front();
    }
    std::string& back() {
        check(0, "back on empty StrBlob");
        return data->back();
    }

    private:
        std::shared_ptr<std::vector<std::string>> data;
        void check(size_type i, std::string const& msg) const {
            if (i >= data->size())
                throw std::out_of_range(msg);
        }
};

#endif
```
> **[Correction]:** Removed the trailing semicolons from `#ifndef STRBLOB_H;` and `#define STRBLOB_H;` (which would define the macro name with a semicolon). Note also that `const` overloads of `front() const` and `back() const` returning `std::string const&` can be added alongside the non-`const` versions.

---

## Ex 12.3
* **Exercise:** Does this class need `const` versions of `push_back` and `pop_back`? If so, add them. If not, why aren't they needed?
* **Solution:**

`const` versions of `push_back` and `pop_back` are not needed, because `push_back` and `pop_back` are fundamentally mutating operations intended to modify the logical state (data) of the `StrBlob`.

---

## Ex 12.4
* **Exercise:** In our `check` function we didn't check whether `i` was greater than zero. Why is it okay to omit that check?
* **Solution:**

Because `i` has type `size_type` (`std::vector<std::string>::size_type`), which is an unsigned integral type, its minimum possible value is `0` (it can never be negative).

---

## Ex 12.5
* **Exercise:** We did not make the constructor that takes an `initializer_list` `explicit` (Section 7.5.4, p. 296). Discuss the pros and cons of this design choice.
* **Solution:**

Allowing implicit conversion from `std::initializer_list<std::string>` to `StrBlob` means a braced list of strings can be passed seamlessly wherever a `StrBlob` is expected. However, the drawback is that a `StrBlob` (which allocates dynamic memory via `std::shared_ptr`) may be constructed implicitly in contexts where the programmer did not intend to create one. Making it `explicit` can be safer if unintended dynamic allocations are a concern.

---

## Ex 12.6
* **Exercise:** Write a function that returns a dynamically allocated `vector` of `int`s. Pass that `vector` to another function that reads the standard input to give values to the elements. Pass the `vector` to another function to print the values that were read. Remember to `delete` the `vector` at the appropriate time.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <new>

using std::cout; using std::cin; using std::endl;
using std::vector;

vector<int>* vector_pointer () {
    return new vector<int>;
}

vector<int>* read (vector<int>* p) {
    for(int i = 0; cin >> i;) {
        p->push_back(i);
    }

    return p;
}

void print (vector<int>* p) {
    for (auto i : *p) {
        cout << i << " ";
    }
    cout << endl;
    delete p;
}

int main () {
    print(read(vector_pointer()));
}
```

---

## Ex 12.7
* **Exercise:** Redo the previous exercise, this time using `shared_ptr`.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <new>
#include <memory>

using std::cout; using std::cin; using std::endl;
using std::vector;
using std::shared_ptr; using std::make_shared;

shared_ptr<vector<int>> vector_pointer () {
    return make_shared<vector<int>>();
}

shared_ptr<vector<int>> read (shared_ptr<vector<int>> p) {
    for(int i = 0; cin >> i;) {
        p->push_back(i);
    }

    return p;
}

void print (shared_ptr<vector<int>> p) {
    for (auto i : *p) {
        cout << i << " ";
    }
    cout << endl;
}

int main () {
    print(read(vector_pointer()));
}
```

---

## Ex 12.8
* **Exercise:** Explain what if anything is wrong with the following function:
  ```cpp
  bool b() {
      int* p = new int;
      // ...
      return p;
  }
  ```
* **Solution:**

The function's return type is declared as `bool`. Executing `return p;` implicitly converts the pointer `p` to `bool` (`true` if non-null) rather than returning the pointer itself. In doing so, the address stored in `p` is lost without `delete` ever being called on the dynamically allocated `int`, resulting in a memory leak.

---

## Ex 12.9
* **Exercise:** Explain what happens in the following code:
  ```cpp
  int *q = new int(42), *r = new int(100);
  r = q;
  auto q2 = make_shared<int>(42), r2 = make_shared<int>(100);
  r2 = q2;
  ```
* **Solution:**

* `int *q = new int(42), *r = new int(100); r = q;`: `r` is overwritten with `q` without first calling `delete` on the memory `r` originally pointed to (`100`), causing a memory leak (and later risking double deletion if both `q` and `r` are deleted).
* `auto q2 = make_shared<int>(42), r2 = make_shared<int>(100); r2 = q2;`: Assigning `q2` to `r2` increments the reference count of the object `42` (to 2) and decrements the reference count of the object `100` (to 0), automatically freeing the memory for `100`.

---

## Ex 12.10
* **Exercise:** Explain whether the following call to the `process` function defined on page 464 is correct. If not, how would you correct the call?
  ```cpp
  shared_ptr<int> p(new int(42));
  process(shared_ptr<int>(p));
  ```
* **Solution:**

Correct. `shared_ptr<int>(p)` copy-initializes a temporary `shared_ptr<int>` from `p` (incrementing the reference count to 2 during `process`, then decrementing back to 1 when the temporary is destroyed).

---

## Ex 12.11
* **Exercise:** What would happen if we called `process` as follows?
  ```cpp
  process(shared_ptr<int>(p.get()));
  ```
* **Solution:**

`p.get()` returns a built-in raw pointer to the same object managed by `p`. Initializing a temporary `shared_ptr<int>` from that raw pointer creates an independent control block with a reference count of `1`. When that temporary `shared_ptr<int>` goes out of scope at the end of `process`, it frees the underlying memory—leaving `p` with a reference count of `1` pointing to freed memory (a dangling pointer). Later dereferencing `p` or letting `p` go out of scope (causing a double free) triggers undefined behavior / a runtime error.

---

## Ex 12.12
* **Exercise:** Using the declarations of `p` and `sp` explain each of the following calls to `process`. If the call is legal, explain what it does. If the call is illegal, explain why:
  ```cpp
  auto p = new int();
  auto sp = make_shared<int>();
  (a) process(sp);
  (b) process(new int());
  (c) process(p);
  (d) process(shared_ptr<int>(p));
  ```
* **Solution:**

* **(a)** `process(sp);` // Legal. Passes a copy of `sp` to `process` (reference count becomes 2), and when the parameter `ptr` goes out of scope, the reference count returns to 1.
* **(b)** `process(new int());` // Illegal. The `shared_ptr` constructor taking a raw pointer is `explicit`, so implicit conversion from `int*` is disallowed.
* **(c)** `process(p);` // Illegal. Same reason as **(b)**.
* **(d)** `process(shared_ptr<int>(p));` // Legal, though dangerous if `p` is used afterward: a temporary `shared_ptr<int>` takes ownership of `p`'s memory (reference count 1), and when the temporary is destroyed at the end of the call, the reference count drops to 0 and the memory is freed, leaving `p` as a dangling pointer.

---

## Ex 12.13
* **Exercise:** What happens if we execute the following code?
  ```cpp
  auto sp = make_shared<int>();
  auto p = sp.get();
  delete p;
  ```
* **Solution:**

Deleting `p` manually frees the memory while `sp` still holds a reference count of `1`, turning `sp` into a dangling pointer. When `sp` later goes out of scope and is destroyed, it attempts to free the already-freed memory a second time (double free), causing undefined behavior / a runtime error.

---

## Ex 12.14
* **Exercise:** Write your own version of a function that uses a `shared_ptr` to manage a `connection`.
* **Solution:**
[TODO]

---

## Ex 12.15
* **Exercise:** Rewrite the first exercise to use a lambda (Section 10.3.2, p. 388) in place of the `end_connection` function.
* **Solution:**

Replace:
```cpp
shared_ptr<connection> p(&c, end_connection);
```
with:
```cpp
shared_ptr<connection> p(&c, [](connection* q) -> void { disconnect(*q); });
```

---

## Ex 12.16
* **Exercise:** Compilers don't always give easy-to-understand error messages if we attempt to copy or assign a `unique_ptr`. Write a program that contains these errors to see how your compiler diagnoses them.
* **Solution:**

```cpp
unique_ptr<int> p1 = make_unique<int>(10);

unique_ptr<int> p2(p1); // Error: copy constructor is deleted

unique_ptr<int> p3;
p3 = p1; // Error: copy assignment operator is deleted
```

**Compiler Error Messages:**
```text
Call to deleted constructor of 'unique_ptr<int>' (copy constructor is implicitly deleted)
Overload resolution selected deleted operator '=' (copy assignment operator is implicitly deleted)
```

---

## Ex 12.17
* **Exercise:** Which of the following `unique_ptr` declarations are illegal or likely to result in subsequent program error? Explain what the problem is with each one.
  ```cpp
  int ix = 1024, *pi = &ix, *pi2 = new int(2048);
  typedef unique_ptr<int> IntP;
  (a) IntP p0(ix);
  (b) IntP p1(pi);
  (c) IntP p2(pi2);
  (d) IntP p3(&ix);
  (e) IntP p4(new int(2048));
  (f) IntP p5(p2.get());
  ```
* **Solution:**

* **(a)** `IntP p0(ix);` // Illegal. `ix` is an `int`, not a pointer (e.g., use `IntP p0 = make_unique<int>(1024);`).
* **(b)** `IntP p1(pi);` // Compiles, but causes undefined behavior / runtime error when `p1` is destroyed because `pi` points to a local stack variable (`ix`) rather than dynamically allocated memory.
* **(c)** `IntP p2(pi2);` // Legal, though risky if `pi2` is still used: once `p2` is destroyed, `pi2` becomes a dangling pointer, and calling `delete pi2;` would cause a double-free error.
* **(d)** `IntP p3(&ix);` // Same issue as **(b)** (attempting to `delete` a stack object).
* **(e)** `IntP p4(new int(2048));` // Legal.
* **(f)** `IntP p5(p2.get());` // Compiles, but causes a double-free error because two independent `unique_ptr` objects (`p2` and `p5`) now own and will attempt to `delete` the same pointer.

---

## Ex 12.18
* **Exercise:** Why doesn't `shared_ptr` have a `release` member?
* **Solution:**

Because `shared_ptr` models shared ownership: multiple `shared_ptr` instances can point to and share ownership of the same memory simultaneously simply by copying the `shared_ptr` (incrementing the reference count), without needing one owner to surrender exclusive ownership via `release()`.

---

## Ex 12.19
* **Exercise:** Define your own version of `StrBlobPtr` and update your `StrBlob` class with the appropriate `friend` declaration and `begin` and `end` members.
* **Solution:**

```cpp
#ifndef STRBLOB_H
#define STRBLOB_H

#include <vector>
#include <string>
#include <memory>
#include <stdexcept>

struct StrBlob;
struct StrBlobPtr; // companion class for StrBlob

struct StrBlob {
    // type definition
    typedef std::vector<std::string>::size_type size_type;

    // constructors
    StrBlob(): data( std::make_shared<std::vector<std::string>>() ) {}
    StrBlob(std::initializer_list<std::string> il):
        data( std::make_shared<std::vector<std::string>>(il) ) {}

    // reuse vector operations
    size_type size() const { return data->size(); }
    bool empty() const { return data->empty(); }
    void push_back(std::string const& t) { data->push_back(t); }
    void pop_back() {
        check(0, "pop_back on empty StrBlob");
        data->pop_back();
    }
    std::string& front() {
        check(0, "front on empty StrBlob");
        return data->front();
    }
    std::string& back() {
        check(0, "back on empty StrBlob");
        return data->back();
    }
    // member functions that return StrBlobPtr
    StrBlobPtr begin();
    StrBlobPtr end();

    private:
        std::shared_ptr<std::vector<std::string>> data;
        void check(size_type i, std::string const& msg) const {
            if (i >= data->size())
                throw std::out_of_range(msg);
        }

        friend struct StrBlobPtr;
};

struct StrBlobPtr {
    StrBlobPtr() = default;
    StrBlobPtr(StrBlob& s, std::size_t c = 0): wptr(s.data), curr(c) {}
    std::string& deref() const {
        auto p = check(curr, "dereference past end");
        return (*p)[curr];
    }
    StrBlobPtr& incr() {
        check(curr, "increment past end of StrBlobPtr");
        ++curr;
        return *this;
    }

    private:
        std::weak_ptr<std::vector<std::string>> wptr;
        std::size_t curr = 0;
        std::shared_ptr<std::vector<std::string>> check(std::size_t i, std::string const& msg) const {
            auto ret = wptr.lock();
            if (!ret) {
                throw std::runtime_error("unbound StrBlobPtr");
            }
            if (i >= ret->size()) {
                throw std::out_of_range(msg);
            }
            return ret;
        }
        friend bool equal (StrBlobPtr const& sbp_1, StrBlobPtr const& sbp_2) {
            return (sbp_1.curr == sbp_2.curr);
        }
};

// StrBlob member functions: begin(), end()
inline StrBlobPtr StrBlob::begin() {
    return StrBlobPtr(*this);
}
inline StrBlobPtr StrBlob::end() {
    return StrBlobPtr(*this, data->size());
}

#endif
```

---

## Ex 12.20
* **Exercise:** Write a program that reads an input file a line at a time into a `StrBlob` and uses a `StrBlobPtr` to print each element in that `StrBlob`.
* **Solution:**

```cpp
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include "StrBlob.h"

using std::cout; using std::endl; using std::cerr;
using std::istringstream; using std::ifstream;
using std::string;

int main (int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Error. Usage: " << argv[0] << " <input_file>" << endl;
        return -1;
    }

    ifstream input(argv[1]);

    if (!input.is_open()) {
        cerr << "Error. Cannot open input file." << endl;
        return -1;
    }

    istringstream iss;
    string line;
    string elem;
    StrBlob sb;

    while (getline(input, line)){
        iss.str(line);
        iss.clear();
        while (iss >> elem) {
            sb.push_back(elem);
        }
    }

    for (auto b = sb.begin(), e = sb.end(); !equal(b, e); b.incr()) {
        cout << b.deref() << " ";
    }
    cout << endl;

    return 0;
}
```

---

## Ex 12.21
* **Exercise:** We could have written `StrBlobPtr`'s `deref` member as follows:
  ```cpp
  std::string& deref() const
  { return (*check(curr, "dereference past end"))[curr]; }
  ```
  Which version do you think is better and why?
* **Solution:**

Modern C++ compilers optimize away any overhead from declaring an extra local variable `p`, so the two-line version defining `auto p = check(...)` is preferable for readability and ease of debugging.

---

## Ex 12.22
* **Exercise:** What changes would need to be made to `StrBlobPtr` to create a class that can be used with a `const StrBlob`? Define a class named `ConstStrBlobPtr` that can point to a `const StrBlob`.
* **Solution:**

### Why `const_StrBlobPtr` must be a separate class from `StrBlobPtr`
Even for a `const StrBlob`, only the `shared_ptr` member itself is top-level `const`; the underlying `vector<string>` it points to is still non-`const` at the type level. If `StrBlobPtr` were used for both mutable and `const` `StrBlob` objects with separate `deref()` and `cderef()` members, calling `deref()` on a pointer to a `const StrBlob` would still compile without error—forcing callers to rely on manual discipline rather than type safety. Defining a separate `const_StrBlobPtr` class mirrors the distinction between `iterator` and `const_iterator` in `std::vector`.

### Key changes
1. `const_StrBlobPtr`'s constructor takes `StrBlob const&`.
2. `const_StrBlobPtr::deref()` returns `std::string const&`.
3. `StrBlob` provides `const`-overloaded `begin() const` and `end() const` returning `const_StrBlobPtr`.

### Updated `StrBlob.h`
```cpp
#ifndef STRBLOB_H
#define STRBLOB_H

#include <vector>
#include <string>
#include <memory>
#include <stdexcept>

struct StrBlob;
struct StrBlobPtr; // companion class for StrBlob
struct const_StrBlobPtr;

struct StrBlob {
    // type definition
    typedef std::vector<std::string>::size_type size_type;

    // constructors
    StrBlob(): data( std::make_shared<std::vector<std::string>>() ) {}
    StrBlob(std::initializer_list<std::string> il):
        data( std::make_shared<std::vector<std::string>>(il) ) {}

    // reuse vector operations
    size_type size() const { return data->size(); }
    bool empty() const { return data->empty(); }
    void push_back(std::string const& t) { data->push_back(t); }
    void pop_back() {
        check(0, "pop_back on empty StrBlob");
        data->pop_back();
    }
    std::string& front() {
        check(0, "front on empty StrBlob");
        return data->front();
    }
    std::string& back() {
        check(0, "back on empty StrBlob");
        return data->back();
    }
    // member functions that return StrBlobPtr
    StrBlobPtr begin();
    StrBlobPtr end();
    const_StrBlobPtr begin() const;
    const_StrBlobPtr end() const;

    private:
        std::shared_ptr<std::vector<std::string>> data;
        void check(size_type i, std::string const& msg) const {
            if (i >= data->size())
                throw std::out_of_range(msg);
        }

        friend struct StrBlobPtr;
        friend struct const_StrBlobPtr;
};

struct StrBlobPtr {
    StrBlobPtr() = default;
    StrBlobPtr(StrBlob& s, std::size_t c = 0): wptr(s.data), curr(c) {}
    std::string& deref() const {
        auto p = check(curr, "dereference past end");
        return (*p)[curr];
    }
    StrBlobPtr& incr() {
        check(curr, "increment past end of StrBlobPtr");
        ++curr;
        return *this;
    }

    private:
        std::weak_ptr<std::vector<std::string>> wptr;
        std::size_t curr = 0;
        std::shared_ptr<std::vector<std::string>> check(std::size_t i, std::string const& msg) const {
            auto ret = wptr.lock();
            if (!ret) {
                throw std::runtime_error("unbound StrBlobPtr");
            }
            if (i >= ret->size()) {
                throw std::out_of_range(msg);
            }
            return ret;
        }
        friend bool equal (StrBlobPtr const& sbp_1, StrBlobPtr const& sbp_2) {
            return (sbp_1.curr == sbp_2.curr);
        }
};

struct const_StrBlobPtr {
    const_StrBlobPtr() = default;
    const_StrBlobPtr(StrBlob const& s, std::size_t c = 0): wptr(s.data), curr(c) {}
    std::string const& deref() const {
        auto p = check(curr, "dereference past end");
        return (*p)[curr];
    }
    const_StrBlobPtr& incr() {
        check(curr, "increment past end of StrBlobPtr");
        ++curr;
        return *this;
    }

    private:
        std::weak_ptr<std::vector<std::string>> wptr;
        std::size_t curr = 0;
        std::shared_ptr<std::vector<std::string>> check(std::size_t i, std::string const& msg) const {
            auto ret = wptr.lock();
            if (!ret) {
                throw std::runtime_error("unbound StrBlobPtr");
            }
            if (i >= ret->size()) {
                throw std::out_of_range(msg);
            }
            return ret;
        }
        friend bool equal (const_StrBlobPtr const& sbp_1, const_StrBlobPtr const& sbp_2) {
            return (sbp_1.curr == sbp_2.curr);
        }
};

// StrBlob member functions: begin(), end()
inline StrBlobPtr StrBlob::begin() {
    return StrBlobPtr(*this);
}
inline StrBlobPtr StrBlob::end() {
    return StrBlobPtr(*this, data->size());
}
inline const_StrBlobPtr StrBlob::begin() const {
    return const_StrBlobPtr(*this);
}
inline const_StrBlobPtr StrBlob::end() const {
    return const_StrBlobPtr(*this, data->size());
}

#endif
```

---

## Ex 12.23
* **Exercise:** Write a program to concatenate two string literals, putting the result in a dynamically allocated array of `char`. Write a program to concatenate two library `string` objects that have the same value as the literals used in the first program.
* **Solution:**

```cpp
#include <iostream>
#include <memory>
#include <string>

using std::cout; using std::endl;
using std::make_unique; using std::string;

int main() {
    // Concatenate string literals.
    char* pca = new char[20] ();
    auto pca_start = pca;
    auto pca_c = pca;

    auto sl1 = "hello";
    auto sl2 = "world";

    while(*sl1 != ' ') {
        *pca = *sl1;
        ++pca;
        ++sl1;
    }

    while(*sl2 != ' ') {
        *pca = *sl2;
        ++pca;
        ++sl2;
    }

    while (pca_c != pca) {
        cout << *pca_c;
        ++pca_c;
    }
    cout << endl;

    delete[] pca_start;

    // Concatenate library strings using unique_ptr.
    auto up = make_unique<char[]>(20);
    size_t index = 0;
    // Passing [] as the template argument invokes the array specialization of make_unique,
    // where the argument in parentheses specifies the dynamic array size.

    string s1 = "hello";
    string s2 = "world";

    for (auto c : s1) {
        up[index] = c;
        ++index;
    }

    for (auto c : s2) {
        up[index] = c;
        ++index;
    }

    index = 0;
    while (index != 20) {
        cout << up[index];
        ++index;
    }
    cout << endl;

    return 0;
}
```

---

## Ex 12.24
* **Exercise:** Write a program that reads a string from the standard input into a dynamically allocated character array. Describe how your program handles varying size inputs. Test your program by giving it a string of data that is longer than the array size you've allocated.
* **Solution:**

```cpp
#include <iostream>
#include <memory>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::make_unique; using std::string;

int main() {
    string s;
    cin >> s;

    auto up = make_unique<char[]>(s.size());
    size_t index = 0;

    for (auto c : s) {
        up[index] = c;
        ++index;
    }

    index = 0;
    while (index != s.size()) {
        cout << up[index];
        ++index;
    }
    cout << endl;

    return 0;
}
```

---

## Ex 12.25
* **Exercise:** Given the following `new` expression, how would you delete `pa`?
  ```cpp
  int *pa = new int[10];
  ```
* **Solution:**

```cpp
delete[] pa;
```

---

## Ex 12.26
* **Exercise:** Rewrite the program on page 481 using an `allocator`.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include <memory>

using std::cout; using std::cin; using std::endl;
using std::string;
using std::allocator; using std::construct_at; using std::destroy_at;

int main () {
    allocator<string> alloc;
    auto const p = alloc.allocate(10);
    auto q = p;

    string s;
    while (cin >> s) {
        construct_at(q++, s);
    }

    if (q != p) {
        auto r = q;
        do {
            --r;
            cout << *r << " ";
        } while (r != p);
        cout << endl;
    }
    cout << endl;

    while (q != p) {
        destroy_at(--q);
    }

    alloc.deallocate(p, 10);

    return 0;
}
```

---

## Ex 12.27
* **Exercise:** The `TextQuery` and `QueryResult` classes use only capabilities that we have already covered. Without looking ahead, write your own versions of these classes.
* **Solution:**

Note that this implementation of `querry` is case-sensitive.

### `TextQuerry.h`
```cpp
#ifndef TEXTQUERRY_H
#define TEXTQUERRY_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <set>

struct TextQuerry;
struct QuerryResult;

struct TextQuerry {
    // constructors
    TextQuerry(){} // default constructor
    explicit TextQuerry(std::ifstream& input_file) { // takes ifstream as the argument
        std::string line;
        std::vector<std::string>::size_type line_cnt = 0;
        std::istringstream iss;
        std::string word;
        std::string alphabets = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
        // alphabets used to exclude punctuation

        while (getline(input_file, line)) {
            sv.push_back(line);
            iss.str(line);
            iss.clear();
            while (iss >> word) {
                std::size_t pos = 0; // removes punctuation
                while ((pos = word.find_first_not_of(alphabets, pos)) != std::string::npos) {
                    word.erase(pos, 1);
                }
                w_t_l.insert({word, line_cnt});
            }
            ++line_cnt;
        }
    }
    // member functions
    QuerryResult querry(std::string const& kw) const;
    std::vector<std::string> const& give_vec() const {
        return sv;
    }

    private:
        std::vector<std::string> sv;
        std::multimap<std::string, std::vector<std::string>::size_type> w_t_l;
};

struct QuerryResult {
    // constructors
    explicit QuerryResult(TextQuerry const& tq, std::string const& kw):
        text_querry(tq), keyword(kw) {}

    private:
        TextQuerry const& text_querry;
        std::string keyword;
        std::vector<std::string>::size_type occur_cnt = 0;
        std::set<std::vector<std::string>::size_type> lines;
        friend struct TextQuerry;
        friend void print(std::ostream& os, QuerryResult const&);
};

// TextQuerry member functions:
inline QuerryResult TextQuerry::querry(std::string const& kw) const {
    QuerryResult qr(*this, kw);
    auto beg = w_t_l.lower_bound(kw), end = w_t_l.upper_bound(kw);
    while (beg != end) {
        qr.lines.insert(beg->second);
        ++(qr.occur_cnt);
        ++beg;
    }
    return qr;
}

// nonmember functions
void print(std::ostream& os, QuerryResult const& qr) {
    os << qr.keyword << " occurs " << qr.occur_cnt << " times" << std::endl;
    for (auto l : qr.lines) {
        os << "(line " << l + 1 << ") " << qr.text_querry.give_vec()[l] << '
';
    }
    os << std::endl;
}

#endif
```
> **[Correction]:** In the punctuation-removal loop inside `TextQuerry(std::ifstream&)`, removed `++pos;` after `word.erase(pos, 1);` so consecutive punctuation characters (such as `".[35]"` at the end of `input_1.txt`) are not skipped.

### `primer_ex1227.cpp`
```cpp
#include <iostream>
#include <fstream>
#include <string>
#include "TextQuerry.h"

using std::cout; using std::cin; using std::endl;
using std::string;
using std::ifstream;

int main (int argc, char* argv[]) {
    ifstream ifs(argv[1]);

    TextQuerry tq(ifs);

    string input;

    cout << "Enter word to query (alphabetic characters only): ";
    cin >> input;

    auto qr = tq.querry(input);

    print(cout, qr);
    
    return 0;
}
```

### `input_1.txt`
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
  In that thy likeness still is left alive.[35]
```

### Terminal Output
```text
./primer_ex1227 input_1.txt
Enter word to query (alphabetic characters only): are
are occurs 2 times
(line 1) Torches are made to light, jewels to wear,
(line 4) Things growing to themselves are growth's abuse,
```

---

## Ex 12.28
* **Exercise:** Write a program to implement text queries without defining a class to manage the data. Your program should take a file and interact with a user to query for words in that file. Use `vector`, `map`, and `set` containers to hold the data for the file and to generate the results for the queries.
* **Solution:**
[TODO]

---

## Ex 12.29
* **Exercise:** We could have written the loop to manage the interaction with the user as a `do while` (Section 5.4.4, p. 189) loop. Rewrite the loop to use a `do while`. Explain which version you prefer and why.
* **Solution:**

The original `while (true)` version from the textbook is cleaner and avoids duplicating the prompt and input logic:

```cpp
void runQuerries(ifstream& infile) {
    TextQuerry tq(infile);
    while (true) {
        cout << "enter word to look for, or q to quit: ";
        string s;
        if (!(cin >> s) || s == "q") break;
        print(cout, tq.querry(s));
    }
}

void runQuerries_2(ifstream& infile) {
    TextQuerry tq(infile);
    string s;
    cout << "enter word to look for, or q to quit: ";
    if (cin >> s && s != "q") { 
        do {
            print(cout, tq.querry(s));
            cout << "enter word to look for, or q to quit: ";
        } while (cin >> s && s != "q");
    }
}

void runQuerries_3(ifstream& infile) {
    TextQuerry tq(infile);
    cout << "enter word to look for, or q to quit: ";
    string s;
    while ((cin >> s) && s != "q") {
        cout << "enter word to look for, or q to quit: ";
        print(cout, tq.querry(s));
    }
}
```
