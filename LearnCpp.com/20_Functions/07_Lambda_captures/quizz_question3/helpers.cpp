#include <iostream>
#include <vector>

#include "helpers.h"

void print_vec_int(std::vector<int> vec)
{
    for (int n : vec)
        std::cout << n << ' ';
    std::cout << '\n';
}
