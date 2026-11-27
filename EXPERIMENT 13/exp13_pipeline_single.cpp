// Single-file version of Exp 13 (same concept + ranges logic, no modules).
// Compile: g++ -std=c++20 exp13_pipeline_single.cpp -o exp13
#include <iostream>
#include <vector>
#include <concepts>
#include <ranges>

using namespace std;

template <typename T>
concept NumberType = std::integral<T> || std::floating_point<T>;

template <NumberType T>
std::vector<T> refineData(const std::vector<T>& input)
{
    std::vector<T> output;

    auto flow = input
        | std::views::filter([](T item) {
            return item > 0;
        })
        | std::views::transform([](T item) {
            return item * 3;
        });

    for (T item : flow)
    {
        output.push_back(item);
    }

    return output;
}

int main()
{
    vector<int> numbers = {-8, 4, 12, -1, 7, 25, -6, 9};

    vector<int> refined = refineData(numbers);

    cout << "Input Values: ";
    for (int item : numbers)
    {
        cout << item << " ";
    }

    cout << "\nRefined Values: ";
    for (int item : refined)
    {
        cout << item << " ";
    }

    cout << endl;

    return 0;
}
