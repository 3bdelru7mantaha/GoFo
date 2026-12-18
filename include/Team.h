#ifndef TEAM_H
#define TEAM_H

// Team class header file
#include <iostream>
#include <string>

using namespace std;

class Captain;   // forward declarations: only pointers are needed here
class Player;

class Team {
private:
    int teamId;
    string teamName;
    Captain* captain;       // aggregation, not owned
    int maxSize;            // 5 to 11
    Player** members;       // OWNED array of NON-owned pointers
    int memberCount;
    int memberCapacity;     // starts at 2, doubles when full

public:
    Team();
    Team(int id, const string& name, Captain* cap, int maxSz);  // captain = member 1
    Team(const Team& other);                // new array, copies pointers only
    Team& operator=(const Team& other);     // self-assignment check; deep copy (not one of the 7)
    ~Team();                                // delete[] members; nothing else

    bool addMember(Player* p);
    bool removeMember(Player* p);
    Team& operator+=(Player* p);            // operator 5 of 7
    Team& operator-=(Player* p);            // operator 6 of 7

    bool isFull() const;
    bool isMember(const Player* p) const;
    int getMemberCount() const;
    Player* getMember(int index) const;     // nullptr if index is out of range

    int getTeamId() const;
    string getTeamName() const;
    Captain* getCaptain() const;
    int getMaxSize() const;
    int getMemberCapacity() const;
    void setTeamName(const string& name);

    friend ostream& operator<<(ostream& os, const Team& t);   // operator 7 of 7
};

#endif
