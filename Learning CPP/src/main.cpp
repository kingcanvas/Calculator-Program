/*
* simple calculator program
*/

/*
* forward declarations for add(), subtract(), ect.
* tells main.cpp that these functions are defined in another file.
* using header files are better then using int variableName(int x, int y); in main.cpp because the code is cleaner and easier to read this way, still works the same way tho.
*/
#include "math/add.h"
#include "math/subtract.h"
#include "math/multiply.h"
#include "math/divide.h"

#include <iostream>

/*
* no need for "std::" anymore (thanks to this namespace thing)
*/
using namespace std;

int main()
{
    int choice;
    int x, y;

    while (true)
    {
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

		// if not 1, 2, 3 or 4 then invalid selection.
        if (choice >= 1 && choice <= 4)
        {
			// breaks out of the loop.
            break;
        }

        cout << "Invalid selection\n\n";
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
