
#ifndef PLAYER_H
#define PLAYER_H

#include "User.h"
#include "Enums.h"

class Team;

class Player : public User
{
private:
    PlayerPosition position;
    Team* currentTeam;
    int matchesBooked;

public:
    Player();

    Player(int id, string n, string a, PlayerPosition pos);

    Player(const Player& other);

    void displayInfo() const override;
    string getRole() const override;

    bool hasTeam() const;

    void joinTeam(Team* team);
    void leaveTeam();

    void addMatch();

    virtual bool canBookPitch() const;

    PlayerPosition getPosition() const;
    Team* getCurrentTeam() const;
    int getMatchesBooked() const;

    void setPosition(PlayerPosition pos);
};

#endif
