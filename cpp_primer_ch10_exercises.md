# C++ Primer Chapter 10 Exercises

## Study Notes: Algorithms, Lambdas, and `std::bind`

* Remember that the original purpose of lambda expressions is to pass predicates (callables) to generic algorithms.
* When you pass a function pointer (or function identifier) to an algorithm, the compiler only knows the function's type; which concrete function that pointer refers to must be determined at runtime by dereferencing it.
* A lambda is not a pointer—it is an unnamed, unique class type. When you write a lambda, the compiler generates a unique class whose function call operator (`operator()`) contains the lambda's body. Passing a lambda to an algorithm passes an object of that class, so the target code is known at compile time, and because member functions defined inside a class body are implicitly `inline`, the lambda body is very likely to be inlined.
* Algorithms are function templates—not sets of overloaded functions for different predicate types. They are defined for an arbitrary callable type `T`, so any callable object can be passed.
* Generic algorithms accept only unary or binary predicates. By using a lambda where a unary predicate is expected, you can capture parameters from the enclosing function and use them inside the lambda body, making algorithms much more flexible:

```cpp
return_type encl_func (encl_func_parameter_list) {
    // encl_func has multiple parameters. some_algorithm takes a unary predicate as an argument.
    // Using a lambda, elements in the iterator range are passed via lambda_parameter,
    // while encl_func's variables are accessed via [capture_list].
    some_algorithm(iterator_range, [captured_variables](lambda_parameter) { lambda_body });

    return return_type;
}
```

* Avoid implicit capture lists (`[=]` or `[&]`), and avoid omitting parameter lists or trailing return types when clarity matters—explicit is better than implicit.
* Avoid replacing lambdas that capture local variables with `std::bind`.

---

## Ex 10.1, Ex 10.2
* **Exercise:** The `algorithm` header defines a function named `count` that, like `find`, takes a pair of iterators and a value. `count` returns a count of how often that value appears. Read a sequence of `int`s into a `vector` and print the count of how many elements have a given value. Repeat the previous program, but read values into a `list` of `string`s (or `int`s).
* **Solution:**

### `vector` version
```cpp
int main () {
    vector<int> ivec;
    for (int i = 0; cin >> i;) {
        ivec.push_back(i);
    }

    cin.clear();
    string discard;
    cin >> discard;

    int search = 0;
    cin >> search;

    cout << count(ivec.begin(), ivec.end(), search) << endl;
}
```

### `list` version
```cpp
int main () {
    list<int> ilst;
    for (int i = 0; cin >> i;) {
        ilst.push_back(i);
    }

    cin.clear();
    string discard;
    cin >> discard;

    int search = 0;
    cin >> search;

    cout << count(ilst.begin(), ilst.end(), search) << endl;
}
```

Regardless of the container type, the program works consistently.

---

## Ex 10.3
* **Exercise:** Use `accumulate` to sum the elements in a `vector<int>`.
* **Solution:**

The `accumulate` function is defined in the `<numeric>` header rather than `<algorithm>`.

```cpp
int main () {
    vector<int> ivec;
    for (int i = 0; cin >> i;) {
        ivec.push_back(i);
    }

    cin.clear();
    string discard;
    cin >> discard;

    cout << accumulate(ivec.cbegin(), ivec.cend(), 0) << endl;
}
```

---

## Ex 10.4
* **Exercise:** Assuming `v` is a `vector<double>`, what, if anything, is wrong with calling `accumulate(v.cbegin(), v.cend(), 0)`?
* **Solution:**

The code itself is legal, but because the third argument (`0`, an `int`) determines the return type and the `+` operator used internally, the elements of `v` are converted to `int` during addition, truncating their fractional parts.

---

## Ex 10.5
* **Exercise:** In the call to `equal` on rosters, what would happen if both rosters held C-style strings, rather than `library string`s?
* **Solution:**

If `equal` is called on containers (`roster1`, `roster2`) whose elements are C-style strings, each element has type `const char*` rather than `std::string` (or `char`). Consequently, `equal` compares pointer addresses with `==` rather than string contents—even if two strings contain identical characters, `equal` will return `false` if they are stored at different memory addresses.

---

## Ex 10.6
* **Exercise:** Using `fill_n`, write a program to set a sequence of `int` values to `0`.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using std::cout; using std::endl;
using std::vector; using std::fill_n; using std::fill;

int main() {
    vector<int> ivec = {1, 2, 3, 44, 51, 23, 90, 7};

    for (auto i : ivec) {
        cout << i << " ";
    }
    cout << endl;

    fill_n(ivec.begin(), ivec.size(), 0); // Using fill_n

    fill(ivec.begin(), ivec.end(), 0); // Using fill

    for (auto i : ivec) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}
```

---

## Ex 10.7
* **Exercise:** Determine if there are any errors in the following programs and, if so, correct the error(s):
  * `(a)` `vector<int> vec; list<int> lst; int i; while (cin >> i) lst.push_back(i); copy(lst.cbegin(), lst.cend(), vec.begin());`
  * `(b)` `vector<int> vec; vec.reserve(10); fill_n(vec.begin(), 10, 0);`
* **Solution:**

* **(a)**
  * **Prediction:** Looks fine at first glance.
  * **Result:** Causes a runtime error. Because generic algorithms do not change the size of containers, passing an empty `vector` as the destination writes to unallocated memory. To fix it, resize the `vector` before calling `copy` (or use `back_inserter(vec)`):
  ```cpp
  vector<int> vec; list<int> lst; int i;
  while (cin >> i) {
      lst.push_back(i);
  }
  vec.resize(lst.size()); // Resize the vector first.
  copy(lst.begin(), lst.end(), vec.begin());
  ```

* **(b)**
  * `vec.resize(10);` should have been used instead of `vec.reserve(10);` (since `reserve` changes `capacity`, leaving `size` at `0`), or alternatively `fill_n(back_inserter(vec), 10, 0);`.

---

## Ex 10.8
* **Exercise:** We said that algorithms do not change the size of the containers over which they operate. Why doesn't the use of `back_inserter` invalidate this claim?
* **Solution:**

When `back_inserter(vec)` is used, the container's size changes not because the algorithm itself modifies the container, but because assigning a value to the `back_insert_iterator` invokes `vec.push_back()`. From the algorithm's perspective, it is simply assigning values through an output iterator (whose increment operator is a no-op returning `*this`).

---

## Ex 10.9
* **Exercise:** Implement your own version of `elimDups`. Test your program by printing the `vector` after you read the input, after the call to `unique`, and after the call to `erase`.
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout; using std::endl;
using std::ifstream;
using std::vector; using std::string;
using std::sort;

void elimDups (vector<string>& sv) {
    sort(sv.begin(), sv.end());

    vector<string>::iterator u_iter = unique(sv.begin(), sv.end());

    sv.erase(u_iter, sv.end());
}

int main(int argc, char* argv[]) {
    ifstream input_file(argv[1]);

    vector<string> svec;

    for (string input; input_file >> input;) {
        svec.push_back(input);
    }

    for (auto s : svec) {
        cout << s << " ";
    }
    cout << endl << "///////////////////////////////////////////" << endl;

    elimDups(svec);

    for (auto s : svec) {
        cout << s << " ";
    }
    cout << endl;  

    return 0;
}
```

**Terminal Output:**
```text
./primer_ex1009 input_file.txt
Torches are made to light, jewels to wear, Dainties to taste, fresh beauty for the use, Herbs for their smell, and sappy plants to bear; Things growing to themselves are growth's abuse, Seeds spring from seeds, and beauty breedeth beauty; Thou wast begot; to get it is thy duty. Upon the earth's increase why shouldst thou feed, Unless the earth with thy increase be fed? By law of nature thou art bound to breed, That thine may live when thou thyself art dead; And so in spite of death thou dost survive, In that thy likeness still is left alive. 
///////////////////////////////////////////
And By Dainties Herbs In Seeds That Things Thou Torches Unless Upon abuse, alive. and are art be bear; beauty beauty; begot; bound breed, breedeth dead; death dost duty. earth earth's fed? feed, for fresh from get growing growth's in increase is it jewels law left light, likeness live made may nature of plants sappy seeds, shouldst smell, so spite spring still survive, taste, that the their themselves thine thou thy thyself to use, wast wear, when why with
```

Calling `sort` arranges strings starting with uppercase letters alphabetically first (based on ASCII values), followed by strings starting with lowercase letters alphabetically.

---

## Ex 10.10
* **Exercise:** Why do you think the algorithms don't change the size of containers?
* **Solution:**

Algorithms operate via iterators, and changing a container's size risks invalidating those iterators. Prohibiting algorithms from resizing containers keeps iterator lifetimes safe and predictable.

As *C++ Primer* notes: *"When you use an iterator, it is a good idea to minimize the part of the program during which an iterator must stay valid."* Because an algorithm requires its iterators to remain valid throughout its execution, separating iterator-based algorithms from container size modifications prevents invalidation bugs.

---

## Ex 10.11
* **Exercise:** Write a program that uses `stable_sort` and `isShorter` to sort a `vector` passed to your version of `elimDups`. Print the `vector` to verify that your program is correct.
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout; using std::endl;
using std::ifstream;
using std::vector; using std::string;
using std::sort; using std::stable_sort;

void elimDups (vector<string>& sv) {
    sort(sv.begin(), sv.end());

    vector<string>::iterator u_iter = unique(sv.begin(), sv.end());

    sv.erase(u_iter, sv.end());
}

bool isShorter (string const& s1, string const& s2) {
    if (s1.size() < s2.size()) {
        return true;
    }
    else {
        return false;
    }
}

int main(int argc, char* argv[]) {
    ifstream input_file(argv[1]);

    vector<string> svec;

    for (string input; input_file >> input;) {
        svec.push_back(input);
    }

    for (auto s : svec) {
        cout << s << " ";
    }
    cout << endl << "///////////////////////////////////////////" << endl;

    elimDups(svec);
    stable_sort(svec.begin(), svec.end(), isShorter);

    for (auto s : svec) {
        cout << s << " ";
    }
    cout << endl;  

    return 0;
}
```

**Terminal Output:**
```text
./primer_ex1011 input_file.txt
Torches are made to light, jewels to wear, Dainties to taste, fresh beauty for the use, Herbs for their smell, and sappy plants to bear; Things growing to themselves are growth's abuse, Seeds spring from seeds, and beauty breedeth beauty; Thou wast begot; to get it is thy duty. Upon the earth's increase why shouldst thou feed, Unless the earth with thy increase be fed? By law of nature thou art bound to breed, That thine may live when thou thyself art dead; And so in spite of death thou dost survive, In that thy likeness still is left alive. 
///////////////////////////////////////////
By In be in is it of so to And and are art for get law may the thy why That Thou Upon dost fed? from left live made that thou use, wast when with Herbs Seeds bear; bound dead; death duty. earth feed, fresh sappy spite still their thine wear, Things Unless abuse, alive. beauty begot; breed, jewels light, nature plants seeds, smell, spring taste, Torches beauty; earth's growing thyself Dainties breedeth growth's increase likeness shouldst survive, themselves
```

---

## Ex 10.12
* **Exercise:** Write a function named `compareIsbn` that compares the `isbn()` members of two `Sales_data` objects. Use that function to sort a `vector` that holds `Sales_data` objects.
* **Solution:**

Defined a `friend` function named `isbnShorter` inside the `Sales_data` class body to access `bookNo` directly without calling `isbn()`.

### Addition to `Sales_data.h`
```cpp
friend bool isbnShorter (Sales_data const& item_1, Sales_data const& item_2) {
    if (item_1.bookNo < item_2.bookNo) {
        return true;
    }
    else {
        return false;
    }
}
```

### `primer_ex1012.cpp`
```cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include "Sales_data.h"

using std::cout; using std::cin; using std::endl;
using std::ifstream;
using std::vector;
using std::string; using std::getline;
using std::sort;

int main(int argc, char * argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << endl;
        return -1;
    }
    
    vector<Sales_data> Sdvec;

    ifstream input(argv[1]);

    if (!input.is_open()) {
        std::cerr << "Cannot open file." << endl;
        return -1;
    }

    Sales_data temp;

    while(read(input, temp)) {
        Sdvec.push_back(temp);
    }

    for (auto Sd : Sdvec) {
        print(cout, Sd);
        cout << endl;
    }
    cout << '
' << "/////////////////////////////////////" << '
' << endl;

    sort(Sdvec.begin(), Sdvec.end(), isbnShorter);

    for (auto Sd : Sdvec) {
        print(cout, Sd);
        cout << endl;
    }
}
```

### `input_file.txt`
```text
0-321-71411-3 5 24.99
0-201-70353-X 2 19.99
0-590-35340-3 10 15.00
0-201-78345-X 3 22.50
0-13-110362-8 1 45.00
```

### Terminal Output
```text
./primer_ex1012 input_file.txt
0-321-71411-3 5 124.95 24.99
0-201-70353-X 2 39.98 19.99
0-590-35340-3 10 150 15
0-201-78345-X 3 67.5 22.5
0-13-110362-8 1 45 45

/////////////////////////////////////

0-13-110362-8 1 45 45
0-201-70353-X 2 39.98 19.99
0-201-78345-X 3 67.5 22.5
0-321-71411-3 5 124.95 24.99
0-590-35340-3 10 150 15
```

---

## Ex 10.13
* **Exercise:** The library defines an algorithm named `partition` that takes a predicate and partitions the container so that values for which the predicate is `true` appear in the first part and those for which the predicate is `false` appear in the second part. The algorithm returns an iterator just past the last element for which the predicate returned `true`. Write a function that takes a `string` and returns a `bool` indicating whether the `string` has five characters or more. Use that function to partition `words`. Print the elements that have five or more characters.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout; using std::cin; using std::endl;
using std::vector;
using std::string;
using std::partition;

bool less_than_five (string const& s) {
    if (s.size() < 5) {
        return true;
    }
    else {
        return false;
    }
}

int main() {
    vector<string> words;
    string input;

    while (cin >> input) {
        words.push_back(input);
    }

    for (auto s : words) {
        cout << s << " ";
    }
    cout << endl << '
' << "//////////////////////////" << '
' << endl;

    vector<string>::iterator it = partition(words.begin(), words.end(), less_than_five);

    while (it != words.end()) {
        cout << *it << " ";
        ++it;
    }
    cout << endl;
    
    return 0;
}
```

---

## Ex 10.14
* **Exercise:** Write a lambda that takes two `int`s and returns their sum.
* **Solution:**

```cpp
auto sum = [](int i, int j) -> int { return i + j; };
```

---

## Ex 10.15
* **Exercise:** Write a lambda that captures an `int` from its enclosing function and takes an `int` parameter. The lambda should return the sum of the captured `int` and the `int` parameter.
* **Solution:**

```cpp
int sum(int i, int j) {
    return [i](int j) -> int { return i + j; }(j);
}
```

---

## Ex 10.16
* **Exercise:** Write your own version of the `biggies` function using lambdas.
* **Solution:**

Point for improvement: Because relational operators (`>`, `<`) already return `bool`, the comparison expression itself can be returned directly without using an `if-else` statement or conditional operator.

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout; using std::endl;
using std::vector; using std::string;
using std::sort; using std::stable_sort; using std::for_each;

void elimDups (vector<string>& sv) {
    sort(sv.begin(), sv.end());

    vector<string>::iterator u_iter = unique(sv.begin(), sv.end());

    sv.erase(u_iter, sv.end());
}

string make_plural(size_t ctr, string const& word, string const& ending) {
    return (ctr > 1) ? word + ending : word;
}

void biggies(vector<string>& words, vector<string>::size_type sz) {
    elimDups(words);

    stable_sort(words.begin(), words.end(),
    [](string const& s1, string const& s2) -> bool {
        return (s1.size() < s2.size()) ? true : false;
    });

    auto wc = find_if(words.begin(), words.end(),
    [sz](string const& s) -> bool {
        return (s.size() >= sz) ? true : false;
    });

    auto count = words.end() - wc;

    cout << count << " " << make_plural(count, "word", "s") << " of length " << sz << " or longer" << endl;

    for_each(wc, words.end(), [](string const& s) { cout << s << " "; });
}
```

---

## Ex 10.17
* **Exercise:** Rewrite Exercise 10.12 from Section 10.3.1 (p. 387) to use a lambda in the call to `sort` instead of the `compareIsbn` function.
* **Solution:**

Applying the direct boolean return style to the lambda expression body:

```cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include "Sales_data.h"

using std::cout; using std::cin; using std::endl;
using std::ifstream;
using std::vector;
using std::string; using std::getline;
using std::sort;

int main(int argc, char * argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << endl;
        return -1;
    }
    
    vector<Sales_data> Sdvec;

    ifstream input(argv[1]);

    if (!input.is_open()) {
        std::cerr << "Cannot open file." << endl;
        return -1;
    }

    Sales_data temp;

    while(read(input, temp)) {
        Sdvec.push_back(temp);
    }

    for (auto Sd : Sdvec) {
        print(cout, Sd);
        cout << endl;
    }
    cout << '
' << "/////////////////////////////////////" << '
' << endl;

    sort(Sdvec.begin(), Sdvec.end(), [](Sales_data const& item_1, Sales_data const& item_2) -> bool {
        return (item_1.isbn() < item_2.isbn());
    });

    for (auto Sd : Sdvec) {
        print(cout, Sd);
        cout << endl;
    }
}
```

**Terminal Output:**
```text
./primer_ex1017 Sales_data_sample.txt
0-321-71411-3 5 124.95 24.99
0-201-70353-X 2 39.98 19.99
0-590-35340-3 10 150 15
0-201-78345-X 3 67.5 22.5
0-13-110362-8 1 45 45

/////////////////////////////////////

0-13-110362-8 1 45 45
0-201-70353-X 2 39.98 19.99
0-201-78345-X 3 67.5 22.5
0-321-71411-3 5 124.95 24.99
0-590-35340-3 10 150 15
```

---

## Ex 10.18
* **Exercise:** Rewrite `biggies` to use `partition` instead of `find_if`. We described the `partition` algorithm in Exercise 10.13 in Section 10.3.1 (p. 387).
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout; using std::endl;
using std::vector; using std::string;
using std::sort; using std::partition; using std::for_each; using std::unique;

void elimDups (vector<string>& sv) {
    sort(sv.begin(), sv.end());

    vector<string>::iterator u_iter = unique(sv.begin(), sv.end());

    sv.erase(u_iter, sv.end());
}

string make_plural(size_t ctr, string const& word, string const& ending) {
    return (ctr > 1) ? word + ending : word;
}

void biggies(vector<string>& words, vector<string>::size_type sz) {
    elimDups(words);

    auto wc = partition(words.begin(), words.end(), [sz](string const& s) -> bool {
        return s.size() < sz;
    });

    auto count = words.end() - wc;

    cout << count << " " << make_plural(count, "word", "s") << " of length " << sz << " or longer" << endl;

    for_each(wc, words.end(), [](string const& s) { cout << s << " "; });
    cout << endl;
}
```

---

## Ex 10.19
* **Exercise:** Rewrite the previous exercise to use `stable_partition`, which like `stable_sort` maintains the original element order in the partitioned sequence.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout; using std::endl;
using std::vector; using std::string;
using std::sort; using std::stable_partition; using std::for_each; using std::unique;

void elimDups (vector<string>& sv) {
    sort(sv.begin(), sv.end());

    vector<string>::iterator u_iter = unique(sv.begin(), sv.end());

    sv.erase(u_iter, sv.end());
}

string make_plural(size_t ctr, string const& word, string const& ending) {
    return (ctr > 1) ? word + ending : word;
}

void biggies(vector<string>& words, vector<string>::size_type sz) {
    elimDups(words);

    auto wc = stable_partition(words.begin(), words.end(), [sz](string const& s) -> bool {
        return s.size() < sz;
    });

    auto count = words.end() - wc;

    cout << count << " " << make_plural(count, "word", "s") << " of length " << sz << " or longer" << endl;

    for_each(wc, words.end(), [](string const& s) { cout << s << " "; });
    cout << endl;
}
```

---

## Ex 10.20
* **Exercise:** The library defines an algorithm named `count_if`. Like `find_if`, this function takes a pair of iterators denoting an input range and a predicate that it applies to each element in the given range. `count_if` returns a count of how often the predicate is true. Use `count_if` to rewrite the portion of our program that counted how many words are greater than length 6.
* **Solution:**

```cpp
auto count = count_if(words.begin(), words.end(), [sz](string const& s) -> bool {
    return s.size() >= sz; // Or s.size() > 6
});
```

---

## Ex 10.21
* **Exercise:** Write a lambda that captures a local `int` variable and decrements that variable until it reaches `0`. Once the variable is `0` additional calls should no longer decrement the variable. The lambda should return a `bool` that indicates whether the captured variable is `0`.
* **Solution:**

```cpp
int main() {
    int i = 20;

    auto lambda = [&i]() -> bool {
        if (i > 0) {
            --i;
        }
        return i == 0;
    };

    return 0;
}
```
> **[Correction]:** Updated the lambda body so that it stops decrementing once `i` reaches `0` and returns `true` when `i == 0` (the original version decremented unconditionally and returned `i > 0`).

---

## Ex 10.22
* **Exercise:** Rewrite the program to count words of size 6 or less using functions in place of the lambdas.
* **Solution:**

Define a function named `greater`:

```cpp
bool greater (string const& s, vector<string>::size_type sz) {
    return s.size() >= sz;
}
```

Then replace the `count` definition with:
```cpp
auto count = count_if(words.begin(), words.end(), bind(greater, _1, sz));
```

---

## Ex 10.23
* **Exercise:** How many arguments does `bind` take?
* **Solution:**

`1 + (number of parameters of the callable being bound)` — i.e., the callable itself plus one argument (either a fixed value or a placeholder `_n`) for each parameter of that callable.
> **[Correction]:** Corrected the formula from `(number of parameters) - (number of placeholders)` to `1 + (number of parameters of the bound callable)`.

---

## Ex 10.24
* **Exercise:** Use `bind` and `check_size` to find the first element in a `vector` of `int`s that has a value greater than the length of a specified `string` value.
* **Solution:**
[TODO]

---

## Ex 10.25
* **Exercise:** In the exercises for Section 10.3.2 (p. 392) you wrote a version of `biggies` that uses `partition`. Rewrite that function to use `check_size` and `bind`.
* **Solution:**
[TODO]

---

## Ex 10.26
* **Exercise:** Explain the differences among the three kinds of insert iterators.
* **Solution:**

* Assigning a value `t` to `it = back_inserter(c)` is equivalent to calling `c.push_back(t)`.
* Assigning a value `t` to `it = front_inserter(c)` is equivalent to calling `c.push_front(t)`.
* Assigning a value `t` to `it = inserter(c, iter)` is equivalent to `it = c.insert(iter, t); ++it;`.

---

## Ex 10.27
* **Exercise:** In addition to `unique` (Section 10.2.3, p. 384), the library defines function named `unique_copy` that takes a third iterator denoting a destination into which to copy the unique elements. Write a program that uses `unique_copy` to copy the unique elements from a `vector` into an initially empty `list`.
* **Solution:**

```cpp
#include <iostream>
#include <algorithm>
#include <vector>
#include <list>

using std::cout; using std::cin; using std::endl;
using std::unique_copy;
using std::vector; using std::list;

int main() {
    vector<int> ivec;

    for (int i = 0; cin >> i;) {
        ivec.push_back(i);
    }

    list<int> ilst;
    ilst.resize(ivec.size()); // resize ilst to have the same size as ivec.
    auto it = unique_copy(ivec.begin(), ivec.end(), ilst.begin()); // copy unique elements into ilst
    ilst.erase(it, ilst.end()); // erase leftover elements.

    for (auto i : ilst) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}
```

---

## Ex 10.28
* **Exercise:** Copy a `vector` that holds the values `1` through `9` inclusive, into three other containers. Use an `inserter`, a `back_inserter`, and a `front_inserter`, respectively to add elements to these containers. Predict how the output sequence varies by the kind of inserter and verify your predictions by running your programs.
* **Solution:**

```cpp
#include <iostream>
#include <algorithm>
#include <iterator>
#include <vector>
#include <deque>

using std::cout; using std::cin; using std::endl;
using std::unique_copy;
using std::back_inserter; using std::front_inserter; using std::inserter;
using std::vector; using std::deque;

int main() {
    vector<int> iv_1 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    deque<int> iv_2, iv_3, iv_4;

    auto it_b = back_inserter(iv_2);
    auto it_f = front_inserter(iv_3);
    auto it_i = inserter(iv_4, iv_4.begin());

    for (auto i : iv_1) {
        it_b = i;
        it_f = i;
        it_i = i;
    }

    for (auto i : iv_2) {
        cout << i << " ";
    }
    cout << endl;

    for (auto i : iv_3) {
        cout << i << " ";
    }
    cout << endl;

    for (auto i : iv_4) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}
```
> **[Correction]:** Fixed `it_b = 1; it_f = 1; it_i = 1;` inside the loop to `it_b = i; it_f = i; it_i = i;` so that the actual elements `1` through `9` are copied.

**Expected Output:**
```text
1 2 3 4 5 6 7 8 9
9 8 7 6 5 4 3 2 1
1 2 3 4 5 6 7 8 9
```

**Terminal Output:**
```text
./primer_ex1028
1 2 3 4 5 6 7 8 9 
9 8 7 6 5 4 3 2 1 
1 2 3 4 5 6 7 8 9
```

---

## Ex 10.29
* **Exercise:** Write a program using stream iterators to read a text file into a `vector` of `string`s.
* **Solution:**

```cpp
#include <iostream>
#include <iterator>
#include <vector>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::istream_iterator;
using std::vector; using std::string;

int main() {
    istream_iterator<string> cin_it(cin);
    istream_iterator<string> eof_it;

    vector<string> sv (cin_it, eof_it);

    for (auto s : sv) {
        cout << s << " ";
    }
    cout << endl;

    return 0;
}
```

---

## Ex 10.30
* **Exercise:** Use stream iterators, `sort`, and `copy` to read a sequence of integers from the standard input, sort them, and then write them back to the standard output.
* **Solution:**

```cpp
#include <iostream>
#include <iterator>
#include <algorithm>
#include <vector>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::istream_iterator; using std::ostream_iterator;
using std::sort; using std::copy;
using std::vector; using std::string;

int main() {
    istream_iterator<string> cin_it(cin);
    istream_iterator<string> eof_it;
    ostream_iterator<string> cout_it(cout, " ");

    vector<string> sv(cin_it, eof_it);

    sort(sv.begin(), sv.end());

    copy(sv.begin(), sv.end(), cout_it);

    cout << endl;

    return 0;
}
```

**Terminal Output:**
```text
./primer_ex1030
this is a vector of strings. this program will sort the elements using std::sort algorithm and print the result using std::ostream_iterator.
a algorithm and elements is of print program result sort std::ostream_iterator. std::sort strings. the the this this using using vector will
```

---

## Ex 10.31
* **Exercise:** Update the program from the previous exercise so that it prints only the unique elements. Your program should use `unique_copy` (Section 10.4.1, p. 403).
* **Solution:**

```cpp
#include <iostream>
#include <iterator>
#include <algorithm>
#include <vector>
#include <string>

using std::cout; using std::cin; using std::endl;
using std::istream_iterator; using std::ostream_iterator;
using std::sort; using std::unique_copy;
using std::vector; using std::string;

int main() {
    istream_iterator<string> cin_it(cin);
    istream_iterator<string> eof_it;
    ostream_iterator<string> cout_it(cout, " ");

    vector<string> sv(cin_it, eof_it);

    sort(sv.begin(), sv.end());

    unique_copy(sv.begin(), sv.end(), cout_it);

    cout << endl;

    return 0;
}
```

**Terminal Output:**
```text
./primer_ex1030
this is a vector of strings. this program will sort the elements using std::sort algorithm and print the result using std::ostream_iterator.
a algorithm and elements is of print program result sort std::ostream_iterator. std::sort strings. the this using vector will 
```

---

## Ex 10.32
* **Exercise:** Rewrite the bookstore problem from Section 1.6 (p. 24) using a `vector` to hold the transactions and various algorithms to do the processing. Use `sort` with your `compareIsbn` function from Section 10.3.1 (p. 387) to arrange the transactions in order, and then use `find` and `accumulate` to do the sum.
* **Solution:**
[TODO]

---

## Ex 10.33
* **Exercise:** Write a program that takes the names of an input file and two output files. The input file should hold integers. Using an `istream_iterator` read the input file. Using `ostream_iterator`s, write the odd numbers into the first output file. Each value should be followed by a space. Write the even numbers into the second file. Each of these values should be placed on a separate line.
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <iterator>
#include <algorithm>

using std::cerr; using std::endl;
using std::ifstream; using std::ofstream;
using std::vector;
using std::istream_iterator; using std::ostream_iterator;
using std::partition; using std::copy;

int main(int argc, char* argv[]) {
    if (argc < 4) {
        cerr << "Usage: " << argv[0] << " <input_file> <output_file_1> <output_file_2>" << endl;
        return -1;
    }

    // create ifstream and ofstream objects.
    ifstream input_file(argv[1]);
    ofstream output_file_1(argv[2]), output_file_2(argv[3]);

    if (!input_file.is_open()) {
        cerr << "Cannot open input file." << endl;
        return -1;
    }

    if (!output_file_1.is_open()) {
        cerr << "Cannot open output file 1." << endl;
        return -1;
    }

    if (!output_file_2.is_open()) {
        cerr << "Cannot open output file 2." << endl;
        return -1;
    }

    // iostream iterators;
    istream_iterator<int> ifs_it(input_file), eof_it;
    ostream_iterator<int> ofs1_it(output_file_1, " "), ofs2_it(output_file_2, "
");

    vector<int> iv(ifs_it, eof_it);

    auto it = partition(iv.begin(), iv.end(), [](int i)->bool{
        return i%2;
    });

    copy(iv.begin(), it, ofs1_it);
    copy(it, iv.end(), ofs2_it);

    return 0;
}
```
> **[Correction]:** Fixed the second output file check from `if (!output_file_1.is_open())` to `if (!output_file_2.is_open())`, and updated `argv` to `argv[0]`.

**`input.txt`:**
```text
13 4 22 9 87 -5 102 0 77 44 23
-16 55 91 200 3 14 62 105 -7 42
15 8 99 1000 501 33 24 11 88
```

**`output_1.txt`:**
```text
13 11 33 9 87 -5 501 99 77 15 23 -7 55 91 105 3 
```

**`output_2.txt`:**
```text
14
62
200
-16
42
44
8
0
1000
102
22
24
4
88
```

---

## Ex 10.34
* **Exercise:** Use `reverse_iterator`s to print a `vector` in reverse order.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>

using std::cout; using std::endl;
using std::vector;
using std::ostream_iterator;
using std::copy;

int main() {
    vector<int> iv = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ostream_iterator<int> cout_it(cout, " ");

    copy(iv.crbegin(), iv.crend(), cout_it);
    cout << endl;

    return 0;
}
```

---

## Ex 10.35
* **Exercise:** Now print the elements in reverse order using ordinary iterators.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <iterator>
#include <algorithm>

using std::cout; using std::endl;
using std::vector;
using std::ostream_iterator;
using std::sort;

int main() {
    vector<int> iv = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    sort(iv.begin(), iv.end(), [](int i, int j) -> bool {
        return i > j;
    });

    for (auto i : iv) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}
```
> **[Note]:** The solution above sorts the `vector` in descending order and prints it forward; to print an unsorted `vector` in reverse using ordinary iterators without modifying it, start from `iv.end()` and decrement down to `iv.begin()`.

---

## Ex 10.36
* **Exercise:** Use `find` to find the last element in a `list` of `int`s with value `0`.
* **Solution:**

Pass `crbegin()` and `crend()` to the `find` algorithm:
```cpp
auto it = find(ilst.crbegin(), ilst.crend(), 0);
```

---

## Ex 10.37
* **Exercise:** Given a `vector` that has ten elements, copy the elements from positions 3 through 7 in reverse order to a `list`.
* **Solution:**

```cpp
#include <iostream>
#include <list>
#include <algorithm>

using std::cout; using std::endl;
using std::list;
using std::find;

int main() {
    list<int> ilst = {1, 3, 0, 0, 5, 4, 9, 0, 2, 0, 8, 14};

    auto it = find(ilst.crbegin(), ilst.crend(), 0);

    cout << *it << " " << *(++it) << endl;

    return 0;
}
```
> **[Note]:** The snippet above tests reverse-iterator advancement after `find` (from Ex 10.36); to copy positions 3 through 7 of a 10-element `vector` in reverse into a `list`, pass `ivec.crbegin() + 2` and `ivec.crbegin() + 7` (or `ivec.crend() - 3`) to `copy` or the `list` range constructor.

---

## Ex 10.38
* **Exercise:** List the five iterator categories and the operations that each supports.
* **Solution:**

### Single-pass iterators
* **Input iterator:** dereference (read), prefix/postfix increment, equality (`==`, `!=`), arrow (`->`)
* **Output iterator:** dereference (write), prefix/postfix increment

### Multi-pass iterators
* **Forward iterator:** dereference (read and write), prefix/postfix increment, equality (`==`, `!=`), arrow (`->`)
* **Bidirectional iterator:** dereference (read and write), prefix/postfix increment/decrement, equality (`==`, `!=`), arrow (`->`)
* **Random-access iterator:** dereference (read and write), prefix/postfix increment/decrement, random access (iterator arithmetic and relational comparisons `<`, `<=`, `>`, `>=`, subscript `[]`), equality (`==`, `!=`), arrow (`->`)

---

## Ex 10.39
* **Exercise:** What kind of iterator does a `list` have? What about a `vector`?
* **Solution:**

* `list`: bidirectional iterator
* `vector`: random-access iterator

---

## Ex 10.40
* **Exercise:** What kinds of iterators do you think `copy` requires? What about `reverse` or `unique`?
* **Solution:**

* **`copy` algorithm** (separate input sequence and output destination):
  * Input range: input iterator
  * Output destination: output iterator
* **`reverse` algorithm:**
  * Bidirectional iterator
* **`unique` algorithm:**
  * Forward iterator

---

## Ex 10.41
* **Exercise:** Based only on the algorithm and argument names, describe the operation that each of the following library algorithms performs:
  * `replace(beg, end, old_val, new_val);`
  * `replace_if(beg, end, pred, new_val);`
  * `replace_copy(beg, end, dest, old_val, new_val);`
  * `replace_copy_if(beg, end, dest, pred, new_val);`
* **Solution:**

* `replace(beg, end, old_val, new_val);` // Replaces every occurrence of `old_val` with `new_val` in the iterator range denoted by `beg` and `end`.
* `replace_if(beg, end, pred, new_val);` // Replaces every element for which `pred` evaluates to `true` with `new_val` in the iterator range denoted by `beg` and `end`.
* `replace_copy(beg, end, dest, old_val, new_val);` // Copies elements from the range `[beg, end)` to `dest`, replacing every occurrence of `old_val` with `new_val`.
* `replace_copy_if(beg, end, dest, pred, new_val);` // Copies elements from the range `[beg, end)` to `dest`, replacing every element for which `pred` evaluates to `true` with `new_val`.

---

## Ex 10.42
* **Exercise:** Reimplement the program that eliminated duplicate words that we wrote in Section 10.2.3 (p. 383) to use a `list` instead of a `vector`.
* **Solution:**

```cpp
void elimDups (list<string>& words) {
    words.sort();
    words.unique();
}
```
