/*
Lambdas can only access certain kinds of objects that have been defined outside the lambda. This includes:
- Objects with static (or thread local) storage duration (this includes global variables and static locals)
- Objects that are constexpr (explicitly or implicitly)

The capture clause:
The capture clause is used to (indirectly) give a lambda access to variables available in the surrounding scope that it
normally would not have access to. All we need to do is list the entities we want to access from within the lambda as
part of the capture clause. In this case, we want to give our lambda access to the value of variable search, so we add
it to the capture clause:
*/

#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>
#include <string>

int main()
{
    std::array<std::string_view, 4> arr{"apple", "banana", "walnut", "lemon"};

    std::cout << "search for: ";

    std::string search{};
    std::cin >> search;

    // Capture @search                               vvvvvv
    auto found{std::find_if(arr.begin(), arr.end(), [search](std::string_view str)
                            { return str.find(search) != std::string_view::npos; })};

    if (found == arr.end())
    {
        std::cout << "Not found\n";
    }
    else
    {
        std::cout << "Found " << *found << '\n';
    }

    return 0;
}

/*
How do captures actually work?
The captured variables of a lambda are copies of the outer scope variables, not the actual variables.
The cloned variables do not necessarily have the same type.

Lambdas look like functions, but they are objects that can be called like functions (these are called functors).
When the compiler encounters a lambda definition, it creates a custom object definition for the lambda. Each captured
variable becomes a data member of the object.
At runtime, when the lambda definition is encountered, the lambda object is instantiated, and the members of the lambda
are initialized at that point.

Captures are treated as const by defaul.
*/
