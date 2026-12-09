/*
* simple calculator program
*/
#include <iostream>

/*
* no need for "std::" anymore (thanks to this namespace thing)
*/
using namespace std;

/*
* forward declarations for add(), subtract(), etc.
* tells main.cpp that these functions are defined in another file.
*/
int add(int x, int y);
int subtract(int x, int y);
int multiply(int x, int y);
int divide(int x, int y);


int main()
{
    int choice;
    int x, y;

    // select add, subtract, multiply or divide.
    cout << "1. Add\n2. Subtract\n3. Multiply\n4. Divide\n5. Exit\n";
    cout << "Select: ";
    cin >> choice;

    // if choice 5 then exit.
    if (choice == 5)
    {
        // exit message.
        cout << "Exiting!\n";

        // exit code.
        return 0;
    }

    // enter an number.
    cout << "Enter first number: ";
    cin >> x;
    cout << "Enter second number: ";
    cin >> y;

    /*
    * base on the users choice do this.
    */
    switch (choice)
    {
    // add
    case 1:
        cout << add(x, y) << "\n";
        break;

    // subtract
    case 2:
        cout << subtract(x, y) << "\n";
        break;

    // multiply
    case 3:
        cout << multiply(x, y) << "\n";
        break;

     // divide
    case 4:
        if (y == 0)
        {
            cout << "Cannot divide by zero\n"; // you cant divide by zero idiot.
        }
        else
        {
            cout << divide(x, y) << "\n";
        }
        break;

     // if other.
    default:
        cout << "Invalid selection\n";
        break;
    }



    /*
    * prints "Hello World".
    */
    //cout << "Hello World\n";

    // exit message.
    cout << "\nExiting!\n";

    // exit code.
    return 0;
}