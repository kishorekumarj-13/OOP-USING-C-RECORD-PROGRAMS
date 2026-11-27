#include <iostream>

using namespace std;

// Unit definitions
struct Meter
{
    static constexpr double factor = 1.0;
};

struct Kilometer
{
    static constexpr double factor = 1000.0;
};

struct Centimeter
{
    static constexpr double factor = 0.01;
};

// Template class for type-safe quantity
template <typename Unit>
class Quantity
{
private:
    double amount;

public:
    constexpr Quantity(double v) : amount(v) {}

    constexpr double getAmount() const
    {
        return amount;
    }
};

// Template conversion function
template <typename TargetUnit, typename SourceUnit>
constexpr Quantity<TargetUnit> convertUnit(
    const Quantity<SourceUnit>& quantity)
{
    // Convert source unit to base unit (meter)
    double baseAmount =
        quantity.getAmount() * SourceUnit::factor;

    // Convert base unit to target unit
    double finalAmount =
        baseAmount / TargetUnit::factor;

    return Quantity<TargetUnit>(finalAmount);
}

int main()
{
    // Create quantity in meters
    constexpr Quantity<Meter> length(2500);

    // Compile-time conversion
    constexpr auto inKm =
        convertUnit<Kilometer>(length);

    constexpr auto inCm =
        convertUnit<Centimeter>(length);

    cout << "Length in Meters: "
        << length.getAmount() << " m" << endl;

    cout << "Length in Kilometers: "
        << inKm.getAmount() << " km" << endl;

    cout << "Length in Centimeters: "
        << inCm.getAmount() << " cm" << endl;

    return 0;
}
