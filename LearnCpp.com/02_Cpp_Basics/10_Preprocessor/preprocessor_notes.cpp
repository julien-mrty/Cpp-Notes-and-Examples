/*
Prior to compilation, each code (.cpp) file goes through a preprocessing phase.
In this phase, a program called the preprocessor makes various changes to the text of the
code file. The preprocessor does not actually modify the original code files in any way,
rather, all changes made by the preprocessor happen either temporarily in-memory or
using temporary files.


When you #include a file, the preprocessor replaces the #include directive with the contents
of the included file. The included contents are then preprocessed (which may result in
additional #includes being preprocessed recursively).


Macro defines
The #define directive can be used to create a macro. In C++, a macro is a rule that defines
how input text is converted into replacement output text. There are two basic types of macros:
object-like macros, and function-like macros. Function-like macros act like functions, and
serve a similar purpose. Their use is generally considered unsafe, and almost anything they
can do can be done by a normal function.
*/

// Object-like macros can be defined in one of two ways:
// #define IDENTIFIER // without substitution text
#define IDENTIFIER_EXAMPLE substitution_text

/*
Object-like macros with substitution text

When the preprocessor encounters this directive, an association is made between the macro
identifier and substitution_text. All further occurrences of the macro identifier (outside
of use in other preprocessor commands) are replaced by the substitution_text.

/!\ Avoid macros with substitution text unless no viable alternatives exist.
*/

#include <iostream>

#define MY_NAME "Alex"

int main_1()
{
    std::cout << "My name is: " << MY_NAME << '\n';

    return 0;
}

// Conditional compilation
#define PRINT_JOE

int main_2()
{
#ifdef PRINT_JOE
    std::cout << "Joe\n"; // will be compiled since PRINT_JOE is defined
#endif

#ifdef PRINT_BOB
    std::cout << "Bob\n"; // will be excluded since PRINT_BOB is not defined
#endif

#ifndef PRINT_BOB
    std::cout << "Bob\n";
#endif

    return 0;
}

// Can be used to easily comment non nestable code
int main_3()
{
    std::cout << "Joe\n";

#if 0  // Don't compile anything starting here
    std::cout << "Bob\n";
    /* Some
     * multi-line
     * comment here
     */
    std::cout << "Steve\n";
#endif // until this point

    return 0;
}

// Macro substitution within other preprocessor commands
#define FOO 9 // Here's a macro substitution

void example()
{
#ifdef FOO                    // This FOO does not get replaced with 9 because it’s part of another preprocessor directive
    std::cout << FOO << '\n'; // This FOO gets replaced with 9 because it's part of the normal code
#endif
}

/*
The scope of #defines:
Directives are resolved before compilation, from top to bottom on a file-by-file basis.
To avoid confusion, you’ll generally want to #define identifiers outside of functions.
Because an #include directive replaces the #include directive with the content of the
included file, an #include can copy directives from the included file into the current file.
These directives will then be processed in order.
Once the preprocessor has finished, all defined identifiers from that file are discarded.
This means that directives are only valid from the point of definition to the end of the file
in which they are defined. Directives defined in one file do not have any impact on other
files (unless they are #included into another file).
*/
