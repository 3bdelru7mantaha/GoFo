// Controller class implementation file
// Contains Controller member functions implementation

#include "GoFooSystem.h"
#include "User.h"
#include "Player.h"
#include "Captain.h"
#include "Pitch.h"
#include "Team.h"
#include "Booking.h"
#include "TimeSlot.h"
#include "Enums.h"

#include <iostream>
#include <string>

using namespace std;

// Capacities live in an unnamed namespace so that no extra static data
// member is created (DD-9).
namespace {
const int MAX_PLAYERS  = 100;
const int MAX_PITCHES  = 50;
const int MAX_TEAMS    = 100;
const int MAX_BOOKINGS = 300;

const int MIN_TEAM_SIZE = 5;
const int MAX_TEAM_SIZE = 11;
const int MIN_MEMBERS_TO_BOOK = 2;

bool isBlankChar(char c) {
    return c == ' ' || c == '\t' || c == '\r';
}

string trimText(const string& s) {
    int b = 0, e = (int)s.size();
    while (b < e && isBlankChar(s[b])) ++b;
    while (e > b && isBlankChar(s[e - 1])) --e;
    return s.substr(b, e - b);
}
} // namespace

// ------------------------- construction -------------------------------
GoFooSystem::GoFooSystem()
    : players(nullptr), playerCount(0),
      pitches(nullptr), pitchCount(0),
      teams(nullptr), teamCount(0),
      bookings(nullptr), bookingCount(0),
      nextPlayerId(1), nextPitchId(1), nextTeamId(1), nextBookingId(1),
      inputEnded(false) {
    players  = new Player*[MAX_PLAYERS];
    pitches  = new Pitch*[MAX_PITCHES];
    teams    = new Team*[MAX_TEAMS];
    bookings = new Booking*[MAX_BOOKINGS];
    for (int i = 0; i < MAX_PLAYERS; ++i)  players[i]  = nullptr;
    for (int i = 0; i < MAX_PITCHES; ++i)  pitches[i]  = nullptr;
    for (int i = 0; i < MAX_TEAMS; ++i)    teams[i]    = nullptr;
    for (int i = 0; i < MAX_BOOKINGS; ++i) bookings[i] = nullptr;

    // Sample pitches: different sizes and prices.
    pitches[pitchCount++] = new Pitch(nextPitchId++, "Nasr City Court",  "Nasr City", PitchSize::FIVE,   200.0);
    pitches[pitchCount++] = new Pitch(nextPitchId++, "Zamalek Park",     "Zamalek",   PitchSize::FIVE,   250.0);
    pitches[pitchCount++] = new Pitch(nextPitchId++, "Maadi Arena",      "Maadi",     PitchSize::SEVEN,  350.0);
    pitches[pitchCount++] = new Pitch(nextPitchId++, "Giza Sports Club", "Giza",      PitchSize::ELEVEN, 800.0);
    pitches[pitchCount++] = new Pitch(nextPitchId++, "New Cairo Field",  "New Cairo", PitchSize::ELEVEN, 900.0);
}

// Order: bookings, teams, players, pitches, then the four arrays.
GoFooSystem::~GoFooSystem() {
    for (int i = 0; i < bookingCount; ++i) delete bookings[i];
    for (int i = 0; i < teamCount; ++i)    delete teams[i];
    for (int i = 0; i < playerCount; ++i)  delete players[i];   // virtual destructor
    for (int i = 0; i < pitchCount; ++i)   delete pitches[i];
    delete[] bookings;
    delete[] teams;
    delete[] players;
    delete[] pitches;
}

// ---------------------------- input helpers ---------------------------
bool GoFooSystem::readInt(const string& prompt, int& value) {
    cout << prompt;
    if (!(cin >> value)) {
        if (cin.eof()) {           // closed input: never loop forever
            inputEnded = true;
            return false;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please type a whole number.\n";
        return false;
    }
    cin.ignore(10000, '\n');       // so a later getline does not read an empty line
    return true;
}

bool GoFooSystem::readLine(const string& prompt, string& text) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        inputEnded = true;
        return false;
    }
    text = trimText(line);
    if (text.empty()) {
        cout << "Invalid input. This field cannot be empty.\n";
        return false;
    }
    return true;
}

void GoFooSystem::showMenu() const {
    cout << "\n===== GoFoo - Football Hour Booking =====\n"
              << " 1. Register Player\n"
              << " 2. Create a Team\n"
              << " 3. Join a Team\n"
              << " 4. Leave a Team\n"
              << " 5. Book a Football Hour\n"
              << " 6. Cancel a Booking\n"
              << " 7. View Pitches\n"
              << " 8. View All Teams\n"
              << " 9. View Bookings\n"
              << "10. View All Players\n"
              << "11. Exit\n";
}

void GoFooSystem::showUser(const User* u) const {
    if (u != nullptr) u->displayInfo();     // dynamic dispatch: Player or Captain
}

// ------------------------------ menu loop -----------------------------
void GoFooSystem::run() {
    bool running = true;
    while (running && !inputEnded) {
        showMenu();
        int choice = 0;
        if (!readInt("Enter your choice (1-11): ", choice)) {
            if (inputEnded) break;
            choice = 0;                 // a failed read counts as choice 0
        }
        switch (choice) {
            case 1:  registerPlayer(); break;
            case 2:  createTeam();     break;
            case 3:  joinTeam();       break;
            case 4:  leaveTeam();      break;
            case 5:  bookHour();       break;
            case 6:  cancelBooking();  break;
            case 7:  viewPitches();    break;
            case 8:  viewAllTeams();   break;
            case 9:  viewBookings();   break;
            case 10: displayAllUsers(); break;
            case 11:
                cout << "Goodbye!\n";
                running = false;
                break;
            default:
                cout << "Invalid choice. Please choose a number from 1 to 11.\n";
                break;
        }
    }
}

// ------------------------------ finders -------------------------------
Player* GoFooSystem::findPlayer(int id) const {
    for (int i = 0; i < playerCount; ++i)
        if (players[i]->getUserId() == id) return players[i];
    return nullptr;
}

Pitch* GoFooSystem::findPitch(int id) const {
    for (int i = 0; i < pitchCount; ++i)
        if (pitches[i]->getPitchId() == id) return pitches[i];
    return nullptr;
}

Team* GoFooSystem::findTeam(int id) const {
    for (int i = 0; i < teamCount; ++i)
        if (teams[i]->getTeamId() == id) return teams[i];
    return nullptr;
}

Booking* GoFooSystem::findBooking(int id) const {
    for (int i = 0; i < bookingCount; ++i)
        if (bookings[i]->getBookingId() == id) return bookings[i];
    return nullptr;
}

// ------------------------- 1. register player -------------------------
void GoFooSystem::registerPlayer() {
    if (playerCount >= MAX_PLAYERS) {
        cout << "System full: no more players can be registered.\n";
        return;
    }

    string name, area;
    if (!readLine("Name: ", name)) return;
    if (!readLine("Area: ", area)) return;

    cout << "Position: 1 Goalkeeper, 2 Defender, 3 Midfielder, 4 Forward\n";
    int posNumber;
    if (!readInt("Position (1-4): ", posNumber)) return;
    bool ok = false;
    PlayerPosition pos = stringToPosition(to_string(posNumber), &ok);
    if (!ok) {
        cout << "Invalid position. Please choose 1 to 4.\n";
        return;
    }

    int role;
    if (!readInt("Role (1 Player, 2 Captain): ", role)) return;
    if (role != 1 && role != 2) {
        cout << "Invalid role. Please choose 1 or 2.\n";
        return;
    }

    // DD-4: build a temporary Player (ID and counter set once), then copy it.
    Player temp(nextPlayerId, name, area, pos);
    Player* created = nullptr;
    if (role == 2) created = new Captain(temp);     // converting constructor
    else           created = new Player(temp);

    players[playerCount++] = created;
    ++nextPlayerId;

    cout << "Registered successfully:\n";
    showUser(created);
}

// --------------------------- 2. create team ---------------------------
void GoFooSystem::createTeam() {
    if (teamCount >= MAX_TEAMS) {
        cout << "System full: no more teams can be created.\n";
        return;
    }

    int id;
    if (!readInt("Captain ID: ", id)) return;
    Player* player = findPlayer(id);
    if (player == nullptr) {
        cout << "Player " << id << " was not found.\n";
        return;
    }

    // R3: the only down-cast in the project.
    Captain* captain = dynamic_cast<Captain*>(player);
    if (captain == nullptr) {
        cout << "Only a Captain can create a team (R3).\n";
        return;
    }
    if (captain->hasTeam()) {
        cout << "This captain already has a team (R1).\n";
        return;
    }

    string teamName;
    if (!readLine("Team name: ", teamName)) return;
    int maxSize;
    if (!readInt("Maximum team size (5-11): ", maxSize)) return;
    if (maxSize < MIN_TEAM_SIZE || maxSize > MAX_TEAM_SIZE) {
        cout << "Team size must be between " << MIN_TEAM_SIZE << " and "
                  << MAX_TEAM_SIZE << " (R2).\n";
        return;
    }

    Team* team = new Team(nextTeamId, teamName, captain, maxSize);
    teams[teamCount++] = team;
    captain->joinTeam(team);        // DD-5: done after the Team is fully built
    ++nextTeamId;

    cout << "Team created:\n" << *team;
}

// ---------------------------- 3. join team ----------------------------
void GoFooSystem::joinTeam() {
    int playerId, teamId;
    if (!readInt("Player ID: ", playerId)) return;
    if (!readInt("Team ID: ", teamId)) return;

    Player* player = findPlayer(playerId);
    if (player == nullptr) {
        cout << "Player " << playerId << " was not found.\n";
        return;
    }
    Team* team = findTeam(teamId);
    if (team == nullptr) {
        cout << "Team " << teamId << " was not found.\n";
        return;
    }

    if (player->hasTeam()) {
        cout << "This player already has a team (R1).\n";
        return;
    }
    if (team->isFull()) {
        cout << "This team is full (R2).\n";
        return;
    }
    if (team->isMember(player)) {
        cout << "This player is already a member of the team.\n";
        return;
    }

    *team += player;
    cout << player->getName() << " joined the team:\n" << *team;
}

// --------------------------- 4. leave team ----------------------------
void GoFooSystem::leaveTeam() {
    int playerId;
    if (!readInt("Player ID: ", playerId)) return;

    Player* player = findPlayer(playerId);
    if (player == nullptr) {
        cout << "Player " << playerId << " was not found.\n";
        return;
    }
    if (!player->hasTeam()) {
        cout << "This player is not in a team.\n";
        return;
    }

    Team* team = player->getCurrentTeam();
    if (team->getCaptain() == player) {
        cout << "The captain cannot leave his own team (R5).\n";
        return;
    }

    *team -= player;
    cout << player->getName() << " left the team.\n";
}

// ---------------------------- 5. book hour ----------------------------
void GoFooSystem::bookHour() {
    if (bookingCount >= MAX_BOOKINGS) {
        cout << "System full: no more bookings can be created.\n";
        return;
    }

    int playerId, pitchId;
    if (!readInt("Captain ID: ", playerId)) return;
    if (!readInt("Pitch ID: ", pitchId)) return;

    Player* player = findPlayer(playerId);
    if (player == nullptr) {
        cout << "Player " << playerId << " was not found.\n";
        return;
    }
    Pitch* pitch = findPitch(pitchId);
    if (pitch == nullptr) {
        cout << "Pitch " << pitchId << " was not found.\n";
        return;
    }

    if (!player->canBookPitch()) {
        cout << "Only a Captain can book a pitch (R4).\n";
        return;
    }
    if (!player->hasTeam()) {
        cout << "This captain has no team yet.\n";
        return;
    }
    Team* team = player->getCurrentTeam();
    if (team->getCaptain() != player) {
        cout << "Only the captain of the team can book for it (R4).\n";
        return;
    }
    if (team->getMemberCount() < MIN_MEMBERS_TO_BOOK) {
        cout << "A team needs at least " << MIN_MEMBERS_TO_BOOK
                  << " members to book a pitch (R6).\n";
        return;
    }

    cout << "Day: 1 Saturday, 2 Sunday, 3 Monday, 4 Tuesday, "
                 "5 Wednesday, 6 Thursday, 7 Friday\n";
    int dayNumber, hour;
    if (!readInt("Day (1-7): ", dayNumber)) return;
    if (!readInt("Hour (8-23): ", hour)) return;

    bool ok = false;
    Weekday day = stringToWeekday(to_string(dayNumber), &ok);
    if (!ok) {
        cout << "Invalid day. Please choose 1 to 7 (R7).\n";
        return;
    }
    TimeSlot slot(day, hour);
    if (!slot.isValid()) {
        cout << "Invalid hour. The hour must be from 8 to 23 (R7).\n";
        return;
    }

    if (!isSlotAvailable(pitch, slot)) {
        cout << "This pitch is already booked at " << slot.toString() << " (R8).\n";
        return;
    }

    // All rules passed: change data now, counters exactly once (DD-6).
    Booking* booking = new Booking(nextBookingId, team, pitch, slot);
    bookings[bookingCount++] = booking;
    ++nextBookingId;

    for (int i = 0; i < team->getMemberCount(); ++i)
        team->getMember(i)->addMatch();
    team->getCaptain()->addBookingMade();

    cout << "Booking confirmed:\n" << *booking;
}

// -------------------------- 6. cancel booking -------------------------
void GoFooSystem::cancelBooking() {
    int playerId, bookingId;
    if (!readInt("Captain ID: ", playerId)) return;
    if (!readInt("Booking ID: ", bookingId)) return;

    Player* player = findPlayer(playerId);
    if (player == nullptr) {
        cout << "Player " << playerId << " was not found.\n";
        return;
    }
    Booking* booking = findBooking(bookingId);
    if (booking == nullptr) {
        cout << "Booking " << bookingId << " was not found.\n";
        return;
    }

    Team* team = booking->getTeam();
    if (!player->canBookPitch() || team == nullptr || team->getCaptain() != player) {
        cout << "Only the captain of the booking's team can cancel it (R4, R10).\n";
        return;
    }
    if (booking->getStatus() != BookingStatus::CONFIRMED) {
        cout << "Only a CONFIRMED booking can be cancelled (R10).\n";
        return;
    }

    booking->cancel();      // counters are history and stay unchanged (DD-7)
    cout << "Booking " << booking->getBookingId() << " was cancelled. The slot is free again.\n";
}

// ------------------------------- views --------------------------------
void GoFooSystem::viewPitches() {
    if (pitchCount == 0) {
        cout << "No pitches yet.\n";
        return;
    }
    cout << "ID | Name | Area | Size | Price\n";
    for (int i = 0; i < pitchCount; ++i) pitches[i]->displayPitch();
}

void GoFooSystem::viewAllTeams() {
    if (teamCount == 0) {
        cout << "No teams yet.\n";
        return;
    }
    for (int i = 0; i < teamCount; ++i) cout << *teams[i];
}

void GoFooSystem::viewBookings() {
    if (bookingCount == 0) {
        cout << "No bookings yet.\n";
        return;
    }
    for (int i = 0; i < bookingCount; ++i) cout << *bookings[i];
}

void GoFooSystem::displayAllUsers() const {
    if (playerCount == 0) {
        cout << "No players yet.\n";
        return;
    }
    for (int i = 0; i < playerCount; ++i) showUser(players[i]);
}

// ---------------------------- slot checking ---------------------------
bool GoFooSystem::isSlotAvailable(const Pitch* p, const TimeSlot& s) const {
    for (int i = 0; i < bookingCount; ++i) {
        if (bookings[i]->getStatus() == BookingStatus::CONFIRMED &&
            bookings[i]->getPitch() == p &&
            s == bookings[i]->getSlot())
            return false;       // a CANCELLED booking is skipped, so it frees the slot (R8)
    }
    return true;
}