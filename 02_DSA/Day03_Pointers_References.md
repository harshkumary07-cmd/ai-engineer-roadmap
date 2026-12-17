# Day 03 — Pointers and References in C++
**AI Engineer Journey | Harsh Kumar | C++17**

> Priority topic. Do not memorize pointer syntax without being able to predict which object changes.

## 1. Learning objectives

Understand objects and addresses, pointer declaration, dereferencing, null pointers, pointer arithmetic, arrays, references, function arguments and basic memory lifetime.

The small examples are snippets intended for a function body with the appropriate
headers. Complete programs include the headers and main().

## 2. Variables and memory addresses

A variable names an object that stores a value. An object occupies storage during its lifetime. Its address identifies its location in memory.

```cpp
int a = 10;
cout << a << endl;   // 10
cout << &a << endl;  // address of a
```

The address-of operator & obtains the address of an object. Addresses vary by execution; the following is illustrative.

```text
Name: a
Address: 1000
+---------+
|   10    |
+---------+
```

Do not confuse a value (10) with the location where that value is stored (1000).

## 3. What is a pointer?

**Definition:** A pointer is an object that can hold a pointer value, such as the address of an object of an appropriate type or a null pointer value.

### Declaration and initialization

```cpp
int a = 10;
int* ptr = &a;
```

| Expression | Meaning | Illustrative value |
|---|---|---|
| a | Integer object value | 10 |
| &a | Address of a | 1000 |
| ptr | Pointer value referring to a | 1000 |
| *ptr | Object accessed through pointer | 10 |
| &ptr | Address of pointer object itself | 2000 (example only) |

```text
ptr (address 2000)           a (address 1000)
+----------------+          +---------------+
|      1000      | -------> |      10       |
+----------------+          +---------------+
```

### Complete first program

```cpp
#include <iostream>
using namespace std;

int main(){
    int a = 10;
    int* ptr = &a;

    cout << "Value: " << a << endl;
    cout << "Address: " << &a << endl;
    cout << "Stored pointer: " << ptr << endl;
    cout << "Dereferenced value: " << *ptr << endl;

    return 0;
}
```

The first and last lines print 10; the two middle pointer values identify the same object, typically displayed as hexadecimal addresses.

## 4. Dereferencing operator (*)

In an expression, unary * accesses the object pointed to by a valid pointer.

```cpp
int a = 10;
int* ptr = &a;
*ptr = 50;
cout << a; // 50
```

The assignment modifies a, not a separate integer copy. The * in a declaration specifies a pointer type; * in an expression dereferences; binary * multiplies. Context determines meaning.

```cpp
int* p = &a;
int* q = p;
*q = 70; // a becomes 70; p and q still point to a
```

Pointers themselves are variables. Copying a pointer copies its pointer value, not the pointed-to object.

## 5. Null, uninitialized and dangling pointers

| Type/state | Example | Rule |
|---|---|---|
| Null pointer | int* p = nullptr; | Points to no object; never dereference |
| Uninitialized pointer | int* p; | Do not read or dereference before assignment |
| Dangling pointer | Pointer to an object whose lifetime ended | Do not access the former object |
| Valid pointer | int* p = &a; with a alive | Dereference only when valid |

```cpp
int* p = nullptr;
if(p != nullptr){
    cout << *p;
}
```

Checking against nullptr does NOT prove a non-null pointer is valid. A dangling pointer may remain non-null.

## 6. Pointers and arrays

An array stores same-type elements contiguously. In most expressions, a built-in array converts to a pointer to its first element (array-to-pointer decay).

```cpp
int arr[] = {10, 20, 30};
int* p = arr; // equivalent here to &arr[0]
cout << *p;       // 10
cout << *(p + 1); // 20
cout << p[2];     // 30
```

```text
arr index    0       1       2
value       10      20      30
address    1000    1004    1008    (assuming 4-byte int)
            ^
            p
```

Pointer addition advances by elements, not necessarily one byte. p+1 points to the next int. For built-in arrays, arr[i] is equivalent to *(arr+i).

### Pointer arithmetic safety

Only form pointers within the same array or one position past its end. A one-past pointer is a useful sentinel, but must not be dereferenced. Pointer subtraction within a single array yields the distance in elements when representable.

```cpp
int arr[3] = {10, 20, 30};
for(int* p = arr; p != arr + 3; p++){
    cout << *p << " ";
}
```

Output: 10 20 30. The loop stops before dereferencing arr+3.

## 7. What is a reference?

**Definition:** A reference provides another name (alias) for an existing object.

```cpp
int a = 10;
int& ref = a;
ref = 50;
cout << a; // 50
```

```text
a ---------+
            +----> [50] (same object)
ref -------+
```

A normal lvalue reference must be initialized and cannot be reseated to refer to a different object. Assigning a new value through the reference changes the original.

```cpp
int a = 10, b = 20;
int& ref = a;
ref = b; // copies b's value into a; ref still aliases a
```

A reference can become dangling when its referred object's lifetime ends. Do not return a reference to a local variable that is destroyed on function return.

## 8. Pass by value, reference and pointer

The three alternative function definitions below are separate illustrations. Do not
paste them under the identical name change and call change(a) in a single program,
because the value and reference overloads can be ambiguous. The combined working
program at the end of this section uses different names.

### A. Pass by value

```cpp
void change(int x){
    x = 50;
}
```

Calling change(a) with a = 10 leaves a unchanged; x is a separate object initialized from a.

### B. Pass by reference

```cpp
void change(int& x){
    x = 50;
}
```

Calling change(a) with a = 10 changes a to 50 because x is its alias.

### C. Pass a pointer by value

```cpp
void change(int* p){
    if(p != nullptr){
        *p = 50;
    }
}
```

Call change(&a). The pointer value is copied into p; the dereferenced object is the original a. Assigning p = nullptr inside change does not change the caller's pointer variable.

| Aspect | Value | Reference | Pointer parameter |
|---|---|---|---|
| Example signature | int x | int& x | int* p |
| Call for int a | f(a) | f(a) | f(&a) |
| Separate data object? | Yes | No | Pointer copied; pointee shared |
| Can modify original int? | Not through x | Yes | Yes, via *p |
| Can represent no object? | No | No valid null reference | Yes, nullptr |

### Complete comparison program

```cpp
#include <iostream>
using namespace std;

void changeByValue(int x) {
    x = 50;
    cout << "Inside value function: " << x << endl;
}

void changeByReference(int& x) {
    x = 60;
}

void changeByPointer(int* p) {
    if (p != nullptr) {
        *p = 70;
    }
}

int main() {
    int a = 10;

    changeByValue(a);
    cout << "After value: " << a << endl;

    changeByReference(a);
    cout << "After reference: " << a << endl;

    changeByPointer(&a);
    cout << "After pointer: " << a << endl;

    return 0;
}
```

```text
Inside value function: 50
After value: 10
After reference: 60
After pointer: 70
```

The value function modifies its local copy. Both the reference and pointer function
modify the original integer. Calling a function with an address still copies the
pointer value; dereferencing that copy accesses the shared integer.

### Const references

```cpp
void display(const int& x){
    cout << x;
}
```

Read access without modification through x. For large vectors or strings use const reference when a copy is unnecessary.

## 9. Swap: predict before coding

Initial a=10, b=20. Then swap using local temp:

```cpp
void swapByPointer(int* a, int* b){
    if(a == nullptr || b == nullptr){
        return;
    }
    int temp = *a;
    *a = *b;
    *b = temp;
}
```

Call swapByPointer(&a, &b).

| Statement | Original a | Original b | temp |
|---|---:|---:|---:|
| Before call | 10 | 20 | — |
| temp = *a | 10 | 20 | 10 |
| *a = *b | 20 | 20 | 10 |
| *b = temp | 20 | 10 | 10 |

Reference-based swap uses int& a, int& b and ordinary a/b assignments. Value-based swap only changes local copies. Program 51 contains the full standalone pointer version; Program 56 revisits the difference for vectors.

## 10. Pointers as function parameters for arrays

```cpp
void modify(int arr[], int n){
    for(int i = 0; i < n; i++){
        arr[i] *= 2;
    }
}
```

The ordinary parameter int arr[] is adjusted to int* arr. Passing the array does not copy every element; its first-element pointer is copied. Consequently, modifications affect original elements. Pass the logical size n separately.

```cpp
long long sumArray(const int* arr, int n){
    long long sum = 0;
    for(int i = 0; i < n; i++){
        sum += *(arr + i);
    }
    return sum;
}
```

The const qualifier prevents modification of pointed-to integers through arr. An actual reference-to-array looks like int (&arr)[5], but we defer advanced declarations.

## 11. Stack and heap — introductory mental model

| Storage | Typical use |
|---|---|
| Automatic storage (often stack) | Ordinary local variables, parameters |
| Dynamic storage (often heap) | Objects allocated dynamically |
| Static storage | Global objects and static-duration objects |

These are conventional implementation terms; C++ formally specifies storage duration and lifetime. A local vector object often has automatic storage, while its element buffer is dynamically managed.

### Dynamic allocation preview (not preferred for today's array problems)

```cpp
int* p = new int(10);
cout << *p;
delete p;
p = nullptr;
```

new[] pairs with delete[]. Never read after delete, double delete, or forget cleanup. Setting p to nullptr does not repair copies of the old pointer. Prefer std::vector or RAII-managed objects / smart pointers in real projects; raw owning pointers are a later topic.

## 12. Common mistakes

| Wrong | Better / reason |
|---|---|
| int* p; *p = 10; | Initialize p to refer to a live object before access |
| int* p = 10; | Use &a to obtain address of an int |
| cout << p when you want integer | cout << *p |
| swapByPointer(a,b) | swapByPointer(&a,&b) |
| Dereference arr+n | One-past pointer is not an element |
| Use sizeof(arr) in adjusted array parameter to count elements | Pass size separately |
| return &local; | Local object dies when function finishes |
| int* a,b; assume both pointers | a is pointer; b is int. Declare separately. |

## 13. Independent practical exercises

- Predict output: int a=5; int* p=&a; *p+=3; cout<<a;
- Predict output: int a=5,b=9; int& r=a; r=b; b=12; cout<<a;
- Draw memory for a=10, b=20, p=&a, q=p. Then set p=&b and *q=30. Which integer changes?
- Program 51: pointer-based swap, no std::swap.
- Program 52: traverse by incrementing pointer (no array indexing).
- Program 53: array sum using dereference and const pointer.
- Rewrite value and reference swaps from memory.

<details><summary>Prediction answers</summary>

8; 9; a becomes 30, b remains 20, and p points to b while q points to a.

</details>

## 14. Interview and quick revision

| Question | Answer |
|---|---|
| What is a pointer? | An object holding a pointer value |
| What does &a mean? | Address of a |
| What does *p mean? | Dereference p (if valid) |
| Reference vs pointer? | Alias versus a pointer object whose pointer value can change |
| Is array parameter pass by reference? | Ordinary array parameter is adjusted to a pointer passed by value |
| Why const reference? | Avoid copy while preventing changes through the reference |
| Does nullptr check catch dangling pointers? | No |

Study Programs 51–53 and 56 in Day03_All_Programs.md only after genuine attempts.

Revision: Day 04 ___ | Day 07 ___ | Day 14 ___ | Day 30 ___
