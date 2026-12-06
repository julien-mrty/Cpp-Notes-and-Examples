/*
Generic lambdas and static variables:
In lesson 11.7 -- Function template instantiation, we discussed that when a function template contains a static local
variable, each function instantiated from that template will receive its own independent static local variable. This
may cause issues if that is not expected.

Generic lambdas work the same way: a unique lambda will be generated for each different type that auto resolves to.
*/

#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

int main()
{
    // Print a value and count how many times @print has been called.
    auto print{
        [](auto value)
        {
            static int callCount{0};
            std::cout << callCount++ << ": " << value << '\n';
        }};

    print("hello"); // 0: hello
    print("world"); // 1: world

    print(1); // 0: 1
    print(2); // 1: 2

    print("ding dong"); // 2: ding dong

    return 0;
}
