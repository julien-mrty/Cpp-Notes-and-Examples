#include <iostream>

int main()
{
    int i{0};

    // Create a new lambda named count
    auto count{[i]() mutable
               {
                   std::cout << ++i << '\n';
               }};

    count(); // invoke count

    auto otherCount{count}; // create a copy of count

    // invoke both count and the copy
    count();
    otherCount();

    return 0;
}

/*
Rather than printing 1, 2, 3, the code prints 2 twice. When we created otherCount as a copy of count, we created a copy of
count in its current state. count‘s i was 1, so otherCount‘s i is 1 as well. Since otherCount is a copy of count, they
each have their own i.
*/

// Less obvious example:
#include <iostream>
#include <functional>

void myInvoke(const std::function<void()> &fn)
{
    fn();
}

int main()
{
    int i{0};

    // Increments and prints its local copy of @i.
    auto count{[i]() mutable
               {
                   std::cout << ++i << '\n';
               }};

    myInvoke(count);
    myInvoke(count);
    myInvoke(count);

    return 0;
}

/*
When we call myInvoke(count), the compiler will see that count (which has a lambda type) doesn’t match the type of the
reference parameter type (std::function<void()>). It will convert the lambda into a temporary std::function so that the
reference parameter can bind to it, and this will make a copy of the lambda. Thus, our call to fn() is actually being
executed on the copy of our lambda that exists as part of the temporary std::function, not the actual lambda.
*/

/*
If we need to pass a mutable lambda, and want to avoid the possibility of inadvertent copies being made, there are two
options. One option is to use a non-capturing lambda instead -- in the above case, we could remove the capture and track
our state using a static local variable instead. But static local variables can be difficult to keep track of and make
our code less readable. A better option is to prevent copies of our lambda from being made in the first place. But since
we can’t affect how std::function (or other standard library functions or objects) are implemented, how can we do this?

One option is to put our lambda into a std::function immediately. That way, when we call myInvoke(), the reference
parameter fn can bind to our std::function, and no temporary copy is made:
*/
#include <iostream>
#include <functional>

void myInvoke(const std::function<void()> &fn)
{
    fn();
}

int main()
{
    int i{0};

    // Increments and prints its local copy of @i.
    std::function count{[i]() mutable { // lambda object stored in a std::function
        std::cout << ++i << '\n';
    }};

    myInvoke(count); // doesn't create copy when called
    myInvoke(count); // doesn't create copy when called
    myInvoke(count); // doesn't create copy when called

    return 0;
}

/*
An alternate solution is to use a reference wrapper. C++ provides a convenient type (as part of the <functional> header) 
called std::reference_wrapper that allows us to pass a normal type as if it was a reference. For even more convenience, 
a std::reference_wrapper can be created by using the std::ref() function. By wrapping our lambda in a 
std::reference_wrapper, whenever anybody tries to make a copy of our lambda, they’ll make a copy of the 
reference_wrapper instead (avoiding making a copy of the lambda).
This method is that it works even if myInvoke takes fn by value (instead of by reference)!
*/

#include <iostream>
#include <functional> // includes std::reference_wrapper and std::ref

void myInvoke(const std::function<void()>& fn)
{
    fn();
}

int main()
{
    int i{ 0 };

    // Increments and prints its local copy of @i.
    auto count{ [i]() mutable {
      std::cout << ++i << '\n';
    } };

    // std::ref(count) ensures count is treated like a reference
    // thus, anything that tries to copy count will actually copy the reference
    // ensuring that only one count exists
    myInvoke(std::ref(count));
    myInvoke(std::ref(count));
    myInvoke(std::ref(count));

    return 0;
}
