#ifndef BOOKING_H
#define BOOKING_H

#include <iostream>
#include "Enums.h"
#include "TimeSlot.h"

class Team;
class Pitch;

class Booking
{
private:
    int bookingId;
    Team* team;
    Pitch* pitch;
    TimeSlot slot;
    BookingStatus status;

    static int totalBookings;

public:
    // Constructors
    Booking();

    Booking(int bookingId, Team* team,
            Pitch* pitch, TimeSlot slot);

    // Getters
    int getBookingId() const;
    Team* getTeam() const;
    Pitch* getPitch() const;
    TimeSlot getSlot() const;
    BookingStatus getStatus() const;

    // Calculates the total booking cost
    double calculateTotalCost() const;

    // Calculates the cost for each player
    double calculateCostPerPlayer() const;

    // Cancels the booking
    void cancel();

    // Compares two bookings
    bool operator==(const Booking& right) const;
    bool operator>(const Booking& right) const;

    // Displays booking information
    friend std::ostream& operator<<(std::ostream& out,
                                    const Booking& booking);

    // Returns the total number of bookings
    static int getTotalBookings();
};

#endif



