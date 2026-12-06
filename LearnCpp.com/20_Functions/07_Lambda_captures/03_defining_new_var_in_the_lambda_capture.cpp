/*
userArea will only be calculated once when the lambda is defined. The calculated area is stored in the lambda object and 
is the same for every call. If a lambda is mutable and modifies a variable that was defined in the capture, the original 
value will be overridden.

Only initialize variables in the capture if their value is short and their type is obvious. Otherwise it’s best to define 
the variable outside of the lambda and capture it.
*/

#include <array>
#include <iostream>
#include <algorithm>

int main()
{
    std::array areas{100, 25, 121, 40, 56};

    int width{};
    int height{};

    std::cout << "Enter width and height: ";
    std::cin >> width >> height;

    // We store areas, but the user entered width and height.
    // We need to calculate the area before we can search for it.
    auto found{std::find_if(areas.begin(), areas.end(),
                            // Declare a new variable that's visible only to the lambda.
                            // The type of userArea is automatically deduced to int.
                            [userArea{width * height}](int knownArea)
                            {
                                return userArea == knownArea;
                            })};

    if (found == areas.end())
    {
        std::cout << "I don't know this area :(\n";
    }
    else
    {
        std::cout << "Area found :)\n";
    }

    return 0;
}
