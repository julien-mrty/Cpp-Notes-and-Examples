#include <iostream>

int min(int x, int y)
{
    return (x < y) ? x : y;
}

int main()
{
    std::cout << min(5, 6) << '\n';
    std::cout << min(3, 2) << '\n';
    return 0;
}

/*
One downside of using a new function is that every time a function is called, there is a certain amount
of performance overhead that occurs. Consider the above example.

When a call to min() is encountered, the CPU must store the address of the current instruction it is
executing (so it knows where to return to later) along with the values of various CPU registers (so they
can be restored upon returning). Then parameters x and y must be instantiated and then initialized. Then
the execution path has to jump to the code in the min() function. When the function ends, the program has
to jump back to the location of the function call, and the return value has to be copied so it can be
output. This has to be done for each function call.
All of the extra work that must happen to setup, facilitate, and/or cleanup after some task (in this case,
making a function call) is called overhead.

For functions that are large and/or perform complex tasks, the overhead of the function call is typically
insignificant compared to the amount of time the function takes to run. However, for small functions
(such as min() above), the overhead costs can be larger than the time needed to actually execute the
function’s code! In cases where a small function is called often, using a function can result in a
significant performance penalty over writing the same code in-place.
*/

/*
Fortunately, the C++ compiler has a trick that it can use to avoid such overhead cost: Inline expansion
is a process where a function call is replaced by the code from the called function’s definition.

Beyond removing the cost of function call, inline expansion can also allow the compiler to optimize the
resulting code more efficiently, for example, because the expression ((5 < 6) ? 5 : 6) is now a constant
expression, the compiler could further optimize the first statement in main() to std::cout << 5 << '\n';.

However, inline expansion has its own potential cost: if the body of the function being expanded takes
more instructions than the function call being replaced, then each inline expansion will cause the
executable to grow larger (logic is duplicated contrary to function call). Larger executables tend to be
slower (due to not fitting as well in  memory caches).

When Size Hurts Speed (Instruction Cache Pressure)
A CPU fetches instructions from its instruction cache (L1i). Because instruction caches are small and
shared with other hot code:
- Duplicating a medium or large function body in many places bloats the .text segment.
- More code bytes mean fewer instructions stay resident in L1i, increasing instruction cache
  misses—where the CPU has to stall while fetching instructions from slower L2/L3 cache or main memory.

The decision about whether a function would benefit from being made inline (because removal of the
function call overhead outweighs the cost of a larger executable) is not straightforward. Inline
expansion could result in performance improvements, performance reductions, or no change to performance
at all, depending on the relative cost of a function call, the size of the function, and what other
optimizations can be performed.

Inline expansion is best suited to simple, short functions (no more than a few statements), especially
cases where a single function call can be executed more than once (e.g. function calls inside a loop).
*/

#include <iostream>

int main_2()
{
    std::cout << ((5 < 6) ? 5 : 6) << '\n';
    std::cout << ((3 < 2) ? 3 : 2) << '\n';
    return 0;
}

/*
Inline expansion:
Fortunately, the C++ compiler has a trick that it can use to avoid such overhead cost: Inline expansion
is a process where a function call is replaced by the code from the called function’s definition.

For example, if the compiler expanded the min() calls in the above example, the resulting code would
look like this:
*/

#include <iostream>

int main()
{
    std::cout << ((5 < 6) ? 5 : 6) << '\n';
    std::cout << ((3 < 2) ? 3 : 2) << '\n';
    return 0;
}

/*
The performance of inline code:
Beyond removing the cost of function call, inline expansion can also allow the compiler to optimize the
resulting code more efficiently, for example, because the expression ((5 < 6) ? 5 : 6) is now a constant
expression, the compiler could further optimize the first statement in main() to std::cout << 5 << '\n';.


When inline expansion occurs:

Every function falls into one of two categories, where calls to the function:
- May be expanded (most functions are in this category).
- Can’t be expanded.

The most common kind of function that can’t be expanded inline is a function whose definition is in
another translation unit. Since the compiler can’t see the definition for such a function, it doesn’t
know what to replace the function call with!

A compiler might decide to expand none, some, or all of the function calls to a given function.
Modern optimizing compilers make the decision about when functions should be expanded inline.
*/

/*
The inline keyword, historically:
Historically, compilers either didn’t have the capability to determine whether inline expansion would be
beneficial, or were not very good at it. For this reason, C++ provided the keyword inline, which was
originally intended to be used as a hint to the compiler that a function would (probably) benefit from
being expanded inline.

A function that is declared using the inline keyword is called an inline function.

However, in modern C++, the inline keyword is no longer used to request that a function be expanded 
inline. There are quite a few reasons for this:
- Using inline to request inline expansion is a form of premature optimization, and misuse could actually
  harm performance.
- The inline keyword is just a hint to help the compiler determine where to perform inline expansion.
  The compiler is completely free to ignore the request, and it may very well do so. The compiler is also
  free to perform inline expansion of functions that do not use the inline keyword as part of its normal
  set of optimizations.
- The inline keyword is defined at the wrong level of granularity. We use the inline keyword on a function
  definition, but inline expansion is actually determined per function call. It may be beneficial to 
  expand some function calls and detrimental to expand others, and there is no syntax to influence this.

Modern optimizing compilers are typically good at determining which function calls should be made inline,
better than humans in most cases. As a result, the compiler will likely ignore or devalue any use of 
inline to request inline expansion for your functions.
*/

inline int min(int x, int y) // inline keyword means this function is an inline function
{
    return (x < y) ? x : y;
}

/*
The inline keyword, modernly:

In modern C++, the term inline has evolved to mean “multiple definitions are allowed”. Thus, an inline 
function is one that is allowed to be defined in multiple translation units (without violating the ODR).


Inline functions have two primary requirements:
- The compiler needs to be able to see the full definition of an inline function in each translation unit
  where the function is used (a forward declaration will not suffice on its own). Only one such definition
  can occur per translation unit, otherwise a compilation error will occur.
- The definition can occur after the point of use if a forward declaration is also provided. However, the
  compiler will likely not be able to perform inline expansion until it has seen the definition (so any 
  uses between the declaration and definition will probably not be candidates for inline expansion).
- Every definition for an inline function (with external linkage, which functions have by default) must 
  be identical, otherwise undefined behavior will result.

The linker will consolidate all inline function definitions for an identifier into a single definition 
(thus still meeting the requirements of the one definition rule).

Inline functions are typically defined in header files, where they can be #included into the top of any 
code file that needs to see the full definition of the identifier. This ensures that all inline 
definitions for an identifier are identical.
*/

/*
C++17 introduces inline variables, which are variables that are allowed to be defined in multiple files. 
Inline variables work similarly to inline functions, and have the same requirements (the compiler must 
be able to see an identical full definition everywhere the variable is used).
*/
