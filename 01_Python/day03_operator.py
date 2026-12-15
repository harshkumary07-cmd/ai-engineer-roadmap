# Day 3 - Python Operators


# 1. Arithmetic Operators

a = 10
b = 3

print("Arithmetic Operators")

print("Addition:", a + b)
print("Subtraction:", a - b)
print("Multiplication:", a * b)
print("Division:", a / b)
print("Floor Division:", a // b)
print("Modulus:", a % b)
print("Exponentiation:", a ** b)


# 2. Comparison Operators

x = 10
y = 5

print("\nComparison Operators")

print("Equal:", x == y)
print("Not Equal:", x != y)
print("Greater Than:", x > y)
print("Less Than:", x < y)
print("Greater Than or Equal:", x >= y)
print("Less Than or Equal:", x <= y)


# 3. Assignment Operators

number = 10

print("\nAssignment Operators")

number += 5
print("After += :", number)

number -= 3
print("After -= :", number)

number *= 2
print("After *= :", number)

number /= 4
print("After /= :", number)


# 4. Logical Operators

age = 21
has_id = True

print("\nLogical Operators")

print("AND:", age >= 18 and has_id)
print("OR:", age < 18 or has_id)
print("NOT:", not has_id)