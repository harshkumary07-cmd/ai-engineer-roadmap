# Day 01 - Linear regression from scratch (synthetic data)
x = [1, 2, 3, 4]
y = [45, 50, 60, 70]
x_mean = sum(x) / len(x)
y_mean = sum(y) / len(y)
numerator = sum((a-x_mean)*(b-y_mean) for a,b in zip(x,y))
denominator = sum((a-x_mean)**2 for a in x)
m = numerator / denominator
b = y_mean - m*x_mean
prediction = m*5+b
actual = 80
print("Slope:", m, "Intercept:", b)
print("Prediction:", prediction, "Actual:", actual)
print("Held-out absolute error:", abs(actual-prediction))
print("Baseline absolute error:", abs(actual-y_mean))
