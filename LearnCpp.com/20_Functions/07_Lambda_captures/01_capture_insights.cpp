/*
Mutable captures:
To allow modifications of variables that were captured, we can mark the lambda as mutable.
The lambda decrements only its own copy of the captured variables.
The captured variables are preserved across the calls of the same lambda.
*/

#include <iostream>

int main()
{
    int ammo{10};

    auto shoot{
        [ammo]() mutable { // now mutable
            // We're allowed to modify ammo now
            --ammo;

            std::cout << "Pew! " << ammo << " shot(s) left.\n";
        }};

    shoot();
    shoot();

    std::cout << ammo << " shot(s) left\n";

    return 0;
}

/*
Capture by reference:
Just add &.

Capturing multiple variables:
// Capture health and armor by value, and enemies by reference.
[health, armor, &enemies](){};
*/
