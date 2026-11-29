// Forward declaration tell the compiler about the existence of an identifier before
// defining the identifier.

#include <iostream>

int add(int x, int y); // forward declaration of add() (using a function declaration)
void declaration_vs_definition();

int main()
{
    std::cout << "The sum of 3 and 4 is: " << add(3, 4) << '\n'; // this works because we forward declared add() above

    declaration_vs_definition();

    return 0;
}

int add(int x, int y) // even though the body of add() isn't defined until here
{
    return x + y;
}

void declaration_vs_definition()
{

    // A declaration tells the compiler about the existence of an identifier and its associated type
    // information. Here are some examples of declarations:

    int add(int x, int y); // tells the compiler about a function named "add" that takes two int parameters and returns an int. No body!
    int x;                 // tells the compiler about an integer variable named x

    // A definition is a declaration that actually implements (for functions and types) or
    // instantiates (for variables) the identifier.
    // In C++, all definitions are declarations. Therefore int x; is both a definition
    // and a declaration.
    // Declarations that aren’t definitions are called pure declarations. Types of pure
    // declarations include forward declarations for function, variables, and types.
}
