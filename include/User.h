#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

using namespace std;

class User
{
protected:
    int userId;
    string name;
    string area;

    static int totalUsers;

public:
    User();
    User(int id, string n, string a);

    virtual ~User();

    virtual void displayInfo() const = 0;
    virtual string getRole() const = 0;

    int getUserId() const;
    string getName() const;
    string getArea() const;

    void setName(string n);
    void setArea(string a);

    static int getTotalUsers();
};



