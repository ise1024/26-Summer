# C++ Primer Chapter 8 Exercises

## Ex 8.1, Ex 8.2
* **Exercise:** Write a function that takes and returns an `istream&`. The function should read the stream until it hits end-of-file. The function should print what it reads to the standard output. Reset the stream so that it is valid before returning the stream. Test your function by calling it, passing `cin` as an argument.
* **Solution:**

```cpp
std::istream& read(std::istream& is) {
    std::string i;
    while(is >> i) {
        std::cout << i << std::endl;
    }
    is.clear();
    return is;
}
```

---

## Ex 8.3
* **Exercise:** What causes the following `while` loop to terminate?
  ```cpp
  while (cin >> i) /* ... */
  ```
* **Solution:**

`while(cin >> i) /*...*/` terminates when it reads an invalid value (setting `failbit`) or encounters end-of-file (`eofbit` and `failbit`).

---

## Ex 8.4
* **Exercise:** Write a function to open a file for input and read its contents into a `vector` of `string`s, storing each line as a separate element in the `vector`.
* **Solution:**

```cpp
vector<string>& read_file(string const& filename, vector<string>& svec) {
    ifstream input(filename);
    string hold;
    if (input.is_open()) {
        while(getline(input, hold)){
            svec.push_back(hold);
        }
    }
    else {
        std::cerr << "Error: Cannot open file - " << filename << std::endl;
    }
    return svec;
}
```

---

## Ex 8.5
* **Exercise:** Rewrite the previous program to store each word in a separate element.
* **Solution:**

```cpp
vector<string>& read_file(string const& filename, vector<string>& svec) {
    ifstream input(filename);
    string hold;
    if (input.is_open()) {
        while (input >> hold) {
            svec.push_back(hold);
        }
    }
    else {
        std::cerr << "Error: Cannot open file - " << filename << std::endl;
    }
    return svec;
}
```

---

## Ex 8.6
* **Exercise:** Rewrite the bookstore program from page 256 to read its transactions from a file. Pass the name of the file as an argument to `main` (Section 6.2.5, p. 218).
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <string>
#include "Sales_data.h"

using std::string;
using std::cout; using std::cin; using std::endl;
using std::ifstream;

int main(int argc, char* argv[]){
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << endl;
        return -1;
    }

    ifstream input(argv[1]);

    if (!input) {
        std::cerr << "Error: Cannot open file - " << string(argv[1]) << endl;
        return 0;
    }

    Sales_data total;

    if (read(input, total)) {
        Sales_data trans;

        while(read(input, trans)) {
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
> **[Correction]:** In the `argc < 2` check, changed `argv` to `argv[0]` to print the program name rather than a pointer address, and added `return -1;` so the program does not dereference `argv[1]` when no argument is supplied.

---

## Ex 8.7
* **Exercise:** Revise the bookstore program from the previous section to write its output to a file. Pass the name of that file as a second argument to `main`.
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <string>
#include "Sales_data.h"

using std::string;
using std::cout; using std::cin; using std::endl;
using std::ifstream; using std::ofstream;

int main(int argc, char* argv[]){
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
        return -1;
    }

    ifstream input(argv[1]);
    ofstream output(argv[2]);

    if (!input) {
        std::cerr << "Error: Cannot open file - " << string(argv[1]) << endl;
        return 0;
    }

    if (!output) {
        std::cerr << "Error: Cannot open file - " << string(argv[2]) << endl;
        return 0;
    }

    Sales_data total;

    if (read(input, total)) {
        Sales_data trans;

        while(read(input, trans)) {
            if (total.isbn() == trans.isbn()) {
                total.combine(trans);
            }
            else {
                print(output, total) << endl;
                total = trans;
            }
        }

        print(output, total) << endl;
    }
    else {
        std::cerr << "No data?!" << endl;
    }

    return 0;
}
```
> **[Correction]:** Added the `if (argc < 3)` guard before accessing `argv[1]` and `argv[2]`.

---

## Ex 8.8
* **Exercise:** Revise the program from the previous exercise to append its output to its given file. Run the program on the same output file at least twice to ensure that the data are preserved.
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <string>
#include "Sales_data.h"

using std::string;
using std::cout; using std::cin; using std::endl;
using std::ifstream; using std::ofstream;

int main(int argc, char* argv[]){
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << endl;
        return -1;
    }

    ifstream input(argv[1]);
    ofstream output(argv[2], ofstream::app);

    if (!input) {
        std::cerr << "Error: Cannot open file - " << string(argv[1]) << endl;
        return -1;
    }

    if (!output) {
        std::cerr << "Error: Cannot open file - " << string(argv[2]) << endl;
        return -1;
    }

    Sales_data total;

    if (read(input, total)) {
        Sales_data trans;

        while(read(input, trans)) {
            if (total.isbn() == trans.isbn()) {
                total.combine(trans);
            }
            else {
                print(output, total) << endl;
                total = trans;
            }
        }

        print(output, total) << endl;
    }
    else {
        std::cerr << "No data?!" << endl;
    }

    return 0;
}
```
> **[Correction]:** Added `return -1;` inside the `argc < 3` check and changed `argv` to `argv[0]`.

**Test Run:**

1. Initial input in `book_sales.txt`:
```text
978-0-321-71411-4 2 39.95
978-0-321-71411-4 3 39.95
978-0-201-70353-2 1 49.99
978-0-201-70353-2 4 49.99
978-1-59327-220-3 10 19.99
```

Output written to `report.txt`:
```text
978-0-321-71411-4 5 199.75 39.95
978-0-201-70353-2 5 249.95 49.99
978-1-59327-220-3 10 199.9 19.99
```

2. Updated `book_sales.txt`:
```text
978-1-59327-220-3 5 18.50
978-0-590-35340-3 1 15.99
978-0-590-35340-3 2 15.99
```

Appended output in `report.txt`:
```text
978-0-321-71411-4 5 199.75 39.95
978-0-201-70353-2 5 249.95 49.99
978-1-59327-220-3 10 199.9 19.99
978-1-59327-220-3 5 92.5 18.5
978-0-590-35340-3 3 47.97 15.99
```

---

## Ex 8.9
* **Exercise:** Use the function you wrote for the first exercise in Section 8.1.2 to print the contents of an `istringstream` object.
* **Solution:**

```cpp
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::istream& read(std::istream& is) {
    std::string i;
    while(is >> i) {
        std::cout << i << std::endl;
    }
    is.clear();
    return is;
}

int main() {
    std::istringstream istring("This is an istringstream object.");

    read(istring);

    return 0;
}
```

---

## Ex 8.10
* **Exercise:** Write a program to store each line from a file in a `vector<string>`. Now use an `istringstream` to read each element from the `vector` a word at a time.
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return -1;
    }

    std::ifstream input(argv[1]);

    if (!input) {
        std::cerr << "Error: Cannot read file." << std::endl;
        return -1;
    }

    std::vector<std::string> linevec;
    std::string hold;

    // store lines in linevec
    while(getline(input, hold)) {
        linevec.push_back(hold);
    }

    std::vector<std::string> wordvec;

    // store words in wordvec
    for (auto s : linevec) {
        std::istringstream istring(s);
        while(istring >> hold) {
            wordvec.push_back(hold);
        }
    }

    // print the results stored in wordvec
    for (auto s : wordvec) {
        std::cout << s << std::endl;
    }

    return 0;
}
```

---

## Ex 8.11
* **Exercise:** The program in this section defined its `istringstream` object inside the outer `while` loop. What changes would you need to make if `record` were defined outside that loop? Rewrite the program, moving the definition of `record` outside the `while`, and see whether you thought of all the changes that are needed.
* **Solution:**

```cpp
istringstream record; // Defined outside the outer while loop

// Inside the while loop (replacing "istringstream record(line);"):
record.str(line);
record.clear(); // Reset the error flags of record.
```

---

## Ex 8.12
* **Exercise:** Why didn't we use in-class initializers in `PersonInfo`?
* **Solution:**

To keep `PersonInfo` as an aggregate class (in C++11), allowing users to initialize and access its members directly. Moreover, `std::string` and `std::vector` have default constructors that automatically initialize them to an empty string and an empty vector even without in-class initializers.

---

## Ex 8.13
* **Exercise:** Rewrite the phone number program from this section to read from a named file rather than from `cin`.
* **Solution:**

```cpp
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using std::cout; using std::cin; using std::endl; using std::cerr;
using std::ifstream; using std::ofstream;
using std::istringstream; using std::ostringstream;
using std::vector; using std::string;

struct PersonInfo {
    string name;
    vector<string> phones;
};

int main(int argc, char* argv[]) {
    string line, word;
    vector<PersonInfo> people;

    if (argc < 3) {
        cerr << "Usage: " << *argv << " <input_file> <output_file>" << endl;
        return -1;
    }

    ifstream ifs(argv[1]);
    ofstream ofs(argv[2]);

    if (!ifs) {
        cerr << "Error: Cannot open file - " << string(argv[1]) << endl;
        return -1;
    }

    if (!ofs) {
        cerr << "Error: Cannot open file - " << string(argv[2]) << endl;
        return -1;
    }

    while (getline(ifs, line)) {
        PersonInfo info;
        istringstream record(line);
        record >> info.name;
        while (record >> word)
            info.phones.push_back(word);
        people.push_back(info);
    }

    for (auto const &entry : people) {
        ostringstream formatted, badNums;
        for (auto const &nums : entry.phones) {
            if (!valid(nums)) { // Assuming valid() is defined
                badNums << " " << nums;
            }
            else {
                formatted << " " << format(nums); // Assuming format() is defined
            }
        }
        if (badNums.str().empty()) {
            ofs << entry.name << " "
                << formatted.str() << endl;
        }
        else {
            cerr << "input error: " << entry.name
                 << " invalid number(s) " << badNums.str() << endl;
        }
    }
    
    return 0;
}
```

---

## Ex 8.14
* **Exercise:** Why did we declare `entry` and `nums` as `const auto &`?
* **Solution:**

Using a reference (`&`) avoids the high cost of copying large objects like `people` elements (`PersonInfo`) and `entry.phones` (`vector<string>`). Using `const` prevents accidental modification of the underlying data by triggering a compilation error if the programmer inadvertently attempts to alter their values.
