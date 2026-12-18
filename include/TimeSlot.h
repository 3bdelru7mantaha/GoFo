#ifndef TIMESLOT_H
#define TIMESLOT_H

#include <string>
#include "Enums.h"

class TimeSlot
{
private:
    Weekday day;
    int hour;

public:
    // Constructors
    TimeSlot();
    TimeSlot(Weekday day, int hour);

    // Getters
    Weekday getDay() const;
    int getHour() const;

    // Setters
    void setDay(Weekday day);
    void setHour(int hour);

    // Checks if the time slot is valid
    bool isValid() const;

    // Compares two time slots
    bool operator==(const TimeSlot& right) const;

    // Converts the time slot to a string
    std::string toString() const;
};

#endif




