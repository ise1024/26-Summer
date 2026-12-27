# C++ 용어


## 1. 객체와 메모리 모델 (Object & Memory Model)

### `object` (객체)
생성되고, 접근할 수 있고, 참조될 수 있고, 파괴될 수 있는 추상적인 존재. 객체는 필요조건으로써 몇 가지 요소를 갖춰야만 한다. 컴파일 시점에 다음 속성들을 결정할 수 없다면 객체가 아니며, 메모리 상의 어떠한 실체도 가지지 않는다.
* 메모리 크기를 가진다.
* 메모리 정렬 기준을 가진다.
* 타입을 가진다.
* 값(메모리 상의 표현)을 가진다.
* 저장소 지속 요건을 가진다. (`static`, `thread_local` 등 메모리 상의 표현이 관리되는 방식이 정해져야 한다.)
* 수명을 가진다. (Lifetime, 코드 범위(Scope)에서 언제 객체가 탄생하고 죽는지가 정해져야 한다.)

### `entity` (개체)
코드에서 식별(identify)할 수 있는 모든 단위를 뜻함. (예: 값, 객체, 참조자, 함수, 열거자, 타입, 클래스 멤버, 템플릿, 네임스페이스 등)

### `variable` (변수)
A named object or reference. In C++, variables must be declared before they are used.

### `Identify` (식별)
메모리 상에서 특정 객체나 자원의 위치를 고유하게 가리키거나 찾아내다.

### `Identity`
The identity of an object or a function is the property that uniquely distinguishes it from all other entities in the program.

### `temporary object` (임시 객체)
A temporary object is an unnamed object created by the compiler when it needs a place to store a result from evaluating an expression. The word *temporary* is an abbreviation for *temporary object*.

---

## 2. 표현식과 값 범주 (Expressions & Value Categories)

### `expressions` (표현식)
An expression is a sequence of operators and operands, that specifies a computation. Expression evaluation may produce a result (e.g. evaluation of `2 + 2` produces the result `4`), and may generate side-effects. Each C++ expression is characterized by two independent properties: **A type** and **a value category**.

### `value category` (값 범주)
값이란 메모리 상의 표현이다. 값 범주는 값이 코드 내에서 어떻게 생성되고 사용되는지 구분하기 위한 개념이다.
Each C++ expression is characterized by two independent properties: a type and a value category. Each expression has some non-reference type, and each expression belongs to exactly one of the three primary value categories: `prvalue`, `xvalue`, and `lvalue`.
* a **`glvalue`** ("generalized" lvalue) is an expression whose evaluation determines the identity of an object or function;
* a **`prvalue`** ("pure" rvalue) is an expression whose evaluation:
  * computes the value of an operand of a built-in operator (such prvalue has no result object), or
  * initializes an object (such prvalue is said to have a result object).
  * The result object may be a variable, an object created by `new`-expression, (중략).
* an **`xvalue`** (an "eXpiring" value) is a `glvalue` that denotes an object whose resources can be reused;
* an **`lvalue`** is a `glvalue` that is not an `xvalue`;
* an **`rvalue`** is a `prvalue` or an `xvalue`.

### `literal` (리터럴)
A value such as a number, a character, or a string of characters. The value cannot be changed. Literal characters are enclosed in single quotes, literal strings in double quotes. 대표적인 `prvalue`이다. (단, 문자열 리터럴(String literal)은 예외적으로 `lvalue`이다.)

> **이론적 보완 (문자열 리터럴의 값 범주):** 숫자(`42`)나 문자(`'a'`) 리터럴은 `prvalue`가 맞지만, 문자열 리터럴(`"hello"`)은 프로그램 실행 내내 정적 메모리에 상주하며 주소를 취할 수 있으므로 C++에서 유일하게 **`lvalue`**인 리터럴이다.

### `overloaded operator expression` (오버로드된 연산자 표현식)
`+`, `-`, `==` 같은 기존 연산자가 사용자 정의 데이터 타입에 맞춰 새로운 동작을 하도록 재정의된 것.

### `constant expression` (상수 표현식)
Expression that can be evaluated at compile time. `constexpr`을 쓰지 않아도 `const`로 qualify 하고 리터럴로 초기화한 변수(표현식)는 컴파일 타임에 평가할 수 있으므로 const expression이다.

> **이론적 보완 (`const` 변수의 상수 표현식 조건):** `constexpr` 없이 `const`만으로 상수 표현식이 되려면 해당 변수가 **정수 계열(integral) 또는 열거형(enumeration) 타입**이어야 한다. 예를 들어 `const double d = 3.14;`는 컴파일 타임 상수 표현식이 아니므로, 부동소수점 등을 상수 표현식으로 쓰려면 반드시 `constexpr`을 사용해야 한다.

### `constexpr`
일종의 Type qualifier(형식 지정자). Variable that represents a constant expression. 기본적으로 `const`를 걸고, 오직 리터럴 및 다른 `constexpr` 값으로만 초기화 가능하다는 제약이 추가로 걸려있다.

> **오류 정정 (`constexpr`의 문법적 분류):** `constexpr`은 `const`와 같은 Type qualifier(형식 한정자)가 아니라 **Specifier(지정자)**이다. 예를 들어 `constexpr int x = 5;`에서 `x`의 실제 타입은 `constexpr int`가 아니라 `const int`이다.

---

## 3. 번역, 스코프, 선언과 정의 (Translation & Declarations)

### `translation` (번역)
프로그램은 일련의 명령어 집합이다. 프로그램을 만들기 위해서는 다수의 소스 코드를 모아서 일정한 단어로 대응(Mapping)시키고, 형태소를 판독(Lexing)하고, 컴파일(Compile)한 다음, 결속(Linking)하는 과정이 필요하다. 이 모든 과정을 통틀어 번역이라고 한다. 소스 코드를 작성하는 방식이 정해진 건 아니지만, C++은 보통 선언부(Declaration)와 구현부(Implementation)로 나누어 작성한다.

### `translation unit` (번역 단위)
번역 단위는 소스 코드 파일을 판독할 때 나타나는 일련의 소스 코드 집합이다. 다른 말로 의존성 트리라고 한다. 어떤 객체를 정의하기 위한 코드를 정리해 보면 트리처럼 잔가지로 뻗은 형태가 되기 때문이다.
* 코드 범위
* 삽입(`#include`)한 소스 코드 파일
* 모듈 (Module, C++20)

### `scope` (코드 범위)
어떤 객체의 구현부 안에서 나타나는 하위 번역 단위 중 하나로서, 식별자와 스택이 공유되는 문맥이며, 혹은 외부에서 불러온 프로그램일 수도 있다. 사용자는 스코프 안에 선언된 식별자들을 스코프 내부에서, 또는 그 스코프에서 파생된 또 다른 스코프에서 이용할 수 있다.
* 전역 이름공간
* 중괄호 블록
* 이름공간 구현부
* 함수 구현부
* (중략)

### `identifier`, `Name` (식별자, 이름)
An identifier can be used to name objects, references, functions, enumerators, types, class members, namespaces, (중략) and other entities. An identifier that names a variable, a function, or an enumerator can be used as an expression. The result of an expression consisting of just the identifier is the entity named by the identifier. The value category of the expression is `lvalue` if the identifier names a function, a variable, or a data member, and `prvalue` otherwise.

### `declaration` (선언)
Asserts the existence of a variable, function, or type defined elsewhere. Names(Identifiers) may not be used until they are defined or declared.

### `declarator` (선언자)
The part of a declaration that includes the name being defined and an optional type modifier.

### `definition` (정의)
Allocates storage for a variable of a specified type and optionally initializes the variable. Names(Identifiers) may not be used until they are defined or declared.

### `preprocessor` (전처리기)
`[TODO]`

### `preprocessor variable` (전처리기 변수)
`[TODO]`

---

## 4. 타입 시스템 (Type System)

### `type` (타입)
Objects, references, functions, including function template specializations, and expressions have a property called type, which both restricts the operations that are permitted for those entities and provides semantic meaning to the otherwise generic sequences of bits. 타입은 개체의 가능한 연산과 의미를 제한함.

### `type specifier` (형식 지정자)
변수나 함수의 데이터 타입을 명시하는 키워드. 데이터의 종류와 크기를 결정한다. 예: `int`, `char`, `auto`, `decltype`

### `type qualifier` (형식 한정자)
데이터 타입의 성격을 추가로 제한하거나 변경하는 키워드. 데이터의 변경 가능성과 접근 방식을 제한한다. 예: `const`, `volatile`, `restrict`, `_Atomic`.
Type qualifiers are part of the type itself. Adding a type qualifier modifies the base type to produce a distinct, qualified version of that type. For example, `int` and `const int` are legally treated as two different types by the compiler, belonging to the same type category but possessing different semantic constraints.

### `const`
Type qualifier used to define objects that may not be changed. `const` objects must be initialized, because there is no way to give them a value after they are defined. A const pointer is a pointer that is const (top-level const). A const reference is a colloquial synonym for reference to const (low-level const).

### `type modifier`
Part of a declarator (`*` or `&`).

### `type alias` (타입 별칭)
데이터 타입에 새로운 이름을 붙이는 문법. 방법은 `typedef` 와 alias declaration(`using`)이 있다.

### `type checking`
Term used to describe the process by which the compiler verifies that the way objects of a given type are used is consistent with the definition of that type.

### `integral type` (정수 계열 타입)
`int`, `unsigned`, `char`, `unsigned char`, `bool` 등등과 cv-qualified versions.

### `floating-point type` (부동소수점 타입)
`float`, `double`, `long double` and their cv-qualified versions.

### `base type` (기본 타입)
Type specifier, possibly qualified by `const`, that precedes the declarators in a declaration. The base type provides the common type on which the declarators in a declaration can build.

### `compound type` (복합 타입)
A type that is defined in terms of another type. (예: 포인터, 참조자, 배열 등)

### `Static type`, `Type of the expression` (정적 타입)
컴파일러가 소스 코드를 보고 결정하는 타입. (컴파일 타임)
The type of an expression that results from the compile-time analysis of the program is known as the static type of the expression. The static type does not change while the program is executing.

### `Dynamic type` (동적 타입)
런타임 시점에 결정되는 객체의 타입. 객체의 메모리 상의 표현이 의미하는 것.
If some glvalue expression refers to a polymorphic object, the type of its most derived object is known as the dynamic type. For prvalue expressions, the dynamic type is always the same as the static type.

---

## 5. 포인터와 참조자 (Pointers & References)

### `pointer` (포인터)
An object that can hold the address of an object, the address one past the object, or zero (`nullptr`).

### `pointer to const`
Pointer that can hold the address of a `const` object. A pointer to const may not be used to change the value of the object to which it points. (low-level const)

### `const pointer` (상수 포인터)
A const pointer is a pointer that is top-level const.

### `reference` (참조자)
An alias for another object. 모든 참조자는 top-level `const` 하다고 볼 수 있다. `const reference` $\Leftrightarrow$ `reference to const` $\Leftrightarrow$ a reference that is low-level `const`.

### `& operator` (참조 연산자)
Address-of operator. Yields the address of the object to which it is applied.

### `* operator` (역참조 연산자)
Dereference operator. Dereferencing a pointer returns the object to which the pointer points. Assigning to the result of a dereference assigns a new value to the underlying object.

---

## 6. 초기화 (Initialization)

### `initializer` (초기값)
`[TODO]`

### `default initialization` (기본 초기화)
How objects are initialized when no explicit initializer is given. How class type objects are initialized is controlled by the class. Objects of built-in type defined at global scope are initialized to `0`; those defined at local scope are uninitialized and have undefined values (쓰레기값). 표준 객체는 default initialization 시 자동으로 생성자를 호출하여 객체를 조립한다. `std::string`은 empty string으로 초기화된다.

### `value initialization` (값 초기화)
특정 조건에서 발동되는 초기화 규칙. `array` 혹은 `vector`를 정의할 때, `array`의 경우 배열의 크기가 명시한 initializer의 개수보다 클 수 있고 `vector`의 경우 크기만 명시하고 값을 명시하지 않을 수도 있는데 (`vector`는 표준 객체라서 생성자가 규칙에 따라 값을 초기화) 이때 value initialization이 된다. `array`의 경우 배열의 남는 자리가 value initialized 된다. Built-in type이면 `0`으로 초기화되고 class-type이면 default initialized 된다.

### `copy initialization` (복사 초기화)
`=` 연산자를 이용한 초기화. 컴파일러에게 `=` 오른쪽의 initializer(값)을 복사해서 생성하려는 객체에 붙여 넣으라고 하는 것이다. 임시 객체를 생성하여 복사 초기화할 수 있다. `string s8 = string(10, 'c');`

### `direct initialization` (직접 초기화)
`=` 를 쓰지 않고 괄호를 이용해 초기화. 변수를 초기화할 때 필요한 initializer가 2개 이상이면 직접 초기화해야 한다.

### `list initialization` (목록 초기화)
중괄호를 이용한 초기화. 기본 변수, 배열, 구조체, 클래스 컨테이너 모두 `{}`로 초기화할 수 있어 일관된 문법을 가지며, 축소 변환(Narrowing Conversions) 시 컴파일 에러를 발생시켜 안전하다. 빈 괄호 `()`를 사용했을 때 컴파일러가 '함수 선언'으로 오해하는 것을 예방할 수 있다.

---

## 7. 컨테이너, 배열, 문자열 (Containers, Arrays & Strings)

### `subscript` (`index`)
Container object를 다룰 때 아래 첨자의 역할을 한다. 수열 또는 집합의 인덱스를 생각하면 된다.

### `iterator` (반복자)
아래 첨자(인덱스)보다는 포인터랑 비슷하다. Container 안에서 원소 그 자체가 아니라 원소의 위치를 가리킨다.

### `string` (`std::string`)
표준 라이브러리가 제공하는 클래스. `char` 값들을 원소로 가지는 배열. 표준 객체라서 정의할 때 초기화하지 않아도 자동으로 empty string으로 초기화된다.

### `vector` (`std::vector`)
표준 라이브러리가 제공하는 클래스. 임의의 object를 원소로 가지는 배열. 표준 객체라서 정의할 때 초기화하지 않아도 자동으로 규칙에 따라 예쁘게(크기를 안 주면 empty vector, 크기를 줄 경우 원소가 class type이면 default initialization 되고 built-in type이면 value initialization 규칙을 따른다) 초기화된다.

### `array` (배열)
* Built-in 타입이다. 임의의 object를 원소로 가질 수 있다. 배열의 크기는 타입의 일부이므로 컴파일 시점에 고정된다.
* `array`의 타입은 `base type` + `[배열의 크기]`로 구성된 compound type이다.
* 함수 내부에서 built-in type을 base type으로 하는 배열을 정의할 때 초기화하지 않으면, 원소들이 쓰레기값을 가지게 된다.
* 이때 대입 연산자와 중괄호를 이용해 원소들을 `0`으로 초기화하는 방법이 있다. `int arr[10] = {};`
* `char` array는 특별히 string literal로 초기화할 수 있다. `std::string`과는 다르게 string literal의 마지막 원소인 null character까지 배열에 복사된다.
* `array`는 `array`로 복사 초기화할 수 없으며, 대입하는 것도 불가능하다. 일부 compiler extension은 array assignment를 지원한다.

### `std::array`
배열의 표준 라이브러리 버전이다. 거의 상위 호환이라고 볼 수 있으니 이걸 쓰자.

### `null character` (`\0`)
String literal의 마지막에 존재하지 않는, 보이지 않는 `char` 값. String literal에서 보이지 않는다는 것만 빼면 평범한 `char` 값이다. 당연하지만 `char` 타입은 empty일 수 없다 (말이 안 되잖음).

> **오류 정정 (`\0`의 실제 존재 여부):** 문자열 리터럴(`"abc"`)은 컴파일러가 메모리에 `const char[4]` 배열로 저장할 때 **실제로 마지막에 `\0` 문자를 포함하여 저장**한다. 소스 코드의 따옴표 안에 눈으로 적혀 있지 않을 뿐, 메모리 상에는 엄연히 존재하는 원소이다.

---

## 8. 객체지향과 다형성 (OOP & Polymorphism)

### `member` (멤버)
`[TODO]`

### `Polymorphism` (다형성)
`[TODO]`
