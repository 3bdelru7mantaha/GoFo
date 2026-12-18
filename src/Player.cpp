
#include "Player.h"
#include "Team.h"

// Default Constructor
Player::Player()
    : User(), position(PlayerPosition::GOALKEEPER),
      currentTeam(nullptr), matchesBooked(0)
{
}

// Parameterized Constructor
Player::Player(int id, string n, string a, PlayerPosition pos)
    : User(id, n, a), position(pos),
      currentTeam(nullptr), matchesBooked(0)
{
}

// Copy Constructor
Player::Player(const Player& other)
    : User(other.userId, other.name, other.area),
      position(other.position),
      currentTeam(other.currentTeam),
      matchesBooked(other.matchesBooked)
{
}

// Display Player Information
void Player::displayInfo() const
{
    cout << "ID: " << userId << endl;
    cout << "Name: " << name << endl;
    cout << "Area: " << area << endl;
    cout << "Role: " << getRole() << endl;
    cout << "Position: " << static_cast<int>(position) << endl;

    if (currentTeam != nullptr)
    {
        cout << "Team: " << currentTeam->getTeamName() << endl;
    }
    else
    {
        cout << "Team: No team" << endl;
    }

    cout << "Matches Booked: " << matchesBooked << endl;
}

// Get Role
string Player::getRole() const
{
    return "Player";
}

// Check if Player has a Team
bool Player::hasTeam() const
{
    return currentTeam != nullptr;
}

// Join a Team
void Player::joinTeam(Team* team)
{
    currentTeam = team;
}

// Leave a Team
void Player::leaveTeam()
{
    currentTeam = nullptr;
}

// Increase Matches Count
void Player::addMatch()
{
    matchesBooked++;
}

// Check Booking Permission
bool Player::canBookPitch() const
{
    return false;
}

// Getters
PlayerPosition Player::getPosition() const
{
    return position;
}

Team* Player::getCurrentTeam() const
{
    return currentTeam;
}

int Player::getMatchesBooked() const
{
    return matchesBooked;
}

// Setter
void Player::setPosition(PlayerPosition pos)
{
    position = pos;
}
