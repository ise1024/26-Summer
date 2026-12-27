# C++ Terms

## 1. Object & Memory Model

### `object`
An abstract entity that can be created, accessed, referenced, and destroyed. As a necessary condition, an object must possess several elements. If the following attributes cannot be determined at compile time, it is not an object and has no physical substance in memory:
* It has a memory size.
* It has a memory alignment requirement.
* It has a type.
* It has a value (representation in memory).
* It has a storage duration requirement (the way its representation in memory is managed, such as `static` or `thread_local`, must be determined).
* It has a lifetime (when the object is created and destroyed within a scope must be determined).

### `entity`
Refers to any unit that can be identified in code (e.g., values, objects, references, functions, enumerators, types, class members, templates, namespaces, etc.).

### `variable`
A named object or reference. In C++, variables must be declared before they are used.

### `Identify`
To uniquely point to or locate a specific object or resource in memory.

### `Identity`
The identity of an object or a function is the property that uniquely distinguishes it from all other entities in the program.

### `temporary object`
A temporary object is an unnamed object created by the compiler when it needs a place to store a result from evaluating an expression. The word *temporary* is an abbreviation for *temporary object*.

---

## 2. Expressions & Value Categories

### `expressions`
An expression is a sequence of operators and operands, that specifies a computation. Expression evaluation may produce a result (e.g. evaluation of `2 + 2` produces the result `4`), and may generate side-effects. Each C++ expression is characterized by two independent properties: **a type** and **a value category**.

### `value category`
A value is a representation in memory. Value category is a concept used to distinguish how a value is created and used within code.
Each C++ expression is characterized by two independent properties: a type and a value category. Each expression has some non-reference type, and each expression belongs to exactly one of the three primary value categories: `prvalue`, `xvalue`, and `lvalue`.
* a **`glvalue`** ("generalized" lvalue) is an expression whose evaluation determines the identity of an object or function;
* a **`prvalue`** ("pure" rvalue) is an expression whose evaluation:
  * computes the value of an operand of a built-in operator (such prvalue has no result object), or
  * initializes an object (such prvalue is said to have a result object).
  * The result object may be a variable, an object created by `new`-expression, (omitted).
* an **`xvalue`** (an "eXpiring" value) is a `glvalue` that denotes an object whose resources can be reused;
* an **`lvalue`** is a `glvalue` that is not an `xvalue`;
* an **`rvalue`** is a `prvalue` or an `xvalue`.

### `literal`
A value such as a number, a character, or a string of characters. The value cannot be changed. Literal characters are enclosed in single quotes, literal strings in double quotes. It is a representative `prvalue`. (However, a string literal is an exception and is an `lvalue`.)

> **Theoretical Supplement (Value Category of String Literals):** While numeric (`42`) or character (`'a'`) literals are indeed `prvalue`s, a string literal (`"hello"`) resides in static memory throughout program execution and its address can be taken, making it the only literal in C++ that is an **`lvalue`**.

### `overloaded operator expression`
An existing operator such as `+`, `-`, or `==` redefined to perform a new operation tailored to a user-defined data type.

### `constant expression`
Expression that can be evaluated at compile time. Even without using `constexpr`, a variable (expression) qualified with `const` and initialized with a literal can be evaluated at compile time, and is therefore a constant expression.

> **Theoretical Supplement (Conditions for a `const` Variable to Be a Constant Expression):** To become a constant expression using only `const` without `constexpr`, the variable must be of an **integral or enumeration type**. For example, `const double d = 3.14;` is not a compile-time constant expression, so `constexpr` must be used to treat floating-point numbers or other types as constant expressions.

### `constexpr`
A kind of type specifier. Variable that represents a constant expression. By default, it applies `const`, with the additional restriction that it can only be initialized with literals and other `constexpr` values.

> **Error Correction (Grammatical Classification of `constexpr`):** `constexpr` is not a type qualifier like `const`, but a **specifier**. For example, in `constexpr int x = 5;`, the actual type of `x` is not `constexpr int`, but `const int`.

---

## 3. Translation, Scope, Declarations & Definitions

### `translation`
A program is a sequence of instructions. To build a program, a process is required to gather multiple source files, map them into specific tokens, perform lexical analysis (lexing), compile, and link them. This entire process is collectively called translation. While there is no fixed rule on how to write source code, C++ is usually written separated into a declaration part and an implementation part.

### `translation unit`
A translation unit is a sequence of source code that appears when parsing a source code file. In other words, it is called a dependency tree, because organizing the code to define an object forms a branching tree-like structure:
* Scope
* Included (`#include`) source code files
* Modules (C++20)

### `scope`
One of the sub-translation units appearing inside the implementation of an object, serving as a context where identifiers and the stack are shared, or it may be an externally imported program. Users can use identifiers declared within a scope inside that scope, or in another scope derived from it:
* Global namespace
* Brace-enclosed block
* Namespace implementation
* Function implementation
* (omitted)

### `identifier`, `Name`
An identifier can be used to name objects, references, functions, enumerators, types, class members, namespaces, (omitted) and other entities. An identifier that names a variable, a function, or an enumerator can be used as an expression. The result of an expression consisting of just the identifier is the entity named by the identifier. The value category of the expression is `lvalue` if the identifier names a function, a variable, or a data member, and `prvalue` otherwise.

### `declaration`
Asserts the existence of a variable, function, or type defined elsewhere. Names (identifiers) may not be used until they are defined or declared.

### `declarator`
The part of a declaration that includes the name being defined and an optional type modifier.

### `definition`
Allocates storage for a variable of a specified type and optionally initializes the variable. Names (identifiers) may not be used until they are defined or declared.

### `preprocessor`
`[TODO]`

### `preprocessor variable`
`[TODO]`

---

## 4. Type System

### `type`
Objects, references, functions, including function template specializations, and expressions have a property called type, which both restricts the operations that are permitted for those entities and provides semantic meaning to the otherwise generic sequences of bits. A type restricts the permitted operations and defines the meaning of an entity.

### `type specifier`
A keyword that specifies the data type of a variable or function. It determines the kind and size of the data. Examples: `int`, `char`, `auto`, `decltype`

### `type qualifier`
A keyword that further restricts or modifies the nature of a data type. It restricts the mutability and access methods of the data. Examples: `const`, `volatile`, `restrict`, `_Atomic`.
Type qualifiers are part of the type itself. Adding a type qualifier modifies the base type to produce a distinct, qualified version of that type. For example, `int` and `const int` are legally treated as two different types by the compiler, belonging to the same type category but possessing different semantic constraints.

### `const`
Type qualifier used to define objects that may not be changed. `const` objects must be initialized, because there is no way to give them a value after they are defined. A const pointer is a pointer that is const (top-level const). A const reference is a colloquial synonym for reference to const (low-level const).

### `type modifier`
Part of a declarator (`*` or `&`).

### `type alias`
Syntax for giving a new name to a data type. The methods are `typedef` and alias declaration (`using`).

### `type checking`
Term used to describe the process by which the compiler verifies that the way objects of a given type are used is consistent with the definition of that type.

### `integral type`
`int`, `unsigned`, `char`, `unsigned char`, `bool`, etc., along with their cv-qualified versions.

### `floating-point type`
`float`, `double`, `long double` and their cv-qualified versions.

### `base type`
Type specifier, possibly qualified by `const`, that precedes the declarators in a declaration. The base type provides the common type on which the declarators in a declaration can build.

### `compound type`
A type that is defined in terms of another type (e.g., pointers, references, arrays, etc.).

### `Static type`, `Type of the expression`
The type determined by the compiler by inspecting the source code (compile time).
The type of an expression that results from the compile-time analysis of the program is known as the static type of the expression. The static type does not change while the program is executing.

### `Dynamic type`
The type of an object determined at runtime. What the object's representation in memory signifies.
If some glvalue expression refers to a polymorphic object, the type of its most derived object is known as the dynamic type. For prvalue expressions, the dynamic type is always the same as the static type.

---

## 5. Pointers & References

### `pointer`
An object that can hold the address of an object, the address one past the object, or zero (`nullptr`).

### `pointer to const`
Pointer that can hold the address of a `const` object. A pointer to const may not be used to change the value of the object to which it points. (low-level const)

### `const pointer`
A const pointer is a pointer that is top-level const.

### `reference`
An alias for another object. All references can be considered top-level `const`. `const reference` $\Leftrightarrow$ `reference to const` $\Leftrightarrow$ a reference that is low-level `const`.

### `& operator`
Address-of operator. Yields the address of the object to which it is applied.

### `* operator`
Dereference operator. Dereferencing a pointer returns the object to which the pointer points. Assigning to the result of a dereference assigns a new value to the underlying object.

---

## 6. Initialization

### `initializer`
`[TODO]`

### `default initialization`
How objects are initialized when no explicit initializer is given. How class type objects are initialized is controlled by the class. Objects of built-in type defined at global scope are initialized to `0`; those defined at local scope are uninitialized and have undefined values (garbage values). Standard objects automatically invoke their constructor upon default initialization to assemble the object. `std::string` is initialized to an empty string.

### `value initialization`
An initialization rule triggered under specific conditions. When defining an `array` or `vector`, the size of an `array` may be larger than the number of specified initializers, and for a `vector`, only the size may be specified without values (since `vector` is a standard object, its constructor initializes values according to rules); in such cases, value initialization occurs. For an `array`, the remaining slots are value-initialized. If it is a built-in type, it is initialized to `0`, and if it is a class type, it is default-initialized.

### `copy initialization`
Initialization using the `=` operator. It instructs the compiler to copy the initializer (value) on the right side of `=` into the object being created. Copy initialization can be performed by creating a temporary object: `string s8 = string(10, 'c');`

### `direct initialization`
Initialization using parentheses without `=`. If two or more initializers are required to initialize a variable, direct initialization must be used.

### `list initialization`
Initialization using curly braces. Basic variables, arrays, structs, and class containers can all be initialized with `{}`, providing a consistent syntax, and it is safe because it triggers a compile error upon narrowing conversions. It also prevents the compiler from misinterpreting empty parentheses `()` as a function declaration.

---

## 7. Containers, Arrays & Strings

### `subscript` (`index`)
Acts as a subscript when dealing with a container object. You can think of it as an index of a sequence or a set.

### `iterator`
More similar to a pointer than a subscript (index). Within a container, it points not to the element itself, but to the position of the element.

### `string` (`std::string`)
A class provided by the standard library. An array having `char` values as elements. Because it is a standard object, it is automatically initialized to an empty string even if not explicitly initialized upon definition.

### `vector` (`std::vector`)
A class provided by the standard library. An array having arbitrary objects as elements. Because it is a standard object, it is automatically and neatly initialized according to rules even if not initialized upon definition (if no size is given, an empty vector; if a size is given, elements follow default initialization if class type, or value initialization if built-in type).

### `array`
* It is a built-in type. It can hold arbitrary objects as elements. The size of the array is part of its type and is fixed at compile time.
* The type of an `array` is a compound type consisting of `base type` + `[array size]`.
* When defining an array with a built-in type as its base type inside a function without initialization, its elements will hold garbage values.
* In this case, there is a way to initialize elements to `0` using the assignment operator and curly braces: `int arr[10] = {};`
* A `char` array can specifically be initialized with a string literal. Unlike `std::string`, even the null character, which is the last element of the string literal, is copied into the array.
* An `array` cannot be copy-initialized with another `array`, nor is assignment possible. Some compiler extensions support array assignment.

### `std::array`
The standard library version of an array. It can be considered almost strictly superior, so use this.

### `null character` (`\0`)
An invisible `char` value that does not appear to exist at the end of a string literal. Aside from being invisible in a string literal, it is an ordinary `char` value. Naturally, a `char` type cannot be empty (that wouldn't make sense).

> **Error Correction (Actual Existence of `\0`):** When the compiler stores a string literal (`"abc"`) in memory as a `const char[4]` array, it **actually includes the `\0` character at the end**. It is simply not written visibly inside the quotation marks in the source code, yet it is an element that genuinely exists in memory.

---

## 8. OOP & Polymorphism

### `member`
`[TODO]`

### `Polymorphism`
`[TODO]`
