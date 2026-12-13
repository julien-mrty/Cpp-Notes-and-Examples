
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
