#ifndef CAPTAIN_H
#define CAPTAIN_H

#include "Player.h"

class Captain : public Player
{
private:
    int bookingsMade;

public:
    Captain();

    Captain(int id, string n, string a, PlayerPosition pos);

    Captain(const Player& p);

    void displayInfo() const override;
    string getRole() const override;

    bool canBookPitch() const override;

    void addBookingMade();
};

#endif
