# C++ Pointers and Type System: A Set-Theoretic and Type-Theoretic Interpretation

> This document is a study note in which I reinterpreted C++ pointers and the type system from the perspectives of set theory and type theory in the summer of 2026. Annotations have been added in between to supplement theoretical rigor. (Last modified: December 28, 2026)

---

## 1. Pointer Reference and the Set Membership ($\in$) Relation

Pointer reference is a membership ($\in$) relation.
Let us define a pointer as a "singleton set containing the target it points to as its element."

| Rank (Dimension) | Pointer Definition | Set Representation |
| :---: | :--- | :--- |
| 0 | `int i = 1;` | $i$ |
| 1 | `int *p1 = &i;` | $p_1 = \{i\}$ |
| 2 | `int **p2 = &p1;` | $p_2 = \{p_1\} = \{\{i\}\}$ |
| 3 | `int ***p3 = &p2;` | $p_3 = \{p_2\} = \{\{\{i\}\}\}$ |

* **Note:** Pointer reference is a membership ($\in$) relation, not a subset ($\subset$) relation.
  * Is `p1` an element of `p2`? **(True)**
  * Is `p1` a subset of `p2`? **(False)**

Normally, a pointer cannot point to itself, but if a pointer points to itself, a cyclic structure occurs. Such a pointer returns the same memory address even after repeated referencing/dereferencing $n$ times. Mathematically, this corresponds to the concept of a fixed point, and one can say that a fixed point exists in memory. This causes memory leaks (in reference-counting environments such as smart pointers).

### What If a Pointer Could Point to Multiple Objects?
Assuming a pointer can point to multiple objects, it is equivalent to a general set. I will call this a **multi-referent pointer**.

* **Regular pointer:** $p = \{\text{0x1000}\}$
* **Multi-referent pointer:** $p = \{\text{0x1000}, \text{0x1004}, \text{0x1008}\}$

The fact that a multi-referent pointer $p$ points to itself means $p \in p$ in set-theoretic terms, which triggers Russell's paradox.

> **Error Correction:** Russell's paradox is a contradiction that arises when constructing *"the set of all sets that do not contain themselves as elements ($R = \{x \mid x \notin x\}$)."* Simply having a pointer (set) contain itself as an element ($p \in p$) is not Russell's paradox itself, but rather corresponds to a **violation of the Axiom of Regularity (a non-well-founded set)** in modern axiomatic set theory (ZFC).

Modern mathematics prohibits self-reference such as $A \in A$ by introducing the Axiom of Regularity and the concept of set rank. If we were to actually implement multi-referent pointers when creating a new programming language, we would have to prohibit such pointers from referencing themselves at the compiler level. Additionally, type stratification must be introduced so that higher-rank pointers can only point to lower-rank pointers.

In such a new pointer system, cyclic structures cannot occur. The memory structure always becomes a Directed Acyclic Graph (DAG) flowing in only one direction.

---

## 2. Type System and Type Theory: Subtyping Is a Subset Relation

First, let us distinguish this from the pointer reference relation.

* **Pointer reference:** A membership ($\in$) relation.
* **Subtyping:** In C++ type conversion and polymorphism, the subset ($\subset$) relation is used. This is what the compiler evaluates when checking types.

Let us distinguish between a pointer (object) and a pointer type. For example, `void*` (this is a type) and a `void*` pointer (this is an object) have different meanings. To avoid confusion, from here on, a type will be referred to as the **`void*` type**, and an object as a **`void*` type pointer**.

In computer science's type theory, a type is defined as **"the set of all values that can have that type."** Type conversion (casting) possibility corresponds to the subset concept. If type $S_1$ is a subset of type $S_2$ ($S_1 \subseteq S_2$), then $S_1$ can be converted to $S_2$. This is expressed by saying that $S_1$ is a **subtype** of $S_2$.

### Principle of Uniqueness of Types
In type theory, there is the principle of uniqueness of types. Unlike in set theory, where one object can be an element of multiple sets, in type theory, an object generally belongs to only one type. The only exception where one object can belong to more than one type is when a subtype relation holds. Let us look again at the definitions of `p1`, `p2`, and `p3` from the beginning of the document. If we try to define a new `int**` type pointer as follows:

```cpp
int **p = p1;
```

The following compiler error message appears:
> `a value of type "int *" cannot be used to initialize an entity of type "int **"`

The reason is that the `int*` type and the `int**` type are separate types, and `p1` must belong to only a single type, `int*`.

> **Theoretical Supplement:** This is an accurate explanation in pure type theory. However, since C++ is a language that allows implicit conversion, `union`, `reinterpret_cast`, etc., from the perspective of the C++ standard, it is more rigorous to state that "a single expression has only one static type at compile time."

There is a point to be careful about. Given `int i = 1;`, if we define `int *p1 = &i, **p2 = &p1, ***p3 = &p2;`, it is true that the pointer (object) reference relation has `p3` pointing to `p2` and `p2` pointing to `p1`, but their pointer types are not in a supertype-subtype relation. `int***`, `int**`, and `int*` have no common elements (they are mutually disjoint). In this case, the three types are said to be **disjoint**.

---

## 3. Top Type and Bottom Type

* **Top Type:** The very top of the hierarchy. It is the supertype of all types, and all types can be converted to this type. Corresponds to the universal set. For all pointer types, the `void*` type is the Top Type.
* **Bottom Type:** The very bottom of the hierarchy. It is the subtype of all types, and can be converted to all types. Corresponds to the empty set. For all pointer types, the `std::nullptr_t` type is the Bottom Type.

The `std::nullptr_t` type is a set containing only `nullptr`. Since any pointer type contains `nullptr` as an element, the `std::nullptr_t` type can be converted to any pointer type. Therefore, the `std::nullptr_t` type is a subtype of any pointer type, which is equivalent to the fact that the empty set is a subset of any set. Expressed using sets, this is as follows:

$$S_{\text{int*}} = \{\text{addresses of valid int variables}\} \cup \{\text{nullptr}\}$$

$$S_{\text{null}} = \{\text{nullptr}\}$$

> **Error Correction (Mathematical Rigor of the `std::nullptr_t` and Empty Set Analogy):** Mathematically, a set with one element is not the empty set ($\emptyset$).  
Rather than calling `std::nullptr_t` the empty set, it should be described as "the intersection of all pointer sets ($\bigcap S_{\text{ptr}} = \{\text{nullptr}\}$) and the minimal unit (singleton set) that is a subset of all pointer types."

A `void*` type pointer cannot be dereferenced (`*`). From the compiler's perspective, dereferencing is an instruction to read a specific size of data from the address pointed to by the pointer and interpret it in a specific way. Therefore, the compiler must know the size and layout of the data. The object pointed to by an `int*` type pointer is an `int` type object, and the compiler knows the size and layout of the `int` type. However, the compiler has no way of knowing what type of object a `void*` type pointer points to.

By the inverse relationship between intension and extension, as the size of a set increases, the common attributes (information) shared by the elements of the set decrease. The `void*` type is the largest pointer type (Top Type), and the only common attribute shared by elements of the `void*` type is the fact that they are memory addresses. *C++ Primer 5th Edition* explains the use of a `void*` type pointer as follows:

> *"Generally, we use a `void*` pointer to deal with memory as memory, rather than using the pointer to access the object stored in that memory."*

---

## 4. `const` Types and Non-`const` Types

Whether the `const` qualifier is included in a variable's type—for example, whether `const int*` and `int*` should be viewed as different types—is quite ambiguous. Even if `const` were merely a syntactic device, since the compiler's type evaluation itself is part of judging syntactic validity, the `const` qualifier should also be considered part of the variable's type.

> **Error Correction (Linguistic Status of `const`):** In C++, `const` is not merely syntactic sugar, but part of the type system. Attempting to forcibly modify a `const` object induces Undefined Behavior (UB), and the compiler relies on this to place memory in read-only sections (`.rodata`) or perform optimizations.

The `int*` type is a subtype of the `const int*` type. However, when moving to multi-level pointers, the compiler does not allow this subtype relation. If the `int**` type were convertible to the `const int**` type, surprisingly, conversion between `const` type pointers and non-`const` type pointers would become possible. In type theory, this is called a **Type Hole**, and when a Type Hole exists, **Type Soundness** is said to be broken.

However, conversion from the `int**` type to the `int* const*` type is possible (no Type Hole). Furthermore, the ranks of top-level `const` and low-level `const` must be separated and evaluated independently.

```cpp
// 1. Only the final data is const (for general read-only reference)
int const *** p1; 

// 2. Only the pointer itself is const (fixed address)
int *** const p2; 

// 3. Only the intermediate pointer is const (rare, but possible)
int * const ** p3;
```

---

## 5. Differences Between `constexpr` Pointers and `const` (Top-Level) Pointers

`constexpr` applies top-level `const` to the defined object and additionally restricts initialization to values that can be known at compile time.

```cpp
void myFunction() {
    int localVar = 10; // Local variable allocated in memory at execution (runtime)

    // 1. Using const (Succeeds)
    // OK even if localVar is created during execution and its address is determined at runtime!
    int *const p1 = &localVar; 

    // 2. Using constexpr (Compile Error!)
    // Since the address of localVar can only be known by running the program, 
    // this violates the constexpr rule requiring the value to be determined at compile time!
    constexpr int *p2 = &localVar; 
}
```
