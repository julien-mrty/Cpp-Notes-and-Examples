#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <cstdlib>

#include "helpers.h"

int generate_random_int_interval(int begin, int end) // both inclusive
{
    std::random_device rd;
    std::mt19937 generator{rd()};
    std::uniform_int_distribution<int> distribution{begin, end};
    return distribution(generator); // We want a random number between 2 and 4
}

int main()
{
    int user_number{};
    std::cout << "Enter a number to start at: \n";
    std::cin >> user_number;

    int nb_values_to_gen{};
    std::cout << "How many values should be generated? \n";
    std::cin >> nb_values_to_gen;

    int random_multiplier = generate_random_int_interval(2, 4);

    std::cout
        << "I generated " << nb_values_to_gen
        << " square numbers. Do you know what each number is after multiplying it by "
        << random_multiplier << "? \n";

    std::vector<int> values;

    for (int i = 0; i < nb_values_to_gen; i++)
    {
        values.push_back(user_number * user_number * random_multiplier);
        user_number++;
    }

    std::cout << "Vector values: ";
    print_vec_int(values);

    bool end_game = false;
    int user_guess{};

    while (!end_game)
    {
        std::cin >> user_guess;
        const auto it = std::find(values.begin(), values.end(), user_guess);

        if (it != values.end())
        {
            values.erase(it);

            if (values.size() == 0)
            {
                std::cout << "Nice! You found all numbers, good job! \n";
                end_game = true;
            }
            else
            {
                std::cout << "Nice! " << values.size() << " number(s) left. \n";
            }
        }
        else
        {
            const auto closest_value{
                std::min_element(
                    values.begin(),
                    values.end(),
                    [user_guess](const int &a, const int &b)
                    {
                        return std::abs(user_guess - a) < std::abs(user_guess - b);
                    })};

            std::cout << user_guess << " is wrong! Try " << *closest_value << " next time. \n";
            end_game = true;
        }
    }
}
