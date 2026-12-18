
#include "User.h"

// Initialize the static counter
int User::totalUsers = 0;

// Default Constructor
User::User()
{
    userId = 0;
    name = "";
    area = "";

    totalUsers++;
}

// Parameterized Constructor
User::User(int id, string n, string a)
{
    userId = id;
    name = n;
    area = a;

    totalUsers++;
}

// Virtual Destructor
User::~User()
{
}

// Setters
void User::setName(string n)
{
    name = n;
}

void User::setArea(string a)
{
    area = a;
}

// Getters
int User::getUserId() const
{
    return userId;
}

string User::getName() const
{
    return name;
}

string User::getArea() const
{
    return area;
}

// Static Getter
int User::getTotalUsers()
{
    return totalUsers;
}
