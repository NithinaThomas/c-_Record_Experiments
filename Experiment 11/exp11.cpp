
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

struct Millimeter
{
    static constexpr double factor = 0.001;
};

// Template class for type-safe quantity
template <typename Unit>
class Quantity
{
private:
    double value;

public:
    constexpr Quantity(double v) : value(v) {}

    constexpr double getValue() const
    {
        return value;
    }
};

// Template conversion function
template <typename ToUnit, typename FromUnit>
constexpr Quantity<ToUnit> convert(
    const Quantity<FromUnit>& quantity)
{
    double baseValue =
        quantity.getValue() * FromUnit::factor;

    double convertedValue =
        baseValue / ToUnit::factor;

    return Quantity<ToUnit>(convertedValue);
}

int main()
{
    // Create quantity in kilometers
    constexpr Quantity<Kilometer> distance(3.5);

    // Compile-time conversions
    constexpr auto m = convert<Meter>(distance);
    constexpr auto cm = convert<Centimeter>(distance);
    constexpr auto mm = convert<Millimeter>(distance);

    // Compile-time verification
    static_assert(m.getValue() == 3500.0);
    static_assert(cm.getValue() == 350000.0);
    static_assert(mm.getValue() == 3500000.0);

    cout << "Distance in Kilometers: "
         << distance.getValue() << " km" << endl;

    cout << "Distance in Meters: "
         << m.getValue() << " m" << endl;

    cout << "Distance in Centimeters: "
         << cm.getValue() << " cm" << endl;

    cout << "Distance in Millimeters: "
         << mm.getValue() << " mm" << endl;

    return 0;
}
