# C++ Primer Chapter 7 Exercises

## Study Notes: Defining All Functions `inline` in Headers vs. Separating Declarations (Header) and Definitions (Source)

| Defining All Functions `inline` in Header | Separating Declarations (Header) and Definitions (Source) |
| :--- | :--- |
| Convenience in usage and distribution | Reduced compilation time via separate compilation |
| Favorable for compiler optimization (inline expansion) | Less favorable for cross-file inline optimization |
| Weakens abstraction (exposes implementation details) | Strict data abstraction and encapsulation |
| Increased compilation time and reduced productivity for large projects | Better scalability for large codebases |

---

## Ex 7.1
* **Exercise:** Write a version of the transaction-processing program from Section 1.6 using the `Sales_data` class you defined for the exercises in Section 2.6.1.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include "Sales_data.h"

using std::string;
using std::cout; using std::cin; using std::endl;

int main(){
    Sales_data total;
    string in_bookNo;
    unsigned in_units_sold;
    double in_price;

    if (cin >> in_bookNo >> in_units_sold >> in_price) {
        total.bookNo = in_bookNo;
        total.units_sold = in_units_sold;
        total.revenue = in_units_sold * in_price;

        Sales_data trans;

        while(cin >> in_bookNo >> in_units_sold >> in_price) {
            trans.bookNo = in_bookNo;
            trans.units_sold = in_units_sold;
            trans.revenue = in_units_sold * in_price;

            if (total.bookNo == trans.bookNo) {
                total.units_sold += trans.units_sold;
                total.revenue += trans.revenue;
            }
            else {
                cout << total.bookNo << " " << total.units_sold << " " << total.revenue << endl;
                total = trans;
            }
        }

        cout << total.bookNo << " " << total.units_sold << " " << total.revenue << endl;
    }
    else {
        std::cerr << "No data?!" << endl;
    }

    return 0;
}
```

---

## Ex 7.2
* **Exercise:** Add the `combine` and `isbn` members to the `Sales_data` class you wrote for the exercises in Section 2.6.2.
* **Solution:**

Added the following to the class body:

```cpp
std::string isbn() const { return bookNo; }
Sales_data& combine(const Sales_data& rhs) {
    units_sold += rhs.units_sold;
    revenue += rhs.revenue;
    return *this;
}
```

---

## Ex 7.3
* **Exercise:** Revise your transaction-processing program from Section 7.1.1 to use these members.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include "Sales_data.h"

using std::string;
using std::cout; using std::cin; using std::endl;

int main(){
    Sales_data total;
    string in_bookNo;
    unsigned in_units_sold;
    double in_price;

    if (cin >> in_bookNo >> in_units_sold >> in_price) {
        total.bookNo = in_bookNo;
        total.units_sold = in_units_sold;
        total.revenue = in_units_sold * in_price;

        Sales_data trans;

        while(cin >> in_bookNo >> in_units_sold >> in_price) {
            trans.bookNo = in_bookNo;
            trans.units_sold = in_units_sold;
            trans.revenue = in_units_sold * in_price;

            if (total.isbn() == trans.isbn()) {
                total.combine(trans);
            }
            else {
                cout << total.bookNo << " " << total.units_sold << " " << total.revenue << endl;
                total = trans;
            }
        }

        cout << total.isbn() << " " << total.units_sold << " " << total.revenue << endl;
    }
    else {
        std::cerr << "No data?!" << endl;
    }

    return 0;
}
```

---

## Ex 7.4
* **Exercise:** Write a class named `Person` that represents the name and address of a person. Use a `string` to hold each of these elements. Subsequent exercises will incrementally add features to this class.
* **Solution:**

```cpp
#ifndef PERSON_H
#define PERSON_H

#include <string>

struct Person {
    // data members
    std::string name;
    std::string address;

    // member functions, code revised for Ex 7.5
    std::string Name() const { return name; }
    std::string Address() const { return address; }
};

#endif
```
> **[Correction]:** In the original member functions `Name()` and `Address()`, `return Name;` and `return Address;` returned the member function pointers themselves rather than the data members `name` and `address`. Corrected to `return name;` and `return address;`.

---

## Ex 7.5
* **Exercise:** Provide operations in your `Person` class to return the name and address. Should these functions be `const`? Explain why or why not.
* **Solution:**

Because these functions only read and return data members without modifying them, they should be defined as `const` member functions. Making them `const` allows `const Person` objects to call them as well, making the class much more useful.

---

## Ex 7.6
* **Exercise:** Define your own versions of the `add`, `read`, and `print` functions.
* **Solution:**
[TODO]
*(Note: Implemented later in Ex 7.21.)*

---

## Ex 7.7
* **Exercise:** Rewrite the transaction-processing program you wrote for the exercises in Section 7.1.2 to use these new functions.
* **Solution:**

```cpp
#include <iostream>
#include <string>
#include "Sales_data.h"

using std::string;
using std::cout; using std::cin; using std::endl;

int main(){
    Sales_data total;

    if (read(cin, total)) {
        Sales_data trans;

        while(read(cin, trans)) {
            if (total.isbn() == trans.isbn()) {
                total.combine(trans);
            }
            else {
                print(cout, total) << endl;
                total = trans;
            }
        }

        print(cout, total) << endl;
    }
    else {
        std::cerr << "No data?!" << endl;
    }

    return 0;
}
```

---

## Ex 7.8
* **Exercise:** Why did `read` define its `Sales_data` parameter as a plain reference and `print` define its parameter as a reference to `const`?
* **Solution:**

`read` needs to modify the data members of the `Sales_data` object, whereas `print` has no reason to modify them—and making it a reference to `const` allows `const` objects (and temporaries) to be passed to `print`.

---

## Ex 7.9
* **Exercise:** Add operations to read and print `Person` objects to the code you wrote for the exercises in Section 7.1.2.
* **Solution:**

```cpp
std::istream& read (std::istream& is, Person& item) {
    is >> item.name >> item.address;
    return is;
}

std::ostream& print (std::ostream& os, Person const& item) {
    os << item.name << " " << item.address;
    return os;
}
```

---

## Ex 7.10
* **Exercise:** What does the condition in the following `if` statement do?
  ```cpp
  if (read(read(cin, data1), data2))
  ```
* **Solution:**

If `data1` and `data2` were built-in types, this would be equivalent to `if (cin >> data1 >> data2)`. It reads into `data1` first, returns `cin`, then reads into `data2` and checks whether the stream state is still valid (`true`).

---

## Ex 7.11
* **Exercise:** Add constructors to your `Sales_data` class and write a program to use each of the constructors.
* **Solution:**

I added the following constructors directly inside the class body:

```cpp
// constructors added
// Provide multiple ways to initialize Sales_data.
Sales_data() = default;
Sales_data(std::string const& s): bookNo(s) {}
Sales_data(std::string const& s, unsigned n, double p):
    bookNo(s), units_sold(n), revenue(p*n) {}
Sales_data(std::istream& is) {
    // Because the initializer list is empty, the object is default-initialized first.
    read(is, *this);
    // Then read() is called to overwrite the data members.
    // 'this' is a pointer to the Sales_data object on which the constructor was invoked.
}
```

Because the constructor taking `std::istream& is` could not find `read`, I forward-declared `read` (and forward-declared `Sales_data` beforehand since `read` takes a `Sales_data&` parameter).

Testing the constructors in `main`:

```cpp
#include <iostream>
#include <string>
#include "Sales_data.h"

using std::string;
using std::cout; using std::cin; using std::endl;

int main(){
    Sales_data book1(cin);
    Sales_data book2("0-201-78345-X");

    print(cout, book1) << endl;
    print(cout, book2) << endl;

    return 0;
}
```

---

## Ex 7.12
* **Exercise:** Move the definition of the `Sales_data` constructor that takes an `istream` into the body of the `Sales_data` class.
* **Solution:**

Already defined inside the class body in Ex 7.11.

---

## Ex 7.13
* **Exercise:** Rewrite the program from page 255 to use the `istream` constructor.
* **Solution:**

This application can actually be written more cleanly without using the `istream` constructor:

```cpp
#include <iostream>
#include <string>
#include "Sales_data.h"

using std::string;
using std::cout; using std::cin; using std::endl;

int main(){
    if (cin) {
        Sales_data total(cin);

        while(cin) {
            Sales_data trans(cin);
            // A new trans object is constructed and destroyed on every iteration.

            if (cin) { // Must re-check whether the stream state is still valid.
                if (total.isbn() == trans.isbn()) {
                    total.combine(trans);
                }
                else {
                    print(cout, total) << endl;
                    total = trans;
                }
            }
        }

        print(cout, total) << endl;
    }
    else {
        std::cerr << "No data?!" << endl;
    }

    return 0;
}
```

---

## Ex 7.14
* **Exercise:** Write a version of the default constructor that explicitly initializes the members to the values we have provided as in-class initializers.
* **Solution:**

```cpp
Sales_data(): bookNo{}, units_sold(0), revenue(0) {}
```

---

## Ex 7.15
* **Exercise:** Add appropriate constructors to your `Person` class.
* **Solution:**

```cpp
// constructors
Person() = default;
Person(std::string const& name, std::string const& address):
    name(name), address(address) {}
Person(std::istream& is) {
    read(is, *this);
}
```
> **[Correction]:** Updated member initializer names from `Name(name), Address(address)` to match the data members `name(name), address(address)`, and updated `(*this).read()` to the non-member call `read(is, *this)` (matching Ex 7.9 and Ex 7.19).

---

## Ex 7.16
* **Exercise:** What, if any, are the constraints on where and how often an access specifier may appear inside a class definition? What kinds of members should be defined after a `public` specifier? What kinds should be `private`?
* **Solution:**

There are no restrictions on where or how many times access specifiers (`public` / `private`) may appear in a class definition, though grouping `private` members together and `public` members together keeps the code clean and readable.

Members that form the user interface of the class should be `public`, while data members and helper functions that form the implementation should be `private`.

---

## Ex 7.17
* **Exercise:** What, if any, are the differences between using `class` or `struct`?
* **Solution:**

The only difference is the default access level: members defined before the first access specifier are `private` when using `class`, and `public` when using `struct`.

---

## Ex 7.18
* **Exercise:** What is encapsulation? Why is it useful?
* **Solution:**

**Encapsulation** separates a class's interface from its implementation so that users adopting the class in their applications do not need to worry about internal implementation details. Once a class is properly designed, encapsulation guarantees the integrity of the class regardless of how user code interacts with it.

Without encapsulation, if you later need to improve the class's internal implementation, you might be forced to rewrite all user source code that depended on those internals.

For example, most iPhone users do not care how the internal features of their phone are implemented; restricting direct access to low-level internals prevents accidental breakage while still exposing a clean interface.

---

## Ex 7.19
* **Exercise:** Indicate which members of your `Person` class you would declare as `public` and which you would declare as `private`. Explain your choice.
* **Solution:**

Constructors and getter functions (`Name()`, `Address()`) form the public interface, while the data members (`name`, `address`) are encapsulated as `private`:

```cpp
struct Person {
    // constructors
    Person() = default;
    Person(std::string const& name, std::string const& address):
        name(name), address(address) {}
    Person(std::istream& is) {
        read(is, *this);
    }

    // member functions
    std::string Name() const { return name; }
    std::string Address() const { return address; }

    private:
        // data members
        std::string name;
        std::string address;
};
```

---

## Ex 7.20
* **Exercise:** When are friends useful? Discuss the pros and cons of using friends.
* **Solution:**

`friend` declarations allow non-member functions (or other classes) to access the `private` members of an encapsulated class. Furthermore, if a friend function is defined directly inside the class body (a **hidden friend**), there is no need to forward-declare it before the class definition when constructors inside the class call it (such as the `istream` constructor calling `read`).

Defining a friend function inside the class body offers several advantages:
1. It is not introduced into the surrounding namespace for ordinary lookup (found only via ADL), avoiding name collisions in user source files.
2. It is implicitly `inline`, aiding compiler optimization.
3. The data members and the functions accessing them are grouped together inside the class body, improving readability.

A potential drawback is that for large, heavy classes, putting too much code in headers increases header size and compilation time—though well-designed classes generally favor small, focused, reusable responsibilities over monolithic designs.

---

## Ex 7.21
* **Exercise:** Update your `Sales_data` class to hide its implementation. The programs you've written to use `Sales_data` operations should still continue to work. Recompile those programs with your new class definition to verify that they still work.
* **Solution:**

```cpp
#ifndef SALES_DATA_H
#define SALES_DATA_H

#include <iostream>
#include <string>
// Never put "using std::string;" in a header file.
// Always use fully qualified names in header files.

struct Sales_data {
    // friend functions declared
    friend Sales_data add(Sales_data const&, Sales_data const&);
    friend std::ostream& print(std::ostream&, Sales_data const&);
    friend std::istream& read (std::istream& is, Sales_data& item);

    // constructors added
    // Provide multiple ways to initialize Sales_data.
    Sales_data(): bookNo{}, units_sold(0), revenue(0) {}
    Sales_data(std::string const& s): bookNo(s) {}
    Sales_data(std::string const& s, unsigned n, double p):
        bookNo(s), units_sold(n), revenue(p*n) {}
    Sales_data(std::istream& is) {
        // Because the initializer list is empty, the object is default-initialized first.
        read(is, *this);
        // Then read() is called to overwrite the data members.
        // 'this' is a pointer to the Sales_data object on which the constructor was invoked.
    }

    // member functions must be declared inside the class.
    // new members: operations on Sales_data objects
    std::string isbn() const { return bookNo; }

    Sales_data& combine(Sales_data const& rhs) {
        units_sold += rhs.units_sold;
        revenue += rhs.revenue;
        return *this;
    }

    // Encapsulation through private: access specifier
    private:
        double avg_price() const {
            if (units_sold)
                return revenue/units_sold;
            else
                return 0;
        }
        // data members are unchanged from 2.6.1
        std::string bookNo;
        unsigned units_sold = 0;
        double revenue = 0.0;
};

// nonmember Sales_data interface function definitions
Sales_data add(Sales_data const& lhs, Sales_data const& rhs) {
    Sales_data sum = lhs;
    sum.combine(rhs);
    return sum;
}

std::ostream& print(std::ostream& os, Sales_data const& item) {
    os << item.isbn() << " " << item.units_sold << " "
       << item.revenue << " " << item.avg_price();
    return os;
}

std::istream& read (std::istream& is, Sales_data& item) {
    double price = 0;
    is >> item.bookNo >> item.units_sold >> price;
    item.revenue = price * item.units_sold;
    return is;
}

#endif
```

Recompiling and running the bookstore program worked seamlessly.

---

## Ex 7.22
* **Exercise:** Update your `Person` class to hide its implementation.
* **Solution:**

```cpp
#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>

struct Person {
    friend std::istream& read(std::istream&, Person&);
    friend std::ostream& print(std::ostream&, Person const&);

    public:
        // constructors
        Person() = default;
        Person(std::string const& name, std::string const& address):
            name(name), address(address) {}
        Person(std::istream& is) {
            read(is, *this);
        }

        // member functions
        std::string Name() const { return name; }
        std::string Address() const { return address; }

    private:
        // data members
        std::string name;
        std::string address;
};

std::istream& read(std::istream& is, Person& item) {
    is >> item.name >> item.address;
    return is;
}

std::ostream& print(std::ostream& os, Person const& item) {
    os << item.name << " " << item.address;
    return os;
}

#endif
```

---

## Ex 7.23
* **Exercise:** Write your own version of the `Screen` class.
* **Solution:**

Following the design principle of declaring type members and data members before member functions (defining the domain and codomain before mapping rules), while keeping data members properly encapsulated as `private`:

```cpp
#ifndef SCREEN_H
#define SCREEN_H

#include <string>

struct Screen {
    // type member    
    typedef std::string::size_type pos;

    private:
        // data members
        pos cursor = 0;
        pos height = 0, width = 0;
        std::string contents;

    public:
        // constructors
        Screen() = default;
        Screen(pos ht, pos wd, char c): height(ht), width(wd), contents(ht * wd, c) {}

        // other member functions
        char get() const {
            return contents[cursor];
        }

        char get(pos r, pos c) const {
            pos row = r * width;
            return contents[row + c];
        }

        Screen& move(pos r, pos c) {
            pos row = r * width;
            cursor = row + c;
            return *this;
        }
};

#endif
```

---

## Ex 7.24
* **Exercise:** Give your `Screen` class three constructors: a default constructor; a constructor that takes values for height and width and initializes the contents to hold the given number of blanks; and a constructor that takes values for height, width, and a character to use as the contents of the screen.
* **Solution:**

By giving `char c` a default argument of `' '`, a single parameterized constructor handles both the two-argument and three-argument cases:

```cpp
Screen() = default;
Screen(pos ht, pos wd, char c = ' '): height(ht), width(wd), contents(ht * wd, c) {}
```

---

## Ex 7.25
* **Exercise:** Can `Screen` safely rely on the default versions of copy and assignment? If so, why? If not, why not?
* **Solution:**

Yes. Because `Screen` uses built-in integral types (`pos`) and `std::string` (which properly manages its own memory) rather than raw pointers or built-in arrays, the synthesized default copy, assignment, and destruction operations work safely.

---

## Ex 7.26
* **Exercise:** Define `Sales_data::avg_price` as an `inline` function.
* **Solution:**

Because `avg_price` was already defined inside the class body in Ex 7.21, it is implicitly `inline`.

---

## Ex 7.27
* **Exercise:** Add the `move`, `set`, and `display` operations to your version of `Screen`. Test your class by executing the given code.
* **Solution:**

Output produced:
```text
XXXXXXXXXXXXXXXXXXXX#XXXX
XXXXXXXXXXXXXXXXXXXX#XXXX
```

---

## Ex 7.28
* **Exercise:** What would happen in the previous exercise if the return type of `move`, `set`, and `display` was `Screen` rather than `Screen&`?
* **Solution:**

`move` moves `myScreen`'s cursor to `(4, 0)` and returns a copy (Temporary Object 1) of `myScreen`. `set` then modifies `contents[cursor]` to `'#'` on Temporary Object 1 and returns another copy (Temporary Object 2). `display` prints Temporary Object 2's contents. Meanwhile, the original `myScreen` never had its contents modified, so the second `display` prints all `'X'`s.

Expected output:
```text
XXXXXXXXXXXXXXXXXXXX#XXXX
XXXXXXXXXXXXXXXXXXXXXXXXX
```
*(Note: Temporary objects created during expression evaluation are destroyed at the end of the full-expression—i.e., at the semicolon `;`.)*

---

## Ex 7.29
* **Exercise:** Revise your `Screen` class so that `move`, `set`, and `display` functions return `Screen` and check your prediction from the previous exercise.
* **Solution:**

Actual output:
```text
XXXXXXXXXXXXXXXXXXXX#XXXX
XXXXXXXXXXXXXXXXXXXXXXXXX
```

---

## Ex 7.30
* **Exercise:** It is legal but redundant to refer to members through the `this` pointer. Discuss the pros and cons of explicitly using the `this` pointer to access members.
* **Solution:**

* **Pros:** Explicitly returning `*this` is necessary when a member function needs to return the object itself (by reference) or a copy of it (by value). Using `this->member` can also disambiguate when a parameter has the same name as a data member.
* **Cons:** Inside a member function, accessing data members directly without `this->` is cleaner and less verbose, as the compiler implicitly resolves them through `this`.

---

## Ex 7.31
* **Exercise:** Define a pair of classes `X` and `Y`, in which `X` has a pointer to `Y`, and `Y` has an object of type `X`.
* **Solution:**

```cpp
struct Y;

struct X {
    Y* yp = nullptr;
};

struct Y {
    X x;
};
```

---

## Ex 7.32
* **Exercise:** Define your own versions of `Screen` and `Window_mgr` in which `clear` is a member of `Window_mgr` and a friend of `Screen`.
* **Solution:**

```cpp
#ifndef WINDOW_MGR_H
#define WINDOW_MGR_H

#include <vector>
#include <string>
#include "Screen.h"

struct Window_mgr {
    typedef std::vector<Screen>::size_type ScreenIndex;

    private:
        // Screens this Window_mgr is tracking
        // by default, a Window_mgr has one standard sized blank Screen.
        std::vector<Screen> screens{Screen(24, 80, ' ')};

    public:
        void clear(ScreenIndex i) {
            Screen &s = screens[i];
            s.contents = std::string(s.height * s.width, ' ');
        }
};

#endif
```
> **[Correction]:** Included `<vector>` (since `std::vector` is used) and added the closing `#endif` directive to the header guard. (Note that `Screen` must also declare `friend void Window_mgr::clear(ScreenIndex);` after `Window_mgr` is defined.)

---

## Ex 7.33
* **Exercise:** What would happen if we gave `Screen` a `size` member defined as follows? Fix any problems you identify.
* **Solution:**

```cpp
Screen::pos Screen::size() const { /*...*/ }
```

---

## Ex 7.34
* **Exercise:** What would happen if we put the `typedef` of `pos` in the `Screen` class on page 285 as the last line in the class?
* **Solution:**

Names used in declarations—including return types and parameter types—must be seen before they are used. While data members are typically referenced inside function bodies (where member names are resolved after the entire class is seen), type members appear in member declarations themselves and must therefore be declared before use. Moving the `typedef` of `pos` to the last line of `Screen` would cause compilation errors on every member declaration that uses `pos`.

---

## Ex 7.35
* **Exercise:** Explain the following code, indicating which definition of `Type` or `initVal` is used for each use of those names. Say how you would fix any errors.
* **Solution:**

```cpp
#include <string>

using std::string;
typedef string Type;

Type initVal();

class Exercise {
    public:
        typedef double Type;
        Type setVal(Type); // Both parameter and return Type refer to Exercise::Type (double).
        Type initVal();

    private:
        int val;
};

Type Exercise::setVal(Type parm) {
    // Parameter Type is Exercise::Type (double), whereas return Type is ::Type (string).
    // Error: return type does not match the declaration inside the class body.
    val = parm + initVal();
    return val; // Error: cannot convert int to string (::Type).
}
```

Fix: qualify the return type in the out-of-line definition as `Exercise::Type Exercise::setVal(Type parm)`.

---

## Ex 7.36
* **Exercise:** The following initializer is in error. Identify and fix the problem.
* **Solution:**

Undefined behavior because `rem` is initialized before `base` (members are initialized in the order they appear in the class definition, not the order in the constructor initializer list). Fix by declaring `base` before `rem` in the class definition, or initializing `rem` using the constructor parameters directly (`base(i), rem(i % j)`).

---

## Ex 7.37
* **Exercise:** Using the version of `Sales_data` from this section, determine which constructor is used to initialize each of the following variables and list the values of the data members in each object.
* **Solution:**

Both `Sales_data next;` and `Sales_data last("9-999-99999-9");` call the same constructor:
```cpp
Sales_data(std::string s = ""): bookNo(s) {} // acts as the default constructor
```
(While `Sales_data first_item(cin);` calls `Sales_data(std::istream &is)`.)

---

## Ex 7.38
* **Exercise:** We might want to supply `cin` as a default argument to the constructor that takes an `istream&`. Write the constructor declaration that uses `cin` as a default argument.
* **Solution:**

```cpp
Sales_data(std::istream& is = std::cin) { read(is, *this); }
```

---

## Ex 7.39
* **Exercise:** Would it be legal for both the constructor that takes a `string` and the one that takes an `istream&` to have default arguments? If not, why not?
* **Solution:**

Illegal. When creating a `Sales_data` object with no arguments (`Sales_data obj;`), there would be two constructors that are both exact matches, resulting in an ambiguous call error.

---

## Ex 7.40
* **Exercise:** Choose one of the following abstractions (or an abstraction of your own choosing). Determine what data are needed in the class. Provide an appropriate set of constructors. Explain your decisions.
* **Solution:**

Chosen abstraction: **(b) `Date`**

Data members:
```cpp
unsigned year = 0;
unsigned month = 0;
unsigned day = 0;
```

Constructors:
```cpp
Date() = default; // Default constructor
Date(unsigned y, unsigned m, unsigned d): year(y), month(m), day(d) {}
Date(std::istream& is) { read(is, *this); } // Assuming a friend read() function
```

---

## Ex 7.41
* **Exercise:** Rewrite your own version of the `Sales_data` class to use delegating constructors. Add a statement to the body of each of the constructors that prints a message whenever it is executed. Write declarations to construct a `Sales_data` object in every way possible. Study the output until you are certain you understand the order of execution among delegating constructors.
* **Solution:**
[TODO]

---

## Ex 7.42
* **Exercise:** For the class you wrote for Exercise 7.40 in Section 7.5.1, decide whether any of the constructors might use delegation. If so, write the delegating constructor(s) for your class. If not, look at the list of abstractions and choose one that you think would use a delegating constructor. Write the class definition for that abstraction.
* **Solution:**

Unless a constructor body contains complex validation or setup logic that other constructors need to reuse, delegating constructors are not strictly necessary for a simple `Date` class (though `Date(): Date(0, 0, 0) {}` could delegate to the three-parameter constructor).

---

## Ex 7.43
* **Exercise:** Assume we have a class named `NoDefault` that has a constructor that takes an `int`, but has no default constructor. Define a class `C` that has a member of type `NoDefault`. Define the default constructor for `C`.
* **Solution:**

```cpp
struct C {
    C(): c_mem(0) {} // default constructor for C

    private:
        NoDefault c_mem;
};
```

---

## Ex 7.44
* **Exercise:** Is the following declaration legal? If not, why not?
  ```cpp
  vector<NoDefault> vec(10);
  ```
* **Solution:**

Illegal. Because `NoDefault` defines a constructor taking an `int` without defining a default constructor, the compiler does not synthesize one, so there is no default initializer for the 10 elements in `vector<NoDefault> vec(10);`.

---

## Ex 7.45
* **Exercise:** What if we defined the `vector` in the previous exercise to hold objects of type `C`?
* **Solution:**

Valid. `vector<C> cvec(10);` works without issue because `C` defines a default constructor that initializes `c_mem(0)` via `NoDefault`'s `int` constructor.

---

## Ex 7.46
* **Exercise:** Which, if any, of the following statements are untrue? Why?
* **Solution:**

* **(a) Untrue.** If a class does not explicitly define any constructors, the compiler generates a synthesized default constructor.
* **(b) Untrue.** A default constructor is any constructor that can be called with no arguments—including a constructor whose parameters all have default arguments.
* **(c) Untrue.** Providing default values is better than leaving members uninitialized (undefined). Moreover, a class without a default constructor cannot be used as the element type of a built-in array without explicit initializers, nor can it be value-initialized in containers like `std::vector<T>(n)`.
* **(d) Untrue.** The compiler generates a synthesized default constructor *only* if no other constructors are explicitly defined, and built-in data members without in-class initializers remain uninitialized when default-initialized.

---

## Ex 7.47
* **Exercise:** Explain whether the `Sales_data` constructor that takes a `string` should be `explicit`. What are the benefits of making the constructor `explicit`? What are the drawbacks?
* **Solution:**

The `Sales_data` constructor taking a `string` should be `explicit`.

Before allowing implicit class-type conversions, one must weigh the gained convenience against potential loss of type safety and unintended conversions. While `std::string` benefits from implicit conversion from C-style character arrays (`const char*`), converting an arbitrary `std::string` into a `Sales_data` object with `0` units sold and `0.0` revenue is rarely useful and can hide bugs when passing a `string` by mistake to functions expecting `Sales_data`. Keeping single-argument constructors `explicit` by default prevents unintended conversions while still allowing explicit construction when needed.

---

## Ex 7.48
* **Exercise:** Assuming the `Sales_data` constructors are not `explicit`, what operations happen during the following definitions? What happens if the `Sales_data` constructors are `explicit`?
* **Solution:**

Whether the `Sales_data` constructor taking a `string` is `explicit` or not makes no difference here, because direct initialization is used rather than implicit conversion:

```cpp
string null_isbn("9-999-99999-9"); // Constructs string null_isbn initialized to "9-999-99999-9".

Sales_data item1(null_isbn); // Direct-initializes item1 using null_isbn.

Sales_data item2("9-999-99999-9");
// Direct-initializes item2 from a temporary string initialized to "9-999-99999-9".
```

---

## Ex 7.49
* **Exercise:** For each of the three following declarations of `combine`, explain what happens if we call `i.combine(s)`, where `i` is a `Sales_data` and `s` is a `string`:
  * `(a) Sales_data &combine(Sales_data);`
  * `(b) Sales_data &combine(Sales_data&);`
  * `(c) Sales_data &combine(const Sales_data&) const;`
* **Solution:**

Assuming the constructor taking a `string` is not `explicit`:

* **(a)** `s` is implicitly converted into a temporary `Sales_data` object, which is used to initialize the value parameter. Valid.
* **(b)** Error. A non-`const` lvalue reference (`Sales_data&`) cannot bind to a temporary `Sales_data` object.
* **(c)** Although a reference to `const` (`const Sales_data&`) can bind to a temporary, declaring `combine` itself as a `const` member function prevents it from modifying the calling object's `units_sold` and `revenue` members, causing a compilation error inside `combine`.

---

## Ex 7.50
* **Exercise:** Determine whether any of your `Person` class constructors should be `explicit`.
* **Solution:**

The single-argument `istream` constructor should be `explicit` to prevent unintended implicit conversions from `std::istream` to `Person`:

```cpp
explicit Person(std::istream& is) {
    read(is, *this);
}
```

---

## Ex 7.51
* **Exercise:** Why do you think `vector` defines its single-argument constructor as `explicit`, but `string` does not?
* **Solution:**

Constructing a `std::string` from a `const char*` string literal is intuitive and preserves the value representation. In contrast, implicitly converting an integer `i` into a `std::vector` of size `i` is unintuitive and error-prone, as an integer does not conceptually represent a container of elements.

---

## Ex 7.52
* **Exercise:** Using our first version of `Sales_data` from Section 2.6.1 (p. 72), explain the following initialization. Identify and fix any problems.
* **Solution:**

In C++11, the presence of in-class initializers prevents `Sales_data` from being an aggregate class (though C++14 relaxed this rule), so brace initialization `Sales_data item = {"978-0590353403", 25, 15.99};` fails without a matching three-parameter constructor. Removing the in-class initializers makes it a valid C++11 aggregate class:

```cpp
struct Sales_data {
    std::string bookNo;
    unsigned units_sold;
    double revenue;
};
```

---

## Ex 7.53
* **Exercise:** Define your own version of `Debug`.
* **Solution:**
[TODO]

---

## Ex 7.54
* **Exercise:** Should the members of `Debug` that begin with `set_` be declared as `constexpr`? If not, why not?
* **Solution:**

In C++11, `constexpr` member functions are implicitly `const` and cannot modify data members (`io`, `hw`, `other`), so declaring the `set_` functions as `constexpr` results in an error (though C++14 relaxed this restriction for non-`const` `constexpr` member functions).

---

## Ex 7.55
* **Exercise:** Is the `Data` class from Section 7.5.5 (p. 298) a literal class? If not, why not? If so, explain why it is.
* **Solution:**

Under the C++11 standard used by *C++ Primer*, `Data` is **not** a literal class because all data members of a literal class must have literal types, and `std::string` was not a literal type in C++11 (though starting in C++20, `std::string` and `std::vector` gained `constexpr` constructors and destructors).

---

## Ex 7.56
* **Exercise:** What is a `static` class member? What are the advantages of `static` members? How do they differ from ordinary members?
* **Solution:**

A **`static` class member** is a data member or member function associated with the class itself rather than with individual objects of the class. A `static` data member exists for the entire duration of the program and is shared across all objects of that class.

Key differences from ordinary members:
1. A `static` data member does not contribute to the size of class objects, so its type can be an incomplete type (including the class type itself).
2. A `static` data member can be used as a default argument in member functions, whereas ordinary data members cannot (since ordinary members require a specific object instance, and `this` is not available in parameter lists).

---

## Ex 7.57
* **Exercise:** Write your own version of the `Account` class.
* **Solution:**
[TODO]

---

## Ex 7.58
* **Exercise:** Which, if any, of the following `static` data member declarations and definitions are errors? Explain why.
* **Solution:**

```cpp
// example.h
class Example {
    public: 
        static double rate = 6.5; // Error: cannot initialize a non-const static data member inside the class body (unless inline static in C++17+).
        static const int vecSize = 20;
        static vector<double> vec(vecSize);
        // Error: in-class initializers must use = or {}, so vec(vecSize) is parsed as a function declaration where vecSize is not a type.
};

// example.C
#include "example.h"
double Example::rate = 6.5;
vector<double> Example::vec(Example::vecSize);
```
> **[Correction]:** In `example.C`, `rate` and `vec` should be initialized with their values (`double Example::rate = 6.5;` and `vector<double> Example::vec(Example::vecSize);`) since their in-class initializers in `example.h` were invalid.
