# ==========================================
# Day 02 - Variables and Data Types
# AI Engineer Roadmap
# Author: Harsh Kumar
# ==========================================


# ------------------------------------------
# Program 1 : Student Information
# ------------------------------------------
name = "Harsh Kumar"
age = 21
college = "Chandigarh University"
cgpa = 8.1
print("Name : ", name)
print("Age : ", age)
print("College : ", college)
print("CGPA : ", cgpa)
print()

# ------------------------------------------
# Program 2 : Data Types
# ------------------------------------------

name = "Harsh Kumar"
age = 21
cgpa = 8.1
is_student = True

print("Name :", name)
print("Age :", age)
print("CGPA :", cgpa)
print("Student :", is_student)

# ------------------------------------------
# Program 3 : Type Checking
# ------------------------------------------

name = "Harsh Kumar"
age = 21
cgpa = 8.1
is_student = True

print("Name Data Type :", type(name))
print("Age Data Type :", type(age))
print("CGPA Data Type :", type(cgpa))
print("Student Data Type :", type(is_student))

# ------------------------------------------
# Program 4 : User Input
# ------------------------------------------
name = input("enter your name : ")
age = int(input("enter your age : "))
college = input("enter your college name : ")
cgpa = float(input("enter your cgpa : "))

print("Student Information")
print("Name : ", name)
print("Age : ", age)
print("College : ", college)
print("CGPA : ", cgpa)

# ------------------------------------------
# Program 5 : Type Conversion
# ------------------------------------------

age = input("Enter your age : ")

print()
print("Before Conversion")
print("Value :", age)
print("Data Type :", type(age))

age = int(age)

print()
print("After Conversion")
print("Value :", age)
print("Data Type :", type(age))

print()
print("Age after 5 years :", age + 5)

# ------------------------------------------
# Program 6 : Variable Swapping
# ------------------------------------------

a = 10
b = 20

print("Before Swapping")
print("a =", a)
print("b =", b)

temp = a
a = b
b = temp

print()

print("After Swapping")
print("a =", a)
print("b =", b)

# ------------------------------------------
# Method 2 : Swapping without using temporary variable
# ------------------------------------------
a = 10
b = 20

a, b = b, a

print(a)
print(b)
