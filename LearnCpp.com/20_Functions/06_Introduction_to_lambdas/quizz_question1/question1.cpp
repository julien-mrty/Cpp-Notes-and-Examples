#include <array>
#include <string_view>
#include <algorithm>
#include <iostream>

struct Student
{
    std::string_view name{};
    int points{};
};

int main()
{
    std::array<Student, 8> arr{
        {{"Albert", 3},
         {"Ben", 5},
         {"Christine", 2},
         {"Dan", 8}, // Dan has the most points (8).
         {"Enchilada", 4},
         {"Francis", 1},
         {"Greg", 3},
         {"Hagrid", 5}}};

    const auto studentMostPoints{
        std::max_element(arr.begin(), arr.end(),
                         [](const Student &a, const Student &b)
                         {
                             return (a.points < b.points) ? true : false;
                         })};

    std::cout << "Student with most points: " << studentMostPoints->name << "\n";

    return 0;
}
