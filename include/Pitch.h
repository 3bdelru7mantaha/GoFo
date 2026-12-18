#ifndef PITCH_H
#define PITCH_H

#include <string>
#include "Enums.h"

class Pitch
{
private:
    int pitchId;
    std::string name;
    std::string area;
    PitchSize size;
    double pricePerHour;

public:
    // Constructors
    Pitch();

    Pitch(int pitchId, std::string name, std::string area,
          PitchSize size, double pricePerHour);

    // Getters
    int getPitchId() const;
    std::string getName() const;
    std::string getArea() const;
    PitchSize getSize() const;
    double getPricePerHour() const;

    // Setters
    void setName(std::string name);
    void setArea(std::string area);
    void setSize(PitchSize size);
    void setPricePerHour(double pricePerHour);

    // Displays pitch information
    void displayPitch() const;
};

#endif


