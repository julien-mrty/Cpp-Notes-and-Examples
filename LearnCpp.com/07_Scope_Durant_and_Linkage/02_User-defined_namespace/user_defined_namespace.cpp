/*
Defining your own namespaces:
C++ allows us to define our own namespaces via the namespace keyword. Namespaces that you create in your own programs
are casually called user-defined namespaces (though it would be more accurate to call them program-defined namespaces).
*/
#include <iostream>

namespace Foo // define a namespace named Foo
{
    // This doSomething() belongs to namespace Foo
    int doSomething(int x, int y)
    {
        return x + y;
    }
}

namespace Goo // define a namespace named Goo
{
    // This doSomething() belongs to namespace Goo
    int doSomething(int x, int y)
    {
        return x - y;
    }
}

int main()
{
    std::cout << Foo::doSomething(4, 3) << '\n'; // use the doSomething() that exists in namespace Foo
    std::cout << Goo::doSomething(4, 3) << '\n'; // use the doSomething() that exists in namespace Goo
    return 0;
}

// Using the scope resolution operator with no name prefix
void print() // this print() lives in the global namespace
{
    std::cout << " there\n";
}

namespace Foo
{
    void print() // this print() lives in the Foo namespace
    {
        std::cout << "Hello";
    }
}

int main2()
{
    Foo::print(); // call print() in Foo namespace
    ::print();    // call print() in global namespace (same as just calling print() in this case)

    return 0;
}

/*
Identifier resolution from within a namespace:
If an identifier inside a namespace is used and no scope resolution is provided, the compiler will first try to find a
matching declaration in that same namespace. If no matching identifier is found, the compiler will then check each
containing namespace in sequence to see if a match is found, with the global namespace being checked last.
*/

// Nested namespaces:
// Namespaces can be nested inside other namespaces. For example:

// Namespace aliases:
namespace Foo::Goo
{
    int add(int x, int y)
    {
        return x + y;
    }
}

namespace Active = Foo::Goo; // active now refers to Foo::Goo
