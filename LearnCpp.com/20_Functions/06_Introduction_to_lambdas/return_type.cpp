/*
Return type deduction and trailing return types:
If return type deduction is used, a lambda’s return type is deduced from the return-statements inside the lambda, and
all return statements in the lambda must return the same type.

In the case where we’re returning different types, we have two options:
- Do explicit casts to make all the return types match.
- Explicitly specify a return type for the lambda, and let the compiler do implicit conversions.

Second option usually preferred
*/

#include <iostream>

int main()
{
    // note: explicitly specifying this returns a double
    auto divide{[](int x, int y, bool intDivision) -> double
                {
                    if (intDivision)
                        return x / y; // will do an implicit conversion of result to double
                    else
                        return static_cast<double>(x) / y;
                }};

    std::cout << divide(3, 2, true) << '\n';
    std::cout << divide(3, 2, false) << '\n';

    return 0;
}
