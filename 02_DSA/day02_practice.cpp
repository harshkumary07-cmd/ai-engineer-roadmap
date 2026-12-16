#include <iostream>
#include <utility>
using namespace std;

// Reference implementations. Assume valid numeric input.
long long add(int a,int b){return 1LL*a+b;}
long long add(int a,int b,int c){return 1LL*a+b+c;}
double add(double a,double b){return a+b;}
int largest(int a,int b,int c){return a>=b&&a>=c?a:b>=c?b:c;}
bool isEven(int n){return n%2==0;}
long long factorial(int n){long long f=1;for(int i=1;i<=n;i++)f*=i;return f;}
bool isPrime(int n){if(n<=1)return false;for(int i=2;i<=n/i;i++)if(n%i==0)return false;return true;}
long long reverseNumber(int n){long long r=0;while(n){r=r*10+n%10;n/=10;}return r;}
bool isPalindrome(int n){return n>=0&&n==reverseNumber(n);}
void swapValue(int a,int b){swap(a,b);cout<<"Inside value: "<<a<<" "<<b<<"\n";}
void swapReference(int &a,int &b){swap(a,b);}
void fibonacci(int n){long long a=0,b=1;for(int i=0;i<n;i++){cout<<a<<" ";if(i<n-1){long long next=a+b;a=b;b=next;}}}
void printPattern(int n){for(int i=0;i<n;i++){for(int j=0;j<=i;j++)cout<<"* ";cout<<"\n";}}
bool readArray(int a[],int &n){if(!(cin>>n)||n<1||n>100)return false;for(int i=0;i<n;i++)if(!(cin>>a[i]))return false;return true;}
void display(const int a[],int n){for(int i=0;i<n;i++)cout<<a[i]<<" ";}
int linearSearch(const int a[],int n,int target){for(int i=0;i<n;i++)if(a[i]==target)return i;return -1;}
void modify(int a[],int n){for(int i=0;i<n;i++)a[i]*=2;}

// Program 01: Array analysis
void program01() {
    int n,a[100];
    cin>>n;
    if(n<1||n>100)return;
    for(int i=0;i<n;i++)cin>>a[i];
    long long sum=0;
    int hi=a[0],lo=a[0];
    for(int i=0;i<n;i++) {
        sum+=a[i];
        if(a[i]>hi)hi=a[i];
        if(a[i]<lo)lo=a[i];
    }
    cout<<sum<<" "<<hi<<" "<<lo;
}

// Program 02: Even or odd
void program02() {
    int n;
    cin>>n;
    cout<<(n%2==0?"Even":"Odd");
}

// Program 03: Positive negative zero
void program03() {
    int n;
    cin>>n;
    if(n>0)cout<<"Positive";
    else if(n<0)cout<<"Negative";
    else cout<<"Zero";
}

// Program 04: Largest of three
void program04() {
    int a,b,c;
    cin>>a>>b>>c;
    if(a>=b&&a>=c)cout<<a;
    else if(b>=a&&b>=c)cout<<b;
    else cout<<c;
}

// Program 05: Leap year
void program05() {
    int a;
    cin>>a;
    cout<<((a%400==0||(a%4==0&&a%100!=0))?"Leap":"Not leap");
}

// Program 06: Valid triangle
void program06() {
    int a,b,c;
    cin>>a>>b>>c;
    cout<<((a>0&&b>0&&c>0&&1LL*a+b>c&&1LL*b+c>a&&1LL*c+a>b)?"Valid":"Invalid");
}

// Program 07: Calculator
void program07() {
    double a,b;
    char op;
    cin>>a>>op>>b;
    switch(op) {
        case '+':cout<<a+b;
        break;
        case '-':cout<<a-b;
        break;
        case '*':cout<<a*b;
        break;
        case '/':if(b==0)cout<<"Division by zero";
        else cout<<a/b;
        break;
        default:cout<<"Invalid operator";
    }
}

// Program 08: Vowel or consonant
void program08() {
    char c;
    cin>>c;
    switch(c) {
        case 'a':case 'e':case 'i':case 'o':case 'u':case 'A':case 'E':case 'I':case 'O':case 'U':cout<<"Vowel";
        break;
        default:cout<<(((c>='a'&&c<='z')||(c>='A'&&c<='Z'))?"Consonant":"Invalid");
    }
}

// Program 09: Largest using ternary
void program09() {
    int a,b,c;
    cin>>a>>b>>c;
    cout<<(a>=b?(a>=c?a:c):(b>=c?b:c));
}

// Program 10: Print 1 to N
void program10() {
    int n;
    cin>>n;
    for(long long i=1;i<=n;i++)cout<<i<<" ";
}

// Program 11: Print N to 1
void program11() {
    int n;
    cin>>n;
    for(int i=n;i>=1;i--)cout<<i<<" ";
}

// Program 12: Even and odd numbers
void program12() {
    int n;
    cin>>n;
    cout<<"Even: ";
    for(long long i=2;i<=n;i+=2)cout<<i<<" ";
    cout<<"\nOdd: ";
    for(long long i=1;i<=n;i+=2)cout<<i<<" ";
}

// Program 13: Sum natural numbers
void program13() {
    int n;
    cin>>n;
    long long sum=0;
    for(long long i=1;i<=n;i++)sum+=i;
    cout<<sum;
}

// Program 14: Multiplication table
void program14() {
    int n;
    cin>>n;
    for(int i=1;i<=10;i++)cout<<n<<"*"<<i<<"="<<1LL*n*i<<"\n";
}

// Program 15: Factorial
void program15() {
    int n;
    cin>>n;
    if(n<0||n>20) {
        cout<<"Invalid";
        return;
    }
    long long fact=1;
    for(int i=1;i<=n;i++)fact*=i;
    cout<<fact;
}

// Program 16: Count digits
void program16() {
    int n;
    cin>>n;
    int count=0;
    do {
        n/=10;
        count++;
    }
    while(n!=0);
    cout<<count;
}

// Program 17: Sum digits
void program17() {
    int n;
    cin>>n;
    if(n<0)return;
    int sum=0;
    while(n) {
        sum+=n%10;
        n/=10;
    }
    cout<<sum;
}

// Program 18: Reverse number
void program18() {
    int n;
    cin>>n;
    long long rev=0;
    while(n) {
        rev=rev*10+n%10;
        n/=10;
    }
    cout<<rev;
}

// Program 19: Palindrome number
void program19() {
    int n;
    cin>>n;
    int original=n;
    long long rev=0;
    while(n) {
        rev=rev*10+n%10;
        n/=10;
    }
    cout<<(original>=0&&original==rev?"Palindrome":"Not palindrome");
}

// Program 20: Prime number
void program20() {
    int n;
    cin>>n;
    bool prime=n>1;
    for(int i=2;i<=n/i;i++) {
        if(n%i==0) {
            prime=false;
            break;
        }
    }
    cout<<(prime?"Prime":"Not prime");
}

// Program 21: Fibonacci series
void program21() {
    int n;
    cin>>n;
    if(n<1||n>92)return;
    long long a=0,b=1;
    for(int i=0;i<n;i++) {
        cout<<a<<" ";
        if(i<n-1) {
            long long next=a+b;
            a=b;
            b=next;
        }
    }
}

// Program 22: Rectangle pattern
void program22() {
    int r,c;
    cin>>r>>c;
    for(int i=0;i<r;i++) {
        for(int j=0;j<c;j++)cout<<"* ";
        cout<<"\n";
    }
}

// Program 23: Triangle pattern
void program23() {
    int n;
    cin>>n;
    for(int i=0;i<n;i++) {
        for(int j=0;j<=i;j++)cout<<"* ";
        cout<<"\n";
    }
}

// Program 24: Inverted triangle
void program24() {
    int n;
    cin>>n;
    for(int i=n;i>0;i--) {
        for(int j=0;j<i;j++)cout<<"* ";
        cout<<"\n";
    }
}

// Program 25: Addition function
void program25() {
    int a,b;
    cin>>a>>b;
    cout<<add(a,b);
}

// Program 26: Maximum function
void program26() {
    int a,b,c;
    cin>>a>>b>>c;
    cout<<largest(a,b,c);
}

// Program 27: Boolean even function
void program27() {
    int n;
    cin>>n;
    cout<<(isEven(n)?"Even":"Odd");
}

// Program 28: Factorial function
void program28() {
    int n;
    cin>>n;
    if(n>=0&&n<=20)cout<<factorial(n);
    else cout<<"Invalid";
}

// Program 29: Prime function
void program29() {
    int n;
    cin>>n;
    cout<<(isPrime(n)?"Prime":"Not prime");
}

// Program 30: Reverse function
void program30() {
    int n;
    cin>>n;
    cout<<reverseNumber(n);
}

// Program 31: Palindrome function
void program31() {
    int n;
    cin>>n;
    cout<<(isPalindrome(n)?"Palindrome":"Not palindrome");
}

// Program 32: Swap value and reference
void program32() {
    int a=10,b=20;
    swapValue(a,b);
    cout<<"After value: "<<a<<" "<<b<<"\n";
    swapReference(a,b);
    cout<<"After reference: "<<a<<" "<<b;
}

// Program 33: Fibonacci function
void program33() {
    int n;
    cin>>n;
    if(n>=1&&n<=92)fibonacci(n);
}

// Program 34: Pattern function
void program34() {
    int n;
    cin>>n;
    printPattern(n);
}

// Program 35: Overloading
void program35() {
    cout<<add(10,20)<<"\n"<<add(10,20,30)<<"\n"<<add(2.5,3.7);
}

// Program 36: Input and display array
void program36() {
    int a[100],n;
    if(!readArray(a,n))return;
    display(a,n);
}

// Program 37: Insert element
void program37() {
    int a[100]= {
        10,20,30,40,50
    }
    ,n=5,index,value;
    cin>>index>>value;
    if(index<0||index>n)return;
    for(int i=n;i>index;i--)a[i]=a[i-1];
    a[index]=value;
    n++;
    display(a,n);
}

// Program 38: Delete element
void program38() {
    int a[100]= {
        10,20,30,40,50
    }
    ,n=5,index;
    cin>>index;
    if(index<0||index>=n)return;
    for(int i=index;i<n-1;i++)a[i]=a[i+1];
    n--;
    display(a,n);
}

// Program 39: Linear search
void program39() {
    int a[]= {
        15,8,23,4,19
    }
    ,target;
    cin>>target;
    cout<<linearSearch(a,5,target);
}

// Program 40: Reverse array
void program40() {
    int a[100],n;
    if(!readArray(a,n))return;
    int l=0,r=n-1;
    while(l<r) {
        swap(a[l],a[r]);
        l++;
        r--;
    }
    display(a,n);
}

// Program 41: Modify array in function
void program41() {
    int a[]= {
        10,20,30
    }
    ;
    modify(a,3);
    display(a,3);
}

// Program 42: Largest element
void program42() {
    int a[100],n;
    if(!readArray(a,n))return;
    int hi=a[0];
    for(int i=1;i<n;i++)if(a[i]>hi)hi=a[i];
    cout<<hi;
}

// Program 43: Smallest element
void program43() {
    int a[100],n;
    if(!readArray(a,n))return;
    int lo=a[0];
    for(int i=1;i<n;i++)if(a[i]<lo)lo=a[i];
    cout<<lo;
}

// Program 44: Second largest distinct
void program44() {
    int a[100],n;
    if(!readArray(a,n))return;
    int hi=a[0],second=0;
    bool found=false;
    for(int i=1;i<n;i++) {
        if(a[i]>hi) {
            second=hi;
            hi=a[i];
            found=true;
        }
        else if(a[i]<hi&&(!found||a[i]>second)) {
            second=a[i];
            found=true;
        }
    }
    if(found)cout<<second;
    else cout<<"No second largest";
}

// Program 45: Sorted array
void program45() {
    int a[100],n;
    if(!readArray(a,n))return;
    bool sorted=true;
    for(int i=1;i<n;i++)if(a[i]<a[i-1]) {
        sorted=false;
        break;
    }
    cout<<(sorted?"Sorted":"Not sorted");
}

// Program 46: Count even odd
void program46() {
    int a[100],n;
    if(!readArray(a,n))return;
    int even=0;
    for(int i=0;i<n;i++)if(a[i]%2==0)even++;
    cout<<even<<" "<<n-even;
}

// Program 47: Frequency
void program47() {
    int a[100],n,target;
    if(!readArray(a,n))return;
    cin>>target;
    int count=0;
    for(int i=0;i<n;i++)if(a[i]==target)count++;
    cout<<count;
}

// Program 48: Array palindrome
void program48() {
    int a[100],n;
    if(!readArray(a,n))return;
    bool ok=true;
    for(int l=0,r=n-1;l<r;l++,r--)if(a[l]!=a[r]) {
        ok=false;
        break;
    }
    cout<<(ok?"Palindrome":"Not palindrome");
}

// Program 49: Copy array
void program49() {
    int a[100],b[100],n;
    if(!readArray(a,n))return;
    for(int i=0;i<n;i++)b[i]=a[i];
    display(b,n);
}

// Program 50: Move zeroes
void program50() {
    int a[100],n;
    if(!readArray(a,n))return;
    int write=0;
    for(int i=0;i<n;i++)if(a[i]!=0)a[write++]=a[i];
    while(write<n)a[write++]=0;
    display(a,n);
}

int main() {
    int choice;
    cout << "Enter program number (1–50): ";
    if (!(cin >> choice)) return 1;
    switch(choice) {
        case 1: program01(); break;
        case 2: program02(); break;
        case 3: program03(); break;
        case 4: program04(); break;
        case 5: program05(); break;
        case 6: program06(); break;
        case 7: program07(); break;
        case 8: program08(); break;
        case 9: program09(); break;
        case 10: program10(); break;
        case 11: program11(); break;
        case 12: program12(); break;
        case 13: program13(); break;
        case 14: program14(); break;
        case 15: program15(); break;
        case 16: program16(); break;
        case 17: program17(); break;
        case 18: program18(); break;
        case 19: program19(); break;
        case 20: program20(); break;
        case 21: program21(); break;
        case 22: program22(); break;
        case 23: program23(); break;
        case 24: program24(); break;
        case 25: program25(); break;
        case 26: program26(); break;
        case 27: program27(); break;
        case 28: program28(); break;
        case 29: program29(); break;
        case 30: program30(); break;
        case 31: program31(); break;
        case 32: program32(); break;
        case 33: program33(); break;
        case 34: program34(); break;
        case 35: program35(); break;
        case 36: program36(); break;
        case 37: program37(); break;
        case 38: program38(); break;
        case 39: program39(); break;
        case 40: program40(); break;
        case 41: program41(); break;
        case 42: program42(); break;
        case 43: program43(); break;
        case 44: program44(); break;
        case 45: program45(); break;
        case 46: program46(); break;
        case 47: program47(); break;
        case 48: program48(); break;
        case 49: program49(); break;
        case 50: program50(); break;
        default: cout << "Invalid choice";
    }
    cout << "\n";
    return 0;
}
