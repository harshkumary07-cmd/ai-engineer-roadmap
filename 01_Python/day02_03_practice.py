"""Days 02–03 Python practice runner (reference implementations).
Enter a program number from 1 to 15, then supply the sample input.
These examples are not evidence of independent learning.
"""

# Program 01: Check Even or Odd
def program_01():
    number = int(input())

    if number % 2 == 0:
        print("Even")
    else:
        print("Odd")


# Program 02: Find Largest of Three Numbers
def program_02():
    a, b, c = map(int, input().split())

    if a >= b and a >= c:
        largest = a
    elif b >= a and b >= c:
        largest = b
    else:
        largest = c

    print(largest)


# Program 03: Check Leap Year
def program_03():
    year = int(input())

    if year <= 0:
        print("Invalid year")
    elif (year % 400 == 0) or (year % 4 == 0 and year % 100 != 0):
        print("Leap year")
    else:
        print("Not a leap year")


# Program 04: Grade a Student
def program_04():
    marks = int(input())

    if marks < 0 or marks > 100:
        print("Invalid marks")
    elif marks >= 90:
        print("A")
    elif marks >= 75:
        print("B")
    elif marks >= 60:
        print("C")
    elif marks >= 40:
        print("D")
    else:
        print("Fail")


# Program 05: Multiplication Table
def program_05():
    n = int(input())

    for i in range(1, 11):
        print(f"{n} * {i} = {n * i}")


# Program 06: Calculate Factorial
def program_06():
    n = int(input())

    if n < 0:
        print("Invalid input")
    else:
        factorial = 1

        for i in range(1, n + 1):
            factorial *= i

        print(factorial)


# Program 07: Count Digits of an Integer
def program_07():
    n = abs(int(input()))
    count = 0

    if n == 0:
        count = 1
    else:
        while n > 0:
            n //= 10
            count += 1

    print(count)


# Program 08: Print First N Fibonacci Terms
def program_08():
    n = int(input())

    if n < 0:
        print("Invalid input")
    else:
        a = 0
        b = 1

        for i in range(n):
            if i > 0:
                print(" ", end="")
            print(a, end="")

            next_term = a + b
            a = b
            b = next_term

        print()


# Program 09: Check a String Palindrome
def program_09():
    text = input()
    left = 0
    right = len(text) - 1
    is_palindrome = True

    while left < right:
        if text[left] != text[right]:
            is_palindrome = False
            break

        left += 1
        right -= 1

    if is_palindrome:
        print("Palindrome")
    else:
        print("Not palindrome")


# Program 10: Calculate List Sum, Minimum and Maximum
def program_10():
    nums = list(map(int, input().split()))

    if not nums:
        print("Empty list")
    else:
        total = 0
        smallest = nums[0]
        largest = nums[0]

        for num in nums:
            total += num

            if num < smallest:
                smallest = num

            if num > largest:
                largest = num

        print("Sum:", total)
        print("Minimum:", smallest)
        print("Maximum:", largest)


# Program 11: Find Second Largest Distinct Element
def program_11():
    nums = list(map(int, input().split()))

    if not nums:
        print("No second largest")
    else:
        largest = nums[0]
        second_largest = None

        for i in range(1, len(nums)):
            num = nums[i]
            if num > largest:
                second_largest = largest
                largest = num
            elif num < largest:
                if second_largest is None or num > second_largest:
                    second_largest = num

        if second_largest is None:
            print("No second largest")
        else:
            print(second_largest)


# Program 12: Count Frequencies Using a Dictionary
def program_12():
    nums = list(map(int, input().split()))
    frequency = {}

    for num in nums:
        frequency[num] = frequency.get(num, 0) + 1

    for num, count in frequency.items():
        print(num, count)


# Program 13: Remove Duplicates Preserving Order
def program_13():
    nums = list(map(int, input().split()))
    seen = set()
    unique = []

    for num in nums:
        if num not in seen:
            seen.add(num)
            unique.append(num)

    print(*unique)


# Program 14: Function-Based Calculator
def program_14():
    def calculate(a, b, operator):
        if operator == "+":
            return a + b
        elif operator == "-":
            return a - b
        elif operator == "*":
            return a * b
        elif operator == "/":
            if b == 0:
                return "Cannot divide by zero"
            return a / b
        else:
            return "Invalid operator"


    a, b = map(float, input().split())
    operator = input().strip()

    result = calculate(a, b, operator)
    print(result)


# Program 15: Student Marks Summary — Mini Project
def program_15():
    def calculate_summary(marks):
        total = 0

        for mark in marks:
            total += mark

        percentage = total / len(marks)
        return total, percentage


    def calculate_grade(percentage):
        if percentage >= 90:
            return "A"
        elif percentage >= 75:
            return "B"
        elif percentage >= 60:
            return "C"
        elif percentage >= 40:
            return "D"
        return "Fail"


    name = input().strip()
    marks = list(map(int, input().split()))

    if not name or len(marks) != 5 or any(mark < 0 or mark > 100 for mark in marks):
        print("Invalid student data")
    else:
        total, percentage = calculate_summary(marks)
        grade = calculate_grade(percentage)

        print("Student:", name)
        print("Total:", total)
        print(f"Percentage: {percentage:.2f}%")
        print("Grade:", grade)


def main():
    programs = {
        1: program_01,
        2: program_02,
        3: program_03,
        4: program_04,
        5: program_05,
        6: program_06,
        7: program_07,
        8: program_08,
        9: program_09,
        10: program_10,
        11: program_11,
        12: program_12,
        13: program_13,
        14: program_14,
        15: program_15,
    }

    print("Enter program number (1-15):")
    try:
        choice = int(input())
    except ValueError:
        print("Invalid program number")
        return

    if choice in programs:
        programs[choice]()
    else:
        print("Invalid program number")


if __name__ == "__main__":
    main()
