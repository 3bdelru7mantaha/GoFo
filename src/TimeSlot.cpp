#include "TimeSlot.h"

using namespace std;

// Default constructor
TimeSlot::TimeSlot()
{
    day = Weekday::SATURDAY;
    hour = 8;
}

// Parameterized constructor
TimeSlot::TimeSlot(Weekday day, int hour)
{
    this->day = day;
    this->hour = hour;
}

// Returns the day
Weekday TimeSlot::getDay() const
{
    return day;
}

// Returns the hour
int TimeSlot::getHour() const
{
    return hour;
}

// Changes the day
void TimeSlot::setDay(Weekday day)
{
    this->day = day;
}

// Changes the hour
void TimeSlot::setHour(int hour)
{
    this->hour = hour;
}

// Checks if the day and hour are valid
bool TimeSlot::isValid() const
{
    bool validDay = false;

    switch (day)
    {
        case Weekday::SATURDAY:
        case Weekday::SUNDAY:
        case Weekday::MONDAY:
        case Weekday::TUESDAY:
        case Weekday::WEDNESDAY:
        case Weekday::THURSDAY:
        case Weekday::FRIDAY:
            validDay = true;
            break;

        default:
            validDay = false;
    }

    if (validDay == false)
        return false;

    if (hour < 8 || hour > 23)
        return false;

    return true;
}

// Compares two time slots
bool TimeSlot::operator==(const TimeSlot& right) const
{
    if (day == right.day && hour == right.hour)
        return true;
    else
        return false;
}

// Converts the time slot to a string
string TimeSlot::toString() const
{
    string dayName;

    switch (day)
    {
        case Weekday::SATURDAY:
            dayName = "Saturday";
            break;

        case Weekday::SUNDAY:
            dayName = "Sunday";
            break;

        case Weekday::MONDAY:
            dayName = "Monday";
            break;

        case Weekday::TUESDAY:
            dayName = "Tuesday";
            break;

        case Weekday::WEDNESDAY:
            dayName = "Wednesday";
            break;

        case Weekday::THURSDAY:
            dayName = "Thursday";
            break;

        case Weekday::FRIDAY:
            dayName = "Friday";
            break;

        default:
            dayName = "Invalid Day";
    }

    string hourText;

    if (hour >= 8 && hour <= 23)
    {
        hourText += char('0' + hour / 10);
        hourText += char('0' + hour % 10);
    }
    else
    {
        hourText = "Invalid";
    }

    return dayName + " " + hourText + ":00";
}
