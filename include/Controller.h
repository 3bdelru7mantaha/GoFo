#ifndef CONTROLLER_H
#define CONTROLLER_H

// Controller class header file

#include <string>

using namespace std;

class User;
class Player;
class Captain;
class Pitch;
class Team;
class Booking;
class TimeSlot;

class GoFooSystem {
private:
    Player** players;   int playerCount;    // capacity 100 (Players and Captains)
    Pitch**  pitches;   int pitchCount;     // capacity 50
    Team**   teams;     int teamCount;      // capacity 100
    Booking** bookings; int bookingCount;   // capacity 300
    int nextPlayerId, nextPitchId, nextTeamId, nextBookingId;   // all start at 1
    bool inputEnded;    // set when cin reaches end of input

    // private helpers (member functions, not new classes)
    bool readInt(const string& prompt, int& value);
    bool readLine(const string& prompt, string& text);
    void showMenu() const;
    void showUser(const User* u) const;     // calls u->displayInfo()

public:
    GoFooSystem();      // allocates arrays, creates sample pitches
    ~GoFooSystem();     // deletes every object, then the four arrays

    void run();         // menu loop and dispatch

    Player*  findPlayer(int id) const;
    Pitch*   findPitch(int id) const;
    Team*    findTeam(int id) const;
    Booking* findBooking(int id) const;     // each returns nullptr if missing

    void registerPlayer();
    void createTeam();
    void joinTeam();
    void leaveTeam();
    void bookHour();
    void cancelBooking();
    void viewPitches();
    void viewAllTeams();
    void viewBookings();
    void displayAllUsers() const;           // passes each player as const User*

    bool isSlotAvailable(const Pitch* p, const TimeSlot& s) const;
};

#endif 


