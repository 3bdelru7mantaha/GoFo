#include <iostream>
#include "Pitch.h"

using namespace std;

// Default constructor
Pitch::Pitch()
{
    pitchId = 0;
    name = "";
    area = "";
    size = PitchSize::FIVE;
    pricePerHour = 0;
}

// Parameterized constructor
Pitch::Pitch(int pitchId, string name, string area,
             PitchSize size, double pricePerHour)
{
    this->pitchId = pitchId;
    this->name = name;
    this->area = area;
    this->size = size;
    this->pricePerHour = pricePerHour;
}

// Returns the pitch ID
int Pitch::getPitchId() const
{
    return pitchId;
}

// Returns the pitch name
string Pitch::getName() const
{
    return name;
}

// Returns the pitch area
string Pitch::getArea() const
{
    return area;
}

// Returns the pitch size
PitchSize Pitch::getSize() const
{
    return size;
}

// Returns the hourly price
double Pitch::getPricePerHour() const
{
    return pricePerHour;
}

// Changes the pitch name
void Pitch::setName(string name)
{
    this->name = name;
}

// Changes the pitch area
void Pitch::setArea(string area)
{
    this->area = area;
}

// Changes the pitch size
void Pitch::setSize(PitchSize size)
{
    this->size = size;
}

// Changes the hourly price
void Pitch::setPricePerHour(double pricePerHour)
{
    this->pricePerHour = pricePerHour;
}

// Displays pitch information
void Pitch::displayPitch() const
{
    string sizeName;

    switch (size)
    {
        case PitchSize::FIVE:
            sizeName = "5-a-side";
            break;

        case PitchSize::SEVEN:
            sizeName = "7-a-side";
            break;

        case PitchSize::ELEVEN:
            sizeName = "11-a-side";
            break;

        default:
            sizeName = "Unknown";
    }

    int priceInCents = (int)(pricePerHour * 100 + 0.5);

    cout << pitchId << " | "
         << name << " | "
         << area << " | "
         << sizeName << " | "
         << priceInCents / 100 << ".";

    if (priceInCents % 100 < 10)
        cout << "0";

    cout << priceInCents % 100
         << " EGP/hour" << endl;
}
