#include <iostream>
#include <string>

// returns a lambda
auto makeWalrus(const std::string &name)
{
    // Capture name by reference and return the lambda.
    return [&]()
    {
        std::cout << "I am a walrus, my name is " << name << '\n'; // Undefined behavior
    };
}

int main()
{
    // Create a new walrus whose name is Roofus.
    // sayName is the lambda returned by makeWalrus.
    auto sayName{makeWalrus("Roofus")};

    // Call the lambda function that makeWalrus returned.
    sayName();

    return 0;
}

/*
The call to makeWalrus() creates a temporary std::string from the string literal "Roofus". The lambda in makeWalrus()
captures the temporary string by reference. The temporary string dies at the end of the full expression containing the
call to makeWalrus(), but the lambda sayName still references it past that point. Thus, when we call sayName, the
dangling reference is accessed, causing undefined behavior.

Note that this also happens if "Roofus" is passed to makeWalrus() by value. Parameter name dies at the end of
makeWalrus(), and the lambda is left holding a dangling reference.
*/
