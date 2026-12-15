// ==========================================
// Day 01 - C++ Foundations and Array Practice
// AI Engineer Journey | Harsh Kumar
// Reference implementation; rewrite independently.
// ==========================================
#include <iostream>
#include <vector>
#include <cassert>
#include <cmath>
#include <utility>

// Program 1: Swap using a temporary variable
void swap_numbers(int& a, int& b) {
    int temp = a; 
    a = b; 
    b = temp;
}

// Program 2: Celsius to Fahrenheit
 double fahrenheit(double c) {
     return c * 9.0 / 5.0 + 32.0;
    }

// Program 3: Percentage (five subjects, each out of 100)
double percentage(const std::vector<double>& marks) {
    double total = 0;
    for (double mark : marks) total += mark;
    return total / 5.0; // precondition: exactly five valid marks
}

// Program 4: LC 1480
class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {

        for (int i = 1; i < nums.size(); i++) {
            nums[i] = nums[i] + nums[i - 1];
        }

        return nums;
    }
};

// Program 5: LC 485, indexed loop

class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int count = 0;
        int maxCount = 0;

        for (int num : nums) {
            if (num == 1) {
                count++;
                maxCount = max(maxCount, count);
            } else {
                count = 0;
            }
        }

        return maxCount;
    }
};
