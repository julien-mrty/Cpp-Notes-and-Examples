#include <iostream>

void print(int x, int y)
{
    std::cout << x << y << "\n";
}

int main()
{
    int i = 0;
    print(++i + 1, ++i);
    return 0;
}

/*
Right-to-left argument evaluation, is the standard calling convention for x86-64 on
Linux (the System V AMD64 ABI).
The initialization of a parameter, including every associated value computation and side effect,
is indeterminately sequenced with respect to that of any other parameter. The only guarantee
(which was added in C++17) is that once an expression is selected for evaluation, it is evaluated
fully before moving onto the next one. For example, if we have foo(a(b()), c()), and b() is evaluated
first, then a() is guaranteed to be evaluated next.
*/
