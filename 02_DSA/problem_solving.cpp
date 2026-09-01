#include <iostream>
using namespace std;

int main() {
    int num;
    cout<<"enter a number: ";
    cin>>num;
    if(num % 2 == 0){
        cout<<num<<" is a even number"<<endl;
    }else {
        cout<<num<<" is a odd number"<<endl;
    }
    return 0;
}

#include <iostream>
using namespace std;

int main() {
    int a,b,c;
    cout<<"Enter three numbers: ";
    cin>>a>>b>>c;
    if(a > b && a > c){
        cout<<a<<" is the largest number"<<endl;
    }else if(b > c){   
        cout<<b<<" is the largest number"<<endl;
    }else {
        cout<<c<<" is the largest number"<<endl;
    }
    return 0;
}

#include <iostream>
using namespace std;

int main() {
    int num;
    int digit = 0;
    cout<<"Enter a number: ";
    cin>>num;
    while(num != 0){
        num = num % 10;
        num = num / 10;
        digit++;
    }
    cout<<"The number of digits in the number is: "<<digit<<endl;
    return 0;
}

/*while(num != 0) {
    num = num / 10;       for digits we can directly use num = num / 10; and increment digit by 1
    digit++;
}*/

#include <iostream>
using namespace std;

int main() {
    int num;
    cout<<"Enter a number: ";
    cin>>num;
    int digit;
    int sum = 0;
    while(num != 0){
        digit = num % 10;                                            
        sum = sum + digit;
        num = num / 10;
    }
    cout<<"The sum of number is: "<<sum<<endl;
    return 0;
}

#include <iostream>
using namespace std;

int main() {
    int num;
    cout<<"Enter a number: ";
    cin>>num;
    int digit;
    int rev = 0;
    while(num != 0){
        digit = num % 10; // rmeoving the last digit from the number
        rev = rev * 10 + digit; // rev is multiplied by 10 to shift the digits to the left and then add the last digit to rev
        num = num / 10;// removing the last digit from the number
    }
    cout<<"The reverse of the number is: "<<rev<<endl;
    
    return 0;
}

//time complexity is O(1) for operation but for whiole loop it is O(n) where n is the number of digits in the number.