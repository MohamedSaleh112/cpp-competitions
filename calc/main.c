#include <iostream>
#include <limits>
#include <cmath>
#include <iomanip>
 
using namespace std;
 
static void read_two_numbers(double& num1, double& num2) {
    while(true) {
        cout << "Enter 2 numbers: \n";
        cin >> num1 >> num2;
        if(!cin.fail()) {
            break;
        }
        cout << "Invalid input. Try again.\n";
        cin.clear(); // reset failbit
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); //skip bad input
    }
}
 
static void read_op(char& op) {
    while(true) {
        cout << "Enter Operation: (+, -, *, /)\n";
        cin >> op;
        if(op == '+' || op == '*' || op == '-' || op == '/') {
            break;
        }
        cout << "Operation invalid. Try again\n";
        cin.clear(); // reset failbit
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); //skip bad input
    }
}
 
static void compute_result(const double& num1, const double& num2, char op) {
    cout << fixed << setprecision(6);
    
    switch (op) {
    case '+':
        cout << "The result of " << num1 << " + " << num2 << " is " 
             << num1 + num2 << endl;
        break;
 
    case '-':
        cout << "The result of " << num1 << " - " << num2 << " is " 
             << num1 - num2 << endl;
        break;
    
    case '*':
        cout << "The result of " << num1 << " * " << num2 << " is " 
             << num1 * num2 << endl;
        break;
 
    case '/':
        cout << "The result of " << num1 << " / " << num2 << " is " 
             << num1 / num2 << endl;
        break;
    }
}
 
int main() {
    double num1 = 0, num2 = 0;
    char op = '0';
 
    while(true) {
        while(true) {
            read_two_numbers(num1, num2);
            read_op(op);
            
            if(op == '/' && fabs(num2) < 1e-9) {
                cout << "Can't divide by zero. Retry\n";
                continue;
            }
            break;
        }
        
        compute_result(num1, num2, op);
        
        char cont;
        while(true) {
            cout << "Continue? (y/n)\n";
            cin >> cont;
            if(cont == 'y' || cont == 'n') {
                break;
            }
            cout << "Invalid input. Retry\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        if(cont == 'n') {
            break;
        }
    }
    
    return 0;
}
