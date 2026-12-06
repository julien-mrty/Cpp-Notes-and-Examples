/*
Lambdas are anonymous functions

A lambda expression (also called a lambda or closure) allows us to define an anonymous function inside another function.
The nesting is important, as it allows us both to avoid namespace naming pollution, and to define the function as close
to where it is used as possible (providing additional context).

Use cases:
Lambdas are preferred over normal functions when we need a trivial, one-off function to pass as an argument to some
other function.
Lambdas don’t replace regular functions for all cases. Prefer regular functions for non-trivial and reusable cases.


The syntax for lambdas is one of the weirder things in C++, and takes a bit of getting used to. Lambdas take the form:

[ captureClause ] ( parameters ) -> returnType
{
    statements;
}

- The capture clause can be empty if no captures are needed.
- The parameter list can be empty if no parameters are required. It can also be omitted entirely unless a return type
  is specified.
- The return type is optional, and if omitted, auto will be assumed (thus using type deduction used to determine the
  return type). While we previously noted that type deduction for function return types should be avoided, in this
  context, it’s fine to use (because these functions are typically so trivial).
*/

/*
Type of a lambda:

However, writing a lambda in the same line as it’s used can sometimes make code harder to read. Much like we can
initialize a variable with a literal value (or a function pointer) for use later, we can also initialize a lambda
variable with a lambda definition and then use it later.
*/

#include <algorithm>
#include <array>
#include <string_view>

int main()
{
    constexpr std::array<std::string_view, 4> array{"apple", "banana", "walnut", "lemon"};

    // Bad: We have to read the lambda to understand what's happening.
    return std::all_of(array.begin(), array.end(), [](int i)
                       { return ((i % 2) == 0); });

    // Good: Instead, we can store the lambda in a named variable and pass it to the function.
    auto isEven{
        [](int i)
        {
            return (i % 2) == 0;
        }};

    return std::all_of(array.begin(), array.end(), isEven);
}

/*
For more depth:
In actuality, lambdas aren’t functions (which is part of how they avoid the limitation of C++ not supporting nested
functions). They’re a special kind of object called a functor. Functors are objects that contain an overloaded
operator() that make them callable like a function.
*/

/*
Even if we don't know the return type of a lambda, we can store it to use it after its definition:
- if empty capture clause: regular function pointer
- if non empty capture clause: regular function pointer / auto / std::function

The only way of using the lambda’s actual type is with auto.
auto also has the benefit of having no overhead compared to std::function.
*/

#include <functional>

int main2()
{
    // A regular function pointer. Only works with an empty capture clause (empty []).
    double (*addNumbers1)(double, double){
        [](double a, double b)
        {
            return a + b;
        }};

    addNumbers1(1, 2);

    // Using std::function. The lambda could have a non-empty capture clause (discussed next lesson).
    std::function addNumbers2{// note: pre-C++17, use std::function<double(double, double)> instead
                              [](double a, double b)
                              {
                                  return a + b;
                              }};

    addNumbers2(3, 4);

    // Using auto. Stores the lambda with its real type.
    auto addNumbers3{
        [](double a, double b)
        {
            return a + b;
        }};

    addNumbers3(5, 6);

    return 0;
}

/*
Constexpr lambdas

As of C++17, lambdas are implicitly constexpr if the result satisfies the requirements of a constant expression. This
generally requires two things:
- The lambda must either have no captures, or all captures must be constexpr.
- The functions called by the lambda must be constexpr. Note that many standard library algorithms and math functions
  weren’t made constexpr until C++20 or C++23.
*/
