/*
An expression is a non-empty sequence of literals, variables, operators, and function calls that calculates a value.
The process of executing an expression is called evaluation,
and the resulting value produced is called the result of the expression (also sometimes called the return value).

In C++, the result of an expression is one of the following:
- A value (most commonly)
- An object or a function.
- Nothing. These are the result of non-value returning function calls

Key insight:
Wherever a single value is expected in C++, you can use an value-producing expression instead,
and the expression will be evaluated to produce a single value.
*/

int main()
{
    // Statement example:
    int x{2 + 3};
    // Can be break down in: type identifier { expression };

    // Expressions can not leave by themselfs, they must leave as part of a statement.
    // Expression statement: statement that consists of an expression followed by a semicolon.
    // Thus, we can take any expression (such as x = 5), and turn it into an expression
    // statement (x = 5;) that will compile.

    // Subexpressions
    // subexpression is an expression used as an operand. For example, the subexpressions of
    // x = 4 + 5 are x and 4 + 5. The subexpressions of 4 + 5 are 4 and 5.

    // A full expression is an expression that is not a subexpression, ex: x = 4 + 5
}
