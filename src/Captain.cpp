
#include "Captain.h"

// Default Constructor
Captain::Captain()
    : Player(), bookingsMade(0)
{
}

// Parameterized Constructor
Captain::Captain(int id, string n, string a, PlayerPosition pos)
    : Player(id, n, a, pos), bookingsMade(0)
{
}

// Converting Constructor
Captain::Captain(const Player& p)
    : Player(p), bookingsMade(0)
{
}

// Display Captain Information
void Captain::displayInfo() const
{
    Player::displayInfo();

    cout << "Bookings Made: " << bookingsMade << endl;
}

// Get Role
string Captain::getRole() const
{
    return "Captain";
}

// Booking Permission
bool Captain::canBookPitch() const
{
    return true;
}

// Increase Booking Count
void Captain::addBookingMade()
{
    bookingsMade++;
}
