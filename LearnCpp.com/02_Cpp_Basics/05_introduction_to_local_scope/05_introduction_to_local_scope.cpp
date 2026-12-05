/*
2 types of variables:
- local
- global

Lifetime: runtime property
Scope: compile time property

An identifier’s scope determines where an identifier can be accessed within the source code.
An identifier’s lifetime is the actual time between its creation and destruction.

Local variables are destroyed at the end of their scope (ex: end of the function).
Parameters of a function are considered to be local variables. Only belongs to the function scope
Variables are destroyed in the opposite order of their creation.

What happens when an object is destroyed?
It becomes invalid. For class type object, a special function called destrucstor is invoked.
Any use of on object after it is destroyed will result in undefined behavior.
At some point after destruction, the memory used by the object will be deallocated (freed up for reuse).
*/

// Temporary object:
#include <iostream>

int getValueFromUser()
{
    std::cout << "Enter an integer: ";
    int input{};
    std::cin >> input;

    return input; // return the value of input back to the caller
}

int main()
{
    std::cout << getValueFromUser() << '\n'; // where does the returned value get stored?
    // The return value is stored in a temporary object

    return 0;
}

/*
Return by value returns a temporary object (that holds a copy of the return value) to the caller.
Temporary objects are destroyed at the end of the full expression in which they are created. This means temporary objects
are always destroyed before the next statement executes.

In modern C++ (especially since C++17), the compiler has many tricks to avoid generating temporaries. For example, when we
use a return value to initialize a variable, this would normally result in the creation of a temporary holding the return
value, and then using the temporary to initialize the variable. However, in modern C++, the compiler will often skip
creating the temporary and just initialize the variable directly with the return value.
*/
