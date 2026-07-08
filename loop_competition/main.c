#include <iostream>
#include <limits>
#include <stdio.h>

using namespace std;

int one_liner_ex1() {
    return 100 / 4 + 100 / 30 - 100 / 60;
}
int ex1() {
    int count = 0;
    for(int i = 1; i <= 100; i++) {
        if(i % 4 == 0 || (i % 6 == 0 && i % 10  == 0)) {
            count++;
        }
    }
    return count;
}
int ex2() {
    int count = 0;
    for(int x = 1; x <= 100; x++) {
        for(int y = (x >=70) ? x+1 : 70; y <= 200; y++) {
            if(x < y && (x + y) % 7 == 0) {
                count++;
            }
        }
    }
    return count;
}
int ex3() {
    int count = 0;
    for(int a = 0; a < 100; a++) {
        for(int b = 0; b < 100; b++) {
           for(int c = 0; c < 100; c++) {
                int d = 100 - (a + b + c);
                if(d >= 0 && d < 100) {
                    count++;
                }
            }  
        } 
    }
    return count;
}

int main() {
    cout << "The answer of exercise 1 is " << ex1() <<endl;
    cout << "Calculated by one liner: The answer of exercise 1 is " <<  one_liner_ex1() <<endl;
    cout << "The answer of exercise 2 is " << ex2() << endl;
    cout << "The answer of exercise 3 is " << ex3() << endl;


}