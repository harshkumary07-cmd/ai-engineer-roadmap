# Day 02 — C++ Practical Revision Notes

**Author:** Harsh Kumar

50 numbered programs; 51 standalone implementations (two versions of Program 32). Compile each block separately using C++17. Assume valid numeric input and representable arithmetic results unless explicitly guarded. Programs 01–14 are reconstructed from the lesson record; 15–41 follow the visible chat examples, with the corrected Fibonacci limit. Programs 42–50 are additional reference solutions, not independent completions.


# Part 01 — Conditional statements and revision


## Program 01 — Array analysis

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;
    cout << "Enter array size: ";
    cin >> n;
    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }
    cin >> arr[0];
    long long sum = arr[0];
    int largest = arr[0], smallest = arr[0];
    for(int i = 1; i < n; i++){
        cin >> arr[i];
        sum += arr[i];
        if(arr[i] > largest){
            largest = arr[i];
        }
        if(arr[i] < smallest){
            smallest = arr[i];
        }
    }
    cout << "Sum: " << sum << endl;
    cout << "Largest: " << largest << endl;
    cout << "Smallest: " << smallest;

    return 0;
}
```

**Sample input:** `5 10 20 30 40 50`

**Sample console output:**

```text
Enter array size: Sum: 150
Largest: 50
Smallest: 10
```

---


## Program 02 — Even or odd

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    if(n % 2 == 0){
        cout << "Even";
    }
    else{
        cout << "Odd";
    }

    return 0;
}
```

**Sample input:** `12`

**Sample console output:**

```text
Even
```

---


## Program 03 — Positive negative zero

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    if(n > 0){
        cout << "Positive";
    }
    else if(n < 0){
        cout << "Negative";
    }
    else{
        cout << "Zero";
    }

    return 0;
}
```

**Sample input:** `-5`

**Sample console output:**

```text
Negative
```

---


## Program 04 — Largest of three

```cpp
#include <iostream>
using namespace std;

int main(){
    int a, b, c;
    cin >> a >> b >> c;
    if(a >= b && a >= c){
        cout << a;
    }
    else if(b >= a && b >= c){
        cout << b;
    }
    else{
        cout << c;
    }

    return 0;
}
```

**Sample input:** `10 30 20`

**Sample console output:**

```text
30
```

---


## Program 05 — Leap year

```cpp
#include <iostream>
using namespace std;

int main(){
    int year;
    cin >> year;
    if((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0)){
        cout << "Leap year";
    }
    else{
        cout << "Not a leap year";
    }

    return 0;
}
```

**Sample input:** `2000`

**Sample console output:**

```text
Leap year
```

---


## Program 06 — Valid triangle

```cpp
#include <iostream>
using namespace std;

int main(){
    int a, b, c;
    cin >> a >> b >> c;
    if(a > 0 && b > 0 && c > 0 && 1LL*a + b > c && 1LL*b + c > a && 1LL*c + a > b){
        cout << "Valid triangle";
    }
    else{
        cout << "Invalid triangle";
    }

    return 0;
}
```

**Sample input:** `3 4 5`

**Sample console output:**

```text
Valid triangle
```

---


## Program 07 — Calculator

```cpp
#include <iostream>
using namespace std;

int main(){
    double a, b;
    char op;
    cout << "Enter expression: ";
    cin >> a >> op >> b;
    switch(op){
        case '+':
            cout << a + b;
            break;
        case '-':
            cout << a - b;
            break;
        case '*':
            cout << a * b;
            break;
        case '/':
            if(b == 0){
                cout << "Division by zero";
            }
            else{
                cout << a / b;
            }
            break;
        default:
            cout << "Invalid operator";
    }

    return 0;
}
```

**Sample input:** `10 + 5`

**Sample console output:**

```text
Enter expression: 15
```

---


## Program 08 — Vowel or consonant

```cpp
#include <iostream>
using namespace std;

int main(){
    char ch;
    cin >> ch;
    if(!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))){
        cout << "Invalid input";
        return 0;
    }
    switch(ch){
        case 'a': case 'e': case 'i': case 'o': case 'u':
        case 'A': case 'E': case 'I': case 'O': case 'U':
            cout << "Vowel";
            break;
        default:
            cout << "Consonant";
    }

    return 0;
}
```

**Sample input:** `A`

**Sample console output:**

```text
Vowel
```

---


## Program 09 — Largest using ternary

```cpp
#include <iostream>
using namespace std;

int main(){
    int a, b, c;
    cin >> a >> b >> c;
    int largest = (a >= b) ? ((a >= c) ? a : c) : ((b >= c) ? b : c);
    cout << largest;

    return 0;
}
```

**Sample input:** `10 30 20`

**Sample console output:**

```text
30
```

---


# Part 02 — Loops and iterations


## Program 10 — Print 1 to N

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    for(long long i = 1; i <= n; i++){
        cout << i << " ";
    }

    return 0;
}
```

**Sample input:** `5`

**Sample console output:**

```text
1 2 3 4 5
```

---


## Program 11 — Print N to 1

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    for(int i = n; i >= 1; i--){
        cout << i << " ";
    }

    return 0;
}
```

**Sample input:** `5`

**Sample console output:**

```text
5 4 3 2 1
```

---


## Program 12 — Even and odd numbers

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    cout << "Even: ";
    for(long long i = 2; i <= n; i += 2){
        cout << i << " ";
    }
    cout << "\nOdd: ";
    for(long long i = 1; i <= n; i += 2){
        cout << i << " ";
    }

    return 0;
}
```

**Sample input:** `10`

**Sample console output:**

```text
Even: 2 4 6 8 10 
Odd: 1 3 5 7 9
```

---


## Program 13 — Sum natural numbers

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    long long sum = 0;
    cin >> n;
    for(long long i = 1; i <= n; i++){
        sum += i;
    }
    cout << sum;

    return 0;
}
```

**Sample input:** `5`

**Sample console output:**

```text
15
```

---


## Program 14 — Multiplication table

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    for(int i = 1; i <= 10; i++){
        cout << n << "*" << i << "=" << 1LL*n*i << "\n";
    }

    return 0;
}
```

**Sample input:** `7`

**Sample console output:**

```text
7*1=7
7*2=14
7*3=21
7*4=28
7*5=35
7*6=42
7*7=49
7*8=56
7*9=63
7*10=70
```

---


## Program 15 — Factorial

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    long long fact = 1;

    cout << "Enter a number: ";
    cin >> n;

    if(n < 0 || n > 20){
        cout << "Invalid input";
        return 0;
    }

    for(int i = 1; i <= n; i++){
        fact = fact * i;
    }

    cout << "Factorial: " << fact;

    return 0;
}
```

**Sample input:** `5`

**Sample console output:**

```text
Enter a number: Factorial: 120
```

**Revision point:** Initialize factorial to 1; 0! = 1.

---


## Program 16 — Count digits

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    int digit = 0;

    cout << "Enter a number: ";
    cin >> n;

    if(n == 0){
        digit = 1;
    }

    while(n != 0){
        n = n / 10;
        digit++;
    }

    cout << "Number of digits: " << digit;

    return 0;
}
```

**Sample input:** `12345`

**Sample console output:**

```text
Enter a number: Number of digits: 5
```

**Revision point:** Handle zero separately; division by 10 removes a digit.

---


## Program 17 — Sum digits

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    int sum = 0;

    cout << "Enter a non-negative number: ";
    cin >> n;

    if(n < 0){
        cout << "Invalid input";
        return 0;
    }

    while(n != 0){
        int digit = n % 10;

        sum = sum + digit;

        n = n / 10;
    }

    cout << "Sum of digits: " << sum;

    return 0;
}
```

**Sample input:** `12345`

**Sample console output:**

```text
Enter a non-negative number: Sum of digits: 15
```

**Revision point:** Use % 10 to extract and / 10 to remove a digit.

---


## Program 18 — Reverse number

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    long long rev = 0;

    cout << "Enter a number: ";
    cin >> n;

    while(n != 0){
        int digit = n % 10;

        rev = rev * 10 + digit;

        n = n / 10;
    }

    cout << "Reversed number: " << rev;

    return 0;
}
```

**Sample input:** `1234`

**Sample console output:**

```text
Enter a number: Reversed number: 4321
```

**Revision point:** Multiply the reverse by 10 before adding the next digit.

---


## Program 19 — Palindrome number

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    long long rev = 0;

    cout << "Enter a number: ";
    cin >> n;

    if(n < 0){
        cout << "Not a palindrome";
        return 0;
    }

    int original = n;

    while(n != 0){
        int digit = n % 10;

        rev = rev * 10 + digit;

        n = n / 10;
    }

    if(original == rev){
        cout << "Palindrome number";
    }
    else{
        cout << "Not a palindrome";
    }

    return 0;
}
```

**Sample input:** `121`

**Sample console output:**

```text
Enter a number: Palindrome number
```

**Revision point:** Preserve the original number before reversing.

---


## Program 20 — Prime number

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    bool isPrime = true;

    cout << "Enter a number: ";
    cin >> n;

    if(n <= 1){
        isPrime = false;
    }
    else{
        for(int i = 2; i <= n / i; i++){

            if(n % i == 0){
                isPrime = false;
                break;
            }
        }
    }

    if(isPrime){
        cout << "Prime number";
    }
    else{
        cout << "Not a prime number";
    }

    return 0;
}
```

**Sample input:** `17`

**Sample console output:**

```text
Enter a number: Prime number
```

**Revision point:** Check divisors only up to the square root; return or break early.

---


## Program 21 — Fibonacci series

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;
    long long a = 0, b = 1;

    cout << "Enter number of terms: ";
    cin >> n;

    if(n < 1 || n > 92){
        cout << "Invalid input";
        return 0;
    }

    for(int i = 0; i < n; i++){

        cout << a << " ";

        if(i < n - 1){
            long long next = a + b;
            a = b;
            b = next;
        }
    }

    return 0;
}
```

**Sample input:** `8`

**Sample console output:**

```text
Enter number of terms: 0 1 1 2 3 5 8 13
```

**Revision point:** Compute next before updating a and b. The 92-term limit prevents overflow in the update.

---


## Program 22 — Rectangle pattern

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

int main(){
    int rows, cols;

    cout << "Enter rows and columns: ";
    cin >> rows >> cols;

    for(int i = 1; i <= rows; i++){

        for(int j = 1; j <= cols; j++){
            cout << "* ";
        }

        cout << endl;
    }

    return 0;
}
```

**Sample input:** `4 5`

**Sample console output:**

```text
Enter rows and columns: * * * * * 
* * * * * 
* * * * * 
* * * * *
```

**Revision point:** Outer loop controls rows; inner loop controls columns.

---


## Program 23 — Triangle pattern

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;

    cout << "Enter number of rows: ";
    cin >> n;

    for(int i = 1; i <= n; i++){

        for(int j = 1; j <= i; j++){
            cout << "* ";
        }

        cout << endl;
    }

    return 0;
}
```

**Sample input:** `5`

**Sample console output:**

```text
Enter number of rows: * 
* * 
* * * 
* * * * 
* * * * *
```

**Revision point:** The number of stars equals the row number.

---


## Program 24 — Inverted triangle

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

int main(){
    int n;

    cout << "Enter number of rows: ";
    cin >> n;

    for(int i = n; i >= 1; i--){

        for(int j = 1; j <= i; j++){
            cout << "* ";
        }

        cout << endl;
    }

    return 0;
}
```

**Sample input:** `5`

**Sample console output:**

```text
Enter number of rows: * * * * * 
* * * * 
* * * 
* * 
*
```

**Revision point:** Decrease the number of stars each row.

---


# Part 03 — Functions


## Program 25 — Addition function

```cpp
#include <iostream>
using namespace std;

int add(int a, int b){
    return a + b;
}

int main(){
    int a, b;

    cout << "Enter two numbers: ";
    cin >> a >> b;

    int result = add(a, b);

    cout << "Sum: " << result;

    return 0;
}
```

**Sample input:** `10 20`

**Sample console output:**

```text
Enter two numbers: Sum: 30
```

---


## Program 26 — Maximum function

```cpp
#include <iostream>
using namespace std;

int largest(int a, int b, int c){

    if(a >= b && a >= c){
        return a;
    }
    else if(b >= a && b >= c){
        return b;
    }
    else{
        return c;
    }
}

int main(){
    int a, b, c;

    cout << "Enter three numbers: ";
    cin >> a >> b >> c;

    cout << "Largest: " << largest(a, b, c);

    return 0;
}
```

**Sample input:** `10 30 20`

**Sample console output:**

```text
Enter three numbers: Largest: 30
```

---


## Program 27 — Boolean even function

```cpp
#include <iostream>
using namespace std;

bool isEven(int n){

    if(n % 2 == 0){
        return true;
    }
    else{
        return false;
    }
}

int main(){
    int n;

    cout << "Enter a number: ";
    cin >> n;

    if(isEven(n)){
        cout << "Even";
    }
    else{
        cout << "Odd";
    }

    return 0;
}
```

**Sample input:** `12`

**Sample console output:**

```text
Enter a number: Even
```

---


## Program 28 — Factorial function

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

long long factorial(int n){
    long long fact = 1;

    for(int i = 1; i <= n; i++){
        fact *= i;
    }

    return fact;
}

int main(){
    int n;

    cout << "Enter a number: ";
    cin >> n;

    if(n < 0 || n > 20){
        cout << "Invalid input";
        return 0;
    }

    cout << "Factorial: " << factorial(n);

    return 0;
}
```

**Sample input:** `5`

**Sample console output:**

```text
Enter a number: Factorial: 120
```

**Revision point:** Initialize the multiplicative accumulator to 1.

---


## Program 29 — Prime function

```cpp
#include <iostream>
using namespace std;

bool isPrime(int n){

    if(n <= 1){
        return false;
    }

    for(int i = 2; i <= n / i; i++){

        if(n % i == 0){
            return false;
        }
    }

    return true;
}

int main(){
    int n;

    cout << "Enter a number: ";
    cin >> n;

    if(isPrime(n)){
        cout << "Prime number";
    }
    else{
        cout << "Not a prime number";
    }

    return 0;
}
```

**Sample input:** `17`

**Sample console output:**

```text
Enter a number: Prime number
```

---


## Program 30 — Reverse function

```cpp
#include <iostream>
using namespace std;

long long reverseNumber(int n){
    long long rev = 0;

    while(n != 0){
        int digit = n % 10;

        rev = rev * 10 + digit;

        n = n / 10;
    }

    return rev;
}

int main(){
    int n;

    cout << "Enter a number: ";
    cin >> n;

    cout << "Reversed number: " << reverseNumber(n);

    return 0;
}
```

**Sample input:** `1234`

**Sample console output:**

```text
Enter a number: Reversed number: 4321
```

---


## Program 31 — Palindrome function

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

long long reverseNumber(int n){
    long long rev = 0;

    while(n != 0){
        int digit = n % 10;

        rev = rev * 10 + digit;

        n = n / 10;
    }

    return rev;
}

bool isPalindrome(int n){

    if(n < 0){
        return false;
    }

    return n == reverseNumber(n);
}

int main(){
    int n;

    cout << "Enter a number: ";
    cin >> n;

    if(isPalindrome(n)){
        cout << "Palindrome number";
    }
    else{
        cout << "Not a palindrome";
    }

    return 0;
}
```

**Sample input:** `121`

**Sample console output:**

```text
Enter a number: Palindrome number
```

**Revision point:** Reuse reverseNumber; pass by value preserves the original.

---


## Program 32 — Swap value and reference

**Mandatory revision topic.**

### A. Pass by value

```cpp
#include <iostream>
using namespace std;

void swapNumbers(int a, int b){

    int temp = a;
    a = b;
    b = temp;

    cout << "Inside function: ";
    cout << a << " " << b << endl;
}

int main(){
    int a = 10, b = 20;

    cout << "Before swapping: ";
    cout << a << " " << b << endl;

    swapNumbers(a, b);

    cout << "After swapping: ";
    cout << a << " " << b << endl;

    return 0;
}
```

**Sample input:** None (fixed values).

**Sample console output:**

```text
Before swapping: 10 20
Inside function: 20 10
After swapping: 10 20
```

### B. Pass by reference

```cpp
#include <iostream>
using namespace std;

void swapNumbers(int &a, int &b){

    int temp = a;
    a = b;
    b = temp;

    cout << "Inside function: ";
    cout << a << " " << b << endl;
}

int main(){
    int a = 10, b = 20;

    cout << "Before swapping: ";
    cout << a << " " << b << endl;

    swapNumbers(a, b);

    cout << "After swapping: ";
    cout << a << " " << b << endl;

    return 0;
}
```

**Sample input:** None (fixed values).

**Sample console output:**

```text
Before swapping: 10 20
Inside function: 20 10
After swapping: 20 10
```

**Revision point:** Value parameters are copies; reference parameters alias the original variables.

---


## Program 33 — Fibonacci function

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

void fibonacci(int n){
    long long a = 0, b = 1;

    for(int i = 0; i < n; i++){

        cout << a << " ";

        if(i < n - 1){
            long long next = a + b;
            a = b;
            b = next;
        }
    }
}

int main(){
    int n;

    cout << "Enter number of terms: ";
    cin >> n;

    if(n < 1 || n > 92){
        cout << "Invalid input";
        return 0;
    }

    fibonacci(n);

    return 0;
}
```

**Sample input:** `7`

**Sample console output:**

```text
Enter number of terms: 0 1 1 2 3 5 8
```

**Revision point:** Update next, a, b in that order.

---


## Program 34 — Pattern function

**Mandatory revision topic.**

```cpp
#include <iostream>
using namespace std;

void printPattern(int n){

    for(int i = 1; i <= n; i++){

        for(int j = 1; j <= i; j++){
            cout << "* ";
        }

        cout << endl;
    }
}

int main(){
    int n;

    cout << "Enter number of rows: ";
    cin >> n;

    printPattern(n);

    return 0;
}
```

**Sample input:** `5`

**Sample console output:**

```text
Enter number of rows: * 
* * 
* * * 
* * * * 
* * * * *
```

**Revision point:** Use j <= i for increasing rows.

---


## Program 35 — Overloading

```cpp
#include <iostream>
using namespace std;

// Two integer parameters
int add(int a, int b){
    return a + b;
}

// Three integer parameters
int add(int a, int b, int c){
    return a + b + c;
}

// Two double parameters
double add(double a, double b){
    return a + b;
}

int main(){
    cout << add(10, 20) << endl;

    cout << add(10, 20, 30) << endl;

    cout << add(2.5, 3.7) << endl;

    return 0;
}
```

**Sample input:** None (fixed values).

**Sample console output:**

```text
30
60
6.2
```

---


# Part 04 — Arrays


## Program 36 — Input and display array

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    cout << "Array elements: ";

    for(int i = 0; i < n; i++){
        cout << arr[i] << " ";
    }

    return 0;
}
```

**Sample input:** `5 10 20 30 40 50`

**Sample console output:**

```text
Enter array size: Enter array elements: Array elements: 10 20 30 40 50
```

---


## Program 37 — Insert element

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100] = {10, 20, 30, 40, 50};
    int n = 5;

    int index, value;

    cout << "Enter index and value: ";
    cin >> index >> value;

    if(index < 0 || index > n || n >= 100){
        cout << "Invalid insertion";
        return 0;
    }

    // Shift elements to the right
    for(int i = n; i > index; i--){
        arr[i] = arr[i - 1];
    }

    arr[index] = value;

    n++;

    for(int i = 0; i < n; i++){
        cout << arr[i] << " ";
    }

    return 0;
}
```

**Sample input:** `2 25`

**Sample console output:**

```text
Enter index and value: 10 20 25 30 40 50
```

---


## Program 38 — Delete element

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100] = {10, 20, 30, 40, 50};
    int n = 5;

    int index;

    cout << "Enter index to delete: ";
    cin >> index;

    if(index < 0 || index >= n){
        cout << "Invalid index";
        return 0;
    }

    // Shift elements to the left
    for(int i = index; i < n - 1; i++){
        arr[i] = arr[i + 1];
    }

    n--;

    for(int i = 0; i < n; i++){
        cout << arr[i] << " ";
    }

    return 0;
}
```

**Sample input:** `2`

**Sample console output:**

```text
Enter index to delete: 10 20 40 50
```

---


## Program 39 — Linear search

```cpp
#include <iostream>
using namespace std;

int linearSearch(int arr[], int n, int target){

    for(int i = 0; i < n; i++){

        if(arr[i] == target){
            return i;
        }
    }

    return -1;
}

int main(){
    int arr[] = {15, 8, 23, 4, 19};
    int n = 5;
    int target;

    cout << "Enter target: ";
    cin >> target;

    int result = linearSearch(arr, n, target);

    if(result == -1){
        cout << "Element not found";
    }
    else{
        cout << "Found at index: " << result;
    }

    return 0;
}
```

**Sample input:** `23`

**Sample console output:**

```text
Enter target: Found at index: 2
```

---


## Program 40 — Reverse array

```cpp
#include <iostream>
#include <utility>
using namespace std;

int main(){
    int arr[] = {10, 20, 30, 40, 50};
    int n = 5;

    int left = 0;
    int right = n - 1;

    while(left < right){

        swap(arr[left], arr[right]);

        left++;
        right--;
    }

    for(int i = 0; i < n; i++){
        cout << arr[i] << " ";
    }

    return 0;
}
```

**Sample input:** None (fixed values).

**Sample console output:**

```text
50 40 30 20 10
```

---


## Program 41 — Modify array in function

```cpp
#include <iostream>
using namespace std;

void modify(int arr[], int n){

    for(int i = 0; i < n; i++){
        arr[i] = arr[i] * 2;
    }
}

int main(){
    int arr[] = {10, 20, 30};
    int n = 3;

    modify(arr, n);

    for(int i = 0; i < n; i++){
        cout << arr[i] << " ";
    }

    return 0;
}
```

**Sample input:** None (fixed values).

**Sample console output:**

```text
20 40 60
```

---


# Part 05 — Additional array practice


## Program 42 — Largest element

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int largest = arr[0];
    for(int i = 1; i < n; i++){
        if(arr[i] > largest){
            largest = arr[i];
        }
    }
    cout << largest;

    return 0;
}
```

**Sample input:** `5 10 25 8 40 15`

**Sample console output:**

```text
Enter array size: Enter array elements: 40
```

---


## Program 43 — Smallest element

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int smallest = arr[0];
    for(int i = 1; i < n; i++){
        if(arr[i] < smallest){
            smallest = arr[i];
        }
    }
    cout << smallest;

    return 0;
}
```

**Sample input:** `5 10 25 8 40 15`

**Sample console output:**

```text
Enter array size: Enter array elements: 8
```

---


## Program 44 — Second largest distinct

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int largest = arr[0];
    int secondLargest = 0;
    bool found = false;

    for(int i = 1; i < n; i++){
        if(arr[i] > largest){
            secondLargest = largest;
            largest = arr[i];
            found = true;
        }
        else if(arr[i] < largest && (!found || arr[i] > secondLargest)){
            secondLargest = arr[i];
            found = true;
        }
    }
    if(found){
        cout << secondLargest;
    }
    else{
        cout << "No second largest";
    }

    return 0;
}
```

**Sample input:** `5 10 25 40 40 15`

**Sample console output:**

```text
Enter array size: Enter array elements: 25
```

**Revision point:** Track distinct values and use a flag rather than a sentinel.

---


## Program 45 — Sorted array

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    bool sorted = true;
    for(int i = 1; i < n; i++){
        if(arr[i] < arr[i - 1]){
            sorted = false;
            break;
        }
    }
    if(sorted){
        cout << "Sorted";
    }
    else{
        cout << "Not sorted";
    }

    return 0;
}
```

**Sample input:** `4 1 2 2 3`

**Sample console output:**

```text
Enter array size: Enter array elements: Sorted
```

---


## Program 46 — Count even odd

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int even = 0, odd = 0;
    for(int i = 0; i < n; i++){
        if(arr[i] % 2 == 0){
            even++;
        }
        else{
            odd++;
        }
    }
    cout << "Even: " << even << endl;
    cout << "Odd: " << odd;

    return 0;
}
```

**Sample input:** `5 1 2 3 4 6`

**Sample console output:**

```text
Enter array size: Enter array elements: Even: 3
Odd: 2
```

---


## Program 47 — Frequency

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int target, count = 0;
    cout << "Enter target: ";
    cin >> target;
    for(int i = 0; i < n; i++){
        if(arr[i] == target){
            count++;
        }
    }
    cout << "Frequency: " << count;

    return 0;
}
```

**Sample input:** `5 1 2 2 3 2 2`

**Sample console output:**

```text
Enter array size: Enter array elements: Enter target: Frequency: 3
```

---


## Program 48 — Array palindrome

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int left = 0, right = n - 1;
    bool palindrome = true;
    while(left < right){
        if(arr[left] != arr[right]){
            palindrome = false;
            break;
        }
        left++;
        right--;
    }
    if(palindrome){
        cout << "Palindrome";
    }
    else{
        cout << "Not palindrome";
    }

    return 0;
}
```

**Sample input:** `5 1 2 3 2 1`

**Sample console output:**

```text
Enter array size: Enter array elements: Palindrome
```

---


## Program 49 — Copy array

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int copy[100];
    for(int i = 0; i < n; i++){
        copy[i] = arr[i];
    }
    for(int i = 0; i < n; i++){
        cout << copy[i] << " ";
    }

    return 0;
}
```

**Sample input:** `3 10 20 30`

**Sample console output:**

```text
Enter array size: Enter array elements: 10 20 30
```

---


## Program 50 — Move zeroes

```cpp
#include <iostream>
using namespace std;

int main(){
    int arr[100];
    int n;

    cout << "Enter array size: ";
    cin >> n;

    if(n < 1 || n > 100){
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter array elements: ";

    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }

    int write = 0;
    for(int i = 0; i < n; i++){
        if(arr[i] != 0){
            arr[write] = arr[i];
            write++;
        }
    }
    while(write < n){
        arr[write] = 0;
        write++;
    }
    for(int i = 0; i < n; i++){
        cout << arr[i] << " ";
    }

    return 0;
}
```

**Sample input:** `5 0 1 0 3 12`

**Sample console output:**

```text
Enter array size: Enter array elements: 1 3 12 0 0
```

---


## Verification

All 51 standalone implementations compiled with C++17 and executed with their displayed sample inputs. These are sample runs, not exhaustive edge-case tests.
