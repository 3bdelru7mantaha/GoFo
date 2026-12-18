#include <iostream>
#include "Booking.h"
#include "Team.h"
#include "Pitch.h"

using namespace std;

// Initialize the static member
int Booking::totalBookings = 0;

// Default constructor
Booking::Booking()
{
    bookingId = 0;
    team = nullptr;
    pitch = nullptr;
    slot = TimeSlot();
    status = BookingStatus::CONFIRMED;

    totalBookings++;
}

// Parameterized constructor
Booking::Booking(int bookingId, Team* team,
                 Pitch* pitch, TimeSlot slot)
{
    this->bookingId = bookingId;
    this->team = team;
    this->pitch = pitch;
    this->slot = slot;
    status = BookingStatus::CONFIRMED;

    totalBookings++;
}

// Returns the booking ID
int Booking::getBookingId() const
{
    return bookingId;
}

// Returns the team pointer
Team* Booking::getTeam() const
{
    return team;
}

// Returns the pitch pointer
Pitch* Booking::getPitch() const
{
    return pitch;
}

// Returns the time slot
TimeSlot Booking::getSlot() const
{
    return slot;
}

// Returns the booking status
BookingStatus Booking::getStatus() const
{
    return status;
}

// Calculates the total booking cost
double Booking::calculateTotalCost() const
{
    if (pitch == nullptr)
        return 0;

    return pitch->getPricePerHour();
}

// Calculates the cost for each player
double Booking::calculateCostPerPlayer() const
{
    double totalCost = calculateTotalCost();

    if (team == nullptr)
        return totalCost;

    int memberCount = team->getMemberCount();

    if (memberCount == 0)
        return totalCost;

    return totalCost / memberCount;
}

// Cancels the booking
void Booking::cancel()
{
    status = BookingStatus::CANCELLED;
}

// Compares two bookings
bool Booking::operator==(const Booking& right) const
{
    if (pitch == right.pitch && slot == right.slot)
        return true;
    else
        return false;
}

// Compares the cost per player
bool Booking::operator>(const Booking& right) const
{
    if (calculateCostPerPlayer() >
        right.calculateCostPerPlayer())
        return true;
    else
        return false;
}

// Displays booking information
ostream& operator<<(ostream& out,
                    const Booking& booking)
{
    out << "Booking ID: "
        << booking.bookingId << endl;

    out << "Team: ";

    if (booking.team != nullptr)
        out << booking.team->getTeamName();
    else
        out << "No Team";

    out << endl;

    out << "Pitch: ";

    if (booking.pitch != nullptr)
        out << booking.pitch->getName();
    else
        out << "No Pitch";

    out << endl;

    out << "Time: "
        << booking.slot.toString() << endl;

    int totalCents =
        (int)(booking.calculateTotalCost() * 100 + 0.5);

    out << "Total Cost: "
        << totalCents / 100 << ".";

    if (totalCents % 100 < 10)
        out << "0";

    out << totalCents % 100 << " EGP" << endl;

    int playerCents =
        (int)(booking.calculateCostPerPlayer() * 100 + 0.5);

    out << "Cost Per Player: "
        << playerCents / 100 << ".";

    if (playerCents % 100 < 10)
        out << "0";

    out << playerCents % 100 << " EGP" << endl;

    out << "Status: ";

    if (booking.status == BookingStatus::CONFIRMED)
        out << "CONFIRMED";
    else
        out << "CANCELLED";

    out << endl;

    return out;
}

// Returns the total number of bookings
int Booking::getTotalBookings()
{
    return totalBookings;
}
