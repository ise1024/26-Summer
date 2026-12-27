# C++ Primer Chapter 11 Exercises

## Study Notes: Mathematical Foundations of `map` and `set`

* Computer science is fundamentally constructive. In mathematics, merely proving that an object exists can be a sufficient conclusion (a non-constructive proof). In engineering, however, we have a practical need to actually locate and construct the object we are looking for.
* In mathematics, the domain of a mapping (function) does not need to be an ordered set. However, in C++, an ordered `map` requires a **strict weak ordering** on its key type so that keys can be found quickly via a binary search tree. Even if a key exists in a `map`, taking an eternity to find it would be meaningless in engineering.
* While mappings (functions) and sets might seem like different concepts at first, both `map` and `set` are fundamentally containers—and mathematically, a mapping is simply a set satisfying a specific condition:
  1. Given two sets $X$ and $Y$, the collection of all possible ordered pairs $(x, y)$ is the Cartesian product $X \times Y$.
  2. A subset of $X \times Y$ is called a **relation**.
  3. Among relations, one satisfying the property that each $x \in X$ maps to a unique $y \in Y$ is called a **mapping (map)**.
  That is, a mapping is a subset of the Cartesian product $X \times Y$ satisfying a specific uniqueness condition.
* C++'s `std::map` reflects this essence directly in its design: it is a container whose elements are `std::pair<const Key, Value>`.
* The difference between `map<K, V>` and `set<pair<K, V>>` is that `map` orders elements solely by `K`, whereas `set` compares both `K` and `V`.

---

## Ex 11.1
* **Exercise:** Describe the differences between a `map` and a `vector`.
* **Solution:**

From a mathematical perspective, a `vector` is a function whose domain is the set of natural numbers $\mathbb{N}$ (indices) and whose codomain is the element type—that is, a sequence. A `map` is a function whose domain is a countable set of keys (`key_type`) and whose codomain is `mapped_type`. Because a sequence is a special kind of function, a `vector` can be simulated using a `map`; however, the converse is only possible when an ordering is imposed on the keys.

More specifically, because an ordered `map` uses a binary search tree to locate keys rapidly, its key type must define a **strict weak ordering**. The true difference between `vector` and an ordered `map` lies in whether a **metric (distance)** is defined on the domain:
* A `vector`'s index domain is the natural numbers, which has not only an ordering but also a notion of distance—allowing arithmetic addition and subtraction (`+`, `-`) on indices and iterators to jump directly to any element in $O(1)$ time (random access).
* A `map` supports ordering comparisons between keys, but distance between keys is not defined. Even with a balanced binary search tree, looking up a key takes $O(\log N)$ time.

---

## Ex 11.2
* **Exercise:** Give an example of when each of `list`, `vector`, `deque`, `map`, and `set` might be most useful.
* **Solution:**

* **`list`:** When inserting and removing elements in the middle of the container occurs frequently.
* **`vector`:** As the default general-purpose sequential container.
* **`deque`:** When you want `vector`-like random access but also need efficient `push_front` / `pop_front` operations.
* **`map`:** When you want to associate values with keys of a type that supports strict weak ordering (e.g., `std::string`) for fast key-value lookup. *(Note: a type like `Sales_data` cannot serve as a key unless a strict weak ordering comparator is provided.)*
* **`set`:** When you need a container specialized for testing membership (checking whether a unique element is present, with no duplicates allowed).

---

## Ex 11.3
* **Exercise:** Write your own version of the word-counting program.
* **Solution:**
[TODO]

---

## Ex 11.4
* **Exercise:** Extend your program to ignore case and punctuation. For example, `"example."`, `"example,"`, and `"Example"` should all increment the same counter.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <map>

using std::cout; using std::cin; using std::endl;
using std::vector; using std::string;
using std::isupper; using std::tolower;
using std::map;

int main() {
    vector<string> words;
    string input;
    
    while (cin >> input) {
        words.push_back(input);
    }

    string alphabets = {"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"};

    for (auto& s : words) {
        string::size_type pos = 0;
        while ((pos = s.find_first_not_of(alphabets, pos)) != string::npos) {
            s.erase(pos, 1);
        }
        for (auto& c : s) {
            if (isupper(c)) {
                c = tolower(c);
            }
        }
    }

    map<string, size_t> word_count;
    for (auto const& s : words) {
        ++word_count[s];
    }

    for (auto const& w : word_count) {
        cout << w.first << " occurs " << w.second << " times " << endl;
    }

    return 0;
}
```

---

## Ex 11.5
* **Exercise:** Explain the difference between a `map` and a `set`. When might you use one or the other?
* **Solution:**

A `map` stores key-value pairs (`pair<const Key, Value>`) to associate values with keys, whereas a `set` stores only keys (`Key`) to maintain a collection of unique elements for membership testing. Use a `map` when each key has an associated mapped value; use a `set` when you only care whether a key is present.

---

## Ex 11.6
* **Exercise:** Explain the difference between a `set` and a `list`. When might you use one or the other?
* **Solution:**

Unlike a `list` (which is a sequential container that preserves insertion order and allows duplicate elements), an ordered `set` is an associative container that stores unique elements sorted by key and does not allow duplicates. Use a `list` when element order and duplicates matter or frequent splicing/mid-sequence insertions occur; use a `set` when fast lookup and uniqueness are required.

---

## Ex 11.7
* **Exercise:** Define a `map` for which the key is the family's last name and the value is a `vector` of the children's names. Write code to add new families and to add new children to an existing family.
* **Solution:**

```cpp
#include <iostream>
#include <sstream>
#include <vector>   
#include <string>
#include <map>

using std::cout; using std::cin;
using std::istringstream;
using std::vector; using std::string;
using std::map;

int main() {
    map<string, vector<string>> family_children;
    string line;
    istringstream iss;

    while(getline(cin, line)) {
        iss.str(line);
        iss.clear();

        string family_name;
        string first_name;

        if (iss >> family_name >> first_name){
            family_children[family_name].push_back(first_name);
        }
    }

    return 0;
}
```

---

## Ex 11.8
* **Exercise:** Write a program that stores the excluded words in a `vector` instead of in a `set`. What are the advantages to using a `set`?
* **Solution:**
[TODO]

---

## Ex 11.9
* **Exercise:** Define a `map` that associates words with a `list` of line numbers on which the word might occur.
* **Solution:**

Using `std::set<unsigned>` instead of `std::list<unsigned>` automatically avoids duplicate line numbers if a word appears multiple times on the same line:

```cpp
#include <iostream>
#include <sstream>
#include <string>
#include <set>
#include <map>

using std::cout; using std::cin; using std::endl;
using std::istringstream;
using std::string; using std::set; using std::map;

int main() {
    string line;
    string word;
    istringstream iss;
    unsigned line_count = 0;
    map<string, set<unsigned>> find_line;

    while(getline(cin, line)) {
        ++line_count;
        iss.str(line);
        iss.clear();
        while (iss >> word) {
            find_line[word].insert(line_count);
        }
    }

    return 0;
}
```

---

## Ex 11.10
* **Exercise:** Could we define a `map` from `vector<int>::iterator` to `int`? What about from `list<int>::iterator` to `int`? In each case, if not, why not?
* **Solution:**

* `vector<int>::iterator` supports the `<` relational operator (defining a strict weak ordering over elements in the same `vector`), so it **can** be used as a `map` key.
* `list<int>::iterator` **cannot** be used as a `map` key because `<` is not defined for list iterators. Even if one tried to define `x < y` as "incrementing `x` reaches `y`", `list` nodes only link to adjacent nodes; defining `<` only for adjacent elements would satisfy irreflexivity and asymmetry, but would violate **transitivity**, failing the requirements of a strict weak ordering.

---

## Ex 11.11
* **Exercise:** Redefine `bookstore` without using `decltype`.
* **Solution:**

Replace `decltype(compareIsbn)*` with the function pointer type `bool (*)(const Sales_data&, const Sales_data&)` (or function type `bool (const Sales_data&, const Sales_data&)` in template argument position):

```cpp
multiset<Sales_data, bool (*)(const Sales_data&, const Sales_data&)> bookstore(compareIsbn);
```

---

## Ex 11.12
* **Exercise:** Write a program to read a sequence of `string`s and `int`s, storing each into a `pair`. Store the `pair`s in a `vector`.
* **Solution:**

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <utility>

using std::cout; using std::cin; using std::endl;
using std::vector; using std::string;
using std::pair;

int main () {
    vector<pair<string, int>> sipv;
    string is;
    int ii;
    while (cin >> is >> ii) {
        sipv.push_back({is, ii});
    }

    for (auto p : sipv) {
        cout << p.first << " " << p.second << endl;
    }

    return 0;
}
```

**Terminal Output:**
```text
./primer_ex1112
apple 1 berry 2 pear 3 orange 4 lemon 5 melon 6
apple 1
berry 2
pear 3
orange 4
lemon 5
melon 6
```

---

## Ex 11.13
* **Exercise:** There are at least three ways to create the `pair`s in the program for the previous exercise. Write three versions of that program, creating the `pair`s in each way. Explain which form you think is easiest to write and understand, and why.
* **Solution:**

Using list initialization (`{is, ii}`) is the most convenient and readable way to create a `pair` (compared to `std::make_pair(is, ii)` or `pair<string, int>(is, ii)`).

---

## Ex 11.14
* **Exercise:** Extend the `map` of children to their family name that you wrote for the exercises in Section 11.2.1 (p. 424) by having the `vector` store a `pair` that holds a child's name and birthday.
* **Solution:**

```cpp
#include <iostream>
#include <sstream>
#include <vector>   
#include <string>
#include <map>
#include <utility>

using std::cout; using std::cin;
using std::istringstream;
using std::vector; using std::string;
using std::map;
using std::pair;

int main() {
    map<string, vector<pair<string, unsigned>>> family_children;
    string line;
    istringstream iss;

    while(getline(cin, line)) {
        iss.str(line);
        iss.clear();

        string family_name;
        string first_name;
        unsigned birthday;

        if (iss >> family_name >> first_name >> birthday){
            family_children[family_name].push_back({first_name, birthday});
        }
    }

    return 0;
}
```

---

## Ex 11.15
* **Exercise:** What are the `mapped_type`, `key_type`, and `value_type` of a `map` from `int` to `vector<int>`?
* **Solution:**

* `mapped_type`: `vector<int>`
* `key_type`: `int`
* `value_type`: `pair<const int, vector<int>>`

---

## Ex 11.16
* **Exercise:** Using a `map` iterator write an expression that assigns a value to an element.
* **Solution:**

```cpp
map<Key, Value>::iterator map_it = some_map.begin();
map_it->second = new_val;
```

---

## Ex 11.17
* **Exercise:** Assuming `c` is a `multiset` of `string`s and `v` is a `vector` of `string`s, explain the following calls. Indicate whether each call is legal:
  * `(a) copy(v.begin(), v.end(), inserter(c, c.end()));`
  * `(b) copy(v.begin(), v.end(), back_inserter(c));`
  * `(c) copy(c.begin(), c.end(), inserter(v, v.end()));`
  * `(d) copy(c.begin(), c.end(), back_inserter(v));`
* **Solution:**

* `(a) copy(v.begin(), v.end(), inserter(c, c.end()));` // Legal.
* `(b) copy(v.begin(), v.end(), back_inserter(c));` // Illegal. `multiset` does not support `push_back`.
* `(c) copy(c.begin(), c.end(), inserter(v, v.end()));` // Legal.
* `(d) copy(c.begin(), c.end(), back_inserter(v));` // Legal.

---

## Ex 11.18
* **Exercise:** Write the type of `map_it` from the loop on page 430 without using `auto` or `decltype`.
* **Solution:**

```cpp
map<string, size_t>::const_iterator map_it = word_count.cbegin(); // Note that it is a const_iterator.
```
> **[Correction]:** Added parentheses `()` to `word_count.cbegin()`.

---

## Ex 11.19
* **Exercise:** Define a variable that you initialize by calling `begin()` on the `multiset` named `bookstore` from Section 11.2.2 (p. 425). Write the variable's type without using `auto` or `decltype`.
* **Solution:**

```cpp
multiset<Sales_data, bool(*)(const Sales_data&, const Sales_data&)>::iterator mset_it = bookstore.begin();
// For set/multiset, iterator and const_iterator both behave as constant iterators (keys cannot be modified).
```

---

## Ex 11.20
* **Exercise:** Rewrite the word-counting program from Section 11.1 (p. 421) to use `insert` instead of subscripting. Which program do you think is easier to write and read? Explain your reasoning.
* **Solution:**

Both approaches work well, though subscripting (`++word_count[word]`) is easier to write and read because expressions like `++((ret.first)->second)` are less immediately obvious, and subscripting by key is one of `map`'s signature idioms.

```cpp
#include <iostream>
#include <string>
#include <map>

using std::cout; using std::cin;
using std::string;
using std::map;

int main() {
    map<string, size_t> word_count;
    string word;
    
    while (cin >> word){
        auto ret = word_count.insert({word, 1});
        if (!ret.second) {
            ++((ret.first)->second);
        }
    }

    return 0;
}
```

---

## Ex 11.21
* **Exercise:** Assuming `word_count` is a `map` from `string` to `size_t` and `word` is a `string`, explain the following loop:
  ```cpp
  while (cin >> word)
      ++word_count.insert({word, 0}).first->second;
  ```
* **Solution:**

This is equivalent to:
```cpp
while (cin >> word)
    ++word_count[word];
```
Internally, if `word` is not yet in the `map`, `insert({word, 0})` inserts `{word, 0}` and returns a `pair` whose `.first` iterator points to the element; if `word` already exists, `insert` does nothing and still returns an iterator to the existing element. In both cases, `.first->second` accesses the count and increments it.

---

## Ex 11.22
* **Exercise:** Given a `map<string, vector<int>>`, write the types used as an argument and as the return value for the version of `insert` that inserts one element.
* **Solution:**

* **Argument type:** `pair<string const, vector<int>>` (or `map<string, vector<int>>::value_type`)
* **Return type:** `pair<map<string, vector<int>>::iterator, bool>`

---

## Ex 11.23
* **Exercise:** Rewrite the `map` that stored `vector`s of children's names with a key that is the family last name for the exercises in Section 11.2.1 (p. 424) to use a `multimap`.
* **Solution:**

Unlike a `map` (a single-valued function), a `multimap<string, string>` associates multiple values with the same key:

```cpp
#include <iostream>
#include <sstream>
#include <vector>   
#include <string>
#include <map>

using std::cout; using std::cin;
using std::istringstream;
using std::vector; using std::string;
using std::multimap;

int main() {
    multimap<string, string> family_children;
    string line;
    istringstream iss;

    while(getline(cin, line)) {
        iss.str(line);
        iss.clear();

        string family_name;
        string first_name;

        if (iss >> family_name >> first_name){
            family_children.insert({family_name, first_name});
        }
    }

    return 0;
}
```

---

## Ex 11.24
* **Exercise:** What does the following program do?
  ```cpp
  map<int, int> m;
  m[0] = 1;
  ```
* **Solution:**

`map<int, int> m;` defines an empty `map` from `int` to `int` (default-initialized). `m[0] = 1;` inserts the key `0` with value-initialized `0` and then assigns `1` to its mapped value (effectively inserting `{0, 1}`).

---

## Ex 11.25
* **Exercise:** Contrast the following program with the one in the previous exercise:
  ```cpp
  vector<int> v;
  v[0] = 1;
  ```
* **Solution:**

Subscripting an empty `vector` (`v[0]`) is undefined behavior (out-of-bounds access), because `vector::operator[]` does not insert new elements when an index does not exist.

---

## Ex 11.26
* **Exercise:** What type can be used to subscript a `map`? What type does the subscript operator return? Give a concrete example—that is, define a `map` and then write the types that can be used to subscript the `map` and the type that would be returned from the subscript operator.
* **Solution:**

```cpp
map<string, size_t> word_count;
```

`word_count` can be subscripted with `map<string, size_t>::key_type` (`std::string`, or any type implicitly convertible to `std::string`, such as `const char*`), and the subscript operator returns `map<string, size_t>::mapped_type&` (`size_t&`).

---

## Ex 11.27
* **Exercise:** What kinds of problems would you use `count` to solve? When might you use `find` instead?
* **Solution:**

* Use **`find`** when you only want to check whether a key exists in a `map` or `set` (or retrieve an iterator to the first matching element without counting duplicates).
* Use **`count`** on a `multimap` or `multiset` when you need to find out how many elements match a given key.

---

## Ex 11.28
* **Exercise:** Define and initialize a variable to hold the result of calling `find` on a `map` from `string` to `vector<int>`.
* **Solution:**

```cpp
map<string, vector<int>>::iterator it = some_map.find(some_key);
```

---

## Ex 11.29
* **Exercise:** What do `upper_bound`, `lower_bound`, and `equal_range` return when you pass them a key that is not in the container?
* **Solution:**

`lower_bound` and `upper_bound` both return the same iterator, pointing to the position where the searched key could be inserted while preserving the container's ordering. `equal_range` returns a `pair<iterator, iterator>` in which both iterators are equal to that same insertion point.

---

## Ex 11.30
* **Exercise:** Explain the meaning of the operand `pos.first->second` used in the output expression of the final program in this section.
* **Solution:**

* `pos.first` accesses the first iterator of the `pair` returned by `equal_range` (which, before being incremented, equals the iterator returned by `lower_bound`).
* `(pos.first)->second` dereferences that iterator to obtain the `pair<const Key, Value>` element and accesses its `.second` member (`mapped_type`, i.e., the value associated with the key).

---

## Ex 11.31
* **Exercise:** Write a program that defines a `multimap` of authors and their works. Use `find` to find an element in the `multimap` and `erase` that element. Be sure your program works correctly if the element you look for is not in the `map`.
* **Solution:**

```cpp
#include <iostream>
#include <sstream>
#include <vector>   
#include <string>
#include <map>

using std::cout; using std::cin; using std::endl;
using std::istringstream;
using std::vector; using std::string;
using std::multimap;

int main(){
    multimap<string, string> author_work = {
        {"Murakami Haruki", "Norwegian Wood"}, {"Murakami Haruki", "Kafka on the Shore"},
        {"Natsume Soseki", "I am a Cat"}, {"Natsume Soseki", "Bocchan"}, {"Natsume Soseki", "Kokoro"},
        {"Miyazawa Kenji", "Night on the Galactic Railroad"}, {"Miyazawa Kenji", "Matasaburo of the Wind"}
    };

    auto count = author_work.count("Miyazawa Kenji");

    if (count != 0) {
        cout << "Miyazawa Kenji: " << count << " works found." << endl;
        author_work.erase("Miyazawa Kenji");
    }
    else {
        cout << "Miyazawa Kenji: No works found." << endl;
    }

    return 0;
}
```
> **[Note]:** Passing a key directly to `author_work.erase("Miyazawa Kenji")` removes all entries for that author; to erase only a single matching entry using `find`, locate `auto it = author_work.find("Miyazawa Kenji");` and if `it != author_work.end()`, call `author_work.erase(it);`.

---

## Ex 11.32
* **Exercise:** Using the `multimap` from the previous exercise, write a program to print the list of authors and their works alphabetically.
* **Solution:**

```cpp
#include <iostream>
#include <vector>   
#include <string>
#include <map>
#include <utility>
#include <algorithm>

using std::cout; using std::cin; using std::endl;
using std::vector; using std::string;
using std::multimap; using std::pair;
using std::sort;

int main(){
    multimap<string, string> author_work = {
        {"Murakami Haruki", "Norwegian Wood"}, {"Murakami Haruki", "Kafka on the Shore"},
        {"Natsume Soseki", "I am a Cat"}, {"Natsume Soseki", "Bocchan"}, {"Natsume Soseki", "Kokoro"},
        {"Miyazawa Kenji", "Night on the Galactic Railroad"}, {"Miyazawa Kenji", "Matasaburo of the Wind"}
    };

    vector<pair<string, string>> author_work_v(author_work.begin(), author_work.end());

    sort(author_work_v.begin(), author_work_v.end(),
    [](pair<string, string> const& it_1, pair<string, string> const& it_2)->bool{
        if (it_1.first == it_2.first) {
            return it_1.second < it_2.second;
        }
        else {
            return it_1.first < it_2.first;
        }
    });

    for (auto p : author_work_v) {
        cout << p.first << "	< " << p.second << " >" << '
';
    }
    cout << endl;

    return 0;
}
```

---

## Ex 11.33
* **Exercise:** Implement your own version of the word-transformation program.
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <stdexcept>

using std::cout; using std::endl; using std::cerr;
using std::istringstream; using std::ifstream;
using std::vector; using std::string;
using std::map;
using std::runtime_error;

int word_transform (ifstream& map_file, ifstream& input_file) {
    vector<string> input_v;
    input_v.reserve(1024);
    istringstream iss;
    for (string line; getline(input_file, line);) {
        iss.str(line);
        iss.clear();
        for (string s; iss >> s;) {
            input_v.push_back(s);
        }
        input_v.push_back("
");
    }

    for (auto s : input_v) {
        if (s != "
") {
            cout << s << " ";
        }
        else {
            cout << s;
        }
    }
    cout << endl;

    map<string, string> rule;

    try {
        for (string key, line; map_file >> key && getline(map_file, line);) {
            if (line.size() > 1) {
                rule[key] = line.substr(1);
            }
            else {
                throw runtime_error("no rule for " + key);
            }
        }     
    }
    catch (const runtime_error& err) {
        cerr << "Error: " << err.what() << endl;
        return -1;
    }

    for (auto s : input_v) {
        if (s != "
") {
            if (rule.find(s) != rule.end()) { // important: check whether s (key) is present in rule.
                cout << rule[s] << " ";
            }
            else {
                cout << s << " ";
            }            
        }
        else {
            cout << s;
        }
    }

    return 0;
}

int main (int argc, char* argv[]) {
    if (argc < 3) {
        cerr << "Error. Usage: " << argv[0] << " <rules.txt> <input.txt>" << endl;
        return -1;
    }

    ifstream map_file(argv[1]);
    ifstream input_file(argv[2]);

    if (!map_file.is_open()){
        cerr << "Error. Cannot open rules file." << endl;
        return -1;
    }

    if (!input_file.is_open()){
        cerr << "Error. Cannot open input file." << endl;
        return -1;
    }

    if (word_transform(map_file, input_file) != 0) {
        return -1;
    }

    return 0;
}
```

---

## Ex 11.34
* **Exercise:** What would happen if we used the subscript operator instead of `find` in the `transform` function?
* **Solution:**

If the key `s` is not in the `map`, `m[s]` attempts to insert `{s, ""}` into the `map`. Because the `map` parameter is passed as `const map<string, string>&`, using the subscript operator results in a compilation error (and if it were non-`const`, it would pollute the transformation dictionary with empty entries for every untransformed word).

---

## Ex 11.35
* **Exercise:** In `buildMap`, what effect, if any, would there be from rewriting `trans_map[key] = value.substr(1);` as `trans_map.insert({key, value.substr(1)});`?
* **Solution:**

When duplicate keys appear in the rules file, the subscript version (`trans_map[key] = ...`) overwrites the value so the **last** occurrence wins, whereas `insert` ignores subsequent duplicates so the **first** occurrence is kept.

---

## Ex 11.36
* **Exercise:** Our program does no checking on the validity of either input file. In particular, it assumes that the rules in the transformation file are all sensible. What would happen if a line in that file has a key, one space, and then the end of the line?
* **Solution:**

If a line in the rules file consists of a key, a single space, and then the end of the line, `line.size()` is `1` (not `> 1`), so `else throw runtime_error("no rule for " + key);` is executed and a `runtime_error` is thrown. (Only if there are two or more trailing spaces after the key would `line.substr(1)` yield a non-empty string of spaces.)
> **[Correction]:** Corrected the branch condition analysis: `getline(map_file, line)` after `map_file >> key` reads the single space into `line`, giving `line.size() == 1`. Since the check is `if (line.size() > 1)`, a line with a key and one space enters the `else` branch and throws `runtime_error`.

---

## Ex 11.37
* **Exercise:** What are the advantages of an unordered container as compared to the ordered version of that container? What are the advantages of the ordered version?
* **Solution:**

In an unordered container, finding a key takes $O(1)$ average time excluding hash computation (assuming no hash collisions). For fixed-size primitive types like `int` or `double` (4 or 8 bytes), hash computation is $O(1)$; for variable-length types like `std::string`, hash computation is proportional to the string length $L$, i.e., $O(L)$.

Comparing search time complexity for `std::string` (where $N$ is the number of elements and $L$ is the string length):

* **Unordered container:**
  $$	ext{Search time} = (	ext{Hash computation}) + (	ext{Bucket chain length}) 	imes (	ext{Comparison}) = O(L) + O(1) 	imes O(L) = O(L)$$
  *(assuming negligible hash collisions)*
* **Ordered container:**
  $$	ext{Search time} = (	ext{BST path length}) 	imes (	ext{Comparison}) = O(\log N) 	imes O(L) = O(L \log N)$$

In general, unordered containers have faster average lookup, though for datasets with very long keys that differ near their prefixes, tree comparisons can terminate early.

**Advantages of ordered containers:**
* **Predictable performance:** Worst-case operations remain consistently $O(\log N)$ without degradation from hash collisions or expensive rehash spikes when the bucket array grows.
* **Sorted iteration and range queries:** Elements are automatically maintained in sorted key order, allowing ordered traversal via iterators and efficient range queries (`lower_bound`, `upper_bound`, `equal_range`).

---

## Ex 11.38
* **Exercise:** Rewrite the word-counting (Section 11.1, p. 421) and word-transformation (Section 11.3.6, p. 440) programs to use an `unordered_map`.
* **Solution:**

Because the standard library provides a built-in `std::hash<std::string>` specialization, the word-transformation program works without any structural changes simply by replacing `map<string, string>` with `unordered_map<string, string>` (and including `<unordered_map>`).
