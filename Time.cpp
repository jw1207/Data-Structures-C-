#include "Time.h"

//Default constructor
Time::Time()
{
    hours = 0;
    minutes = 0;
}
//Parameterised constructor
Time::Time(const int hours, const int minutes)
{
    this->hours = hours;
    this->minutes = minutes;
}
// Accessor for hours
int Time::GetHours()const
{
    return this->hours;
}
// Accessor for minutes
int Time::GetMinutes()const
{
    return this->minutes;
}
// Mutator for hours
void Time::SetHours(const int h)
{
    this->hours = h;
}
// Mutator for minutes
void Time::SetMinutes(const int m)
{
    this->minutes = m;
}
// Less than overloaded operator
bool Time::operator<(const Time& other) const
{
    if (hours < other.hours)
    {
        return true;
    }

    if (hours > other.hours)
    {
        return false;
    }

    return minutes < other.minutes;
}
// More than overloaded operator
bool Time::operator>(const Time& other) const
{
    if (hours > other.hours)
    {
        return true;
    }

    if (hours < other.hours)
    {
        return false;
    }

    return minutes > other.minutes;
}
// Equals to overloaded operator
bool Time::operator==(const Time& other) const
{
    return (hours == other.hours && minutes == other.minutes);
}
// Overloaded insertion operator for time insertion
std::istream & operator >> (std::istream & input, Time & t)
{
    std::string hours;
    std::string minutes;

    getline(input, hours, ':');
    getline(input, minutes);

    t.SetHours(stoi(hours));
    t.SetMinutes(stoi(minutes));

    return input;
}
