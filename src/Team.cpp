// Team class implementation file
// Contains Team member functions implementation
#include "Team.h"
#include "Captain.h"

using namespace std;

Team::Team()
    : teamId(0), teamName(""), captain(nullptr), maxSize(5),
      members(nullptr), memberCount(0), memberCapacity(2) {
    members = new Player*[memberCapacity];
    for (int i = 0; i < memberCapacity; ++i) members[i] = nullptr;
}

Team::Team(int id, const string& name, Captain* cap, int maxSz)
    : teamId(id), teamName(name), captain(cap), maxSize(maxSz),
      members(nullptr), memberCount(0), memberCapacity(2) {
    // Defence in depth: the controller already checks 5..11 (R2).
    if (maxSize < 5) maxSize = 5;
    if (maxSize > 11) maxSize = 11;
    members = new Player*[memberCapacity];
    for (int i = 0; i < memberCapacity; ++i) members[i] = nullptr;
    // The captain is member 1. joinTeam() is called later by the controller (DD-5).
    if (captain != nullptr) addMember(captain);
}

// Deep copy of the pointer array: a new array, the same Player* values.
Team::Team(const Team& other)
    : teamId(other.teamId), teamName(other.teamName), captain(other.captain),
      maxSize(other.maxSize), members(nullptr), memberCount(other.memberCount),
      memberCapacity(other.memberCapacity) {
    members = new Player*[memberCapacity];
    for (int i = 0; i < memberCapacity; ++i)
        members[i] = (i < memberCount) ? other.members[i] : nullptr;
}

Team& Team::operator=(const Team& other) {
    if (this == &other) return *this;

    Player** fresh = new Player*[other.memberCapacity];
    for (int i = 0; i < other.memberCapacity; ++i)
        fresh[i] = (i < other.memberCount) ? other.members[i] : nullptr;

    delete[] members;           // frees only the array, never the players
    members = fresh;

    teamId = other.teamId;
    teamName = other.teamName;
    captain = other.captain;
    maxSize = other.maxSize;
    memberCount = other.memberCount;
    memberCapacity = other.memberCapacity;
    return *this;
}

Team::~Team() {
    delete[] members;           // only the array; players and captain are not owned
}

bool Team::addMember(Player* p) {
    if (p == nullptr || memberCount >= maxSize || isMember(p)) return false;

    // Grow only after all checks, so a refused add never resizes.
    if (memberCount == memberCapacity) {
        int newCapacity = memberCapacity * 2;
        Player** bigger = new Player*[newCapacity];
        for (int i = 0; i < newCapacity; ++i)
            bigger[i] = (i < memberCount) ? members[i] : nullptr;
        delete[] members;
        members = bigger;
        memberCapacity = newCapacity;
    }

    members[memberCount] = p;
    ++memberCount;
    return true;
}

bool Team::removeMember(Player* p) {
    if (p == nullptr || !isMember(p) || p == captain) return false;

    int index = 0;
    while (index < memberCount && members[index] != p) ++index;

    for (int i = index; i < memberCount - 1; ++i)
        members[i] = members[i + 1];
    --memberCount;
    members[memberCount] = nullptr;
    return true;
}

Team& Team::operator+=(Player* p) {
    if (addMember(p)) p->joinTeam(this);
    return *this;
}

Team& Team::operator-=(Player* p) {
    if (removeMember(p)) p->leaveTeam();
    return *this;
}

bool Team::isFull() const { return memberCount >= maxSize; }

bool Team::isMember(const Player* p) const {
    for (int i = 0; i < memberCount; ++i)
        if (members[i] == p) return true;
    return false;
}

int Team::getMemberCount() const { return memberCount; }

Player* Team::getMember(int index) const {
    if (index < 0 || index >= memberCount) return nullptr;
    return members[index];
}

int Team::getTeamId() const { return teamId; }
string Team::getTeamName() const { return teamName; }
Captain* Team::getCaptain() const { return captain; }
int Team::getMaxSize() const { return maxSize; }
int Team::getMemberCapacity() const { return memberCapacity; }
void Team::setTeamName(const string& name) { teamName = name; }

ostream& operator<<(ostream& os, const Team& t) {
    os << "Team " << t.teamId << " | " << t.teamName
       << " | Captain: " << (t.captain ? t.captain->getName() : string("None"))
       << " | Members: " << t.memberCount << "/" << t.maxSize << "\n";
    os << "   Players: ";
    for (int i = 0; i < t.memberCount; ++i) {
        if (i > 0) os << ", ";
        os << t.members[i]->getName();
    }
    os << "\n";
    return os;
}
