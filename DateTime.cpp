#include "DateTime.h"
// default constructor
DateTime::DateTime()
{
    date = Date();
    time = Time();
}
//Parameterised constructor with objects
DateTime::DateTime(const Date& d, const Time& t)
{
    date = d;
    time = t;
}
//Parameterised constructor with values
DateTime::DateTime(int day, int month, int year, int hour, int minute)
{
    date = Date(day, month, year);
    time = Time(hour, minute);
}
//Accessor for Date
const Date& DateTime::GetDate() const
{
    return date;
}
//Accessor for Time
const Time& DateTime::GetTime() const
{
    return time;
}
//Accessor for day
int DateTime::GetDay() const
{
    return date.GetDay();
}
//Accessor for month
int DateTime::GetMonth() const
{
    return date.GetMonth();
}
//Accessor for year
int DateTime::GetYear() const
{
    return date.GetYear();
}
//Accessor for hours
int DateTime::GetHour() const
{
    return time.GetHours();
}
//Accessor for minute
int DateTime::GetMinute() const
{
    return time.GetMinutes();
}
//Overloaded less than operator. Needed for comparison
bool DateTime::operator <(const DateTime & otherDateTime) const
{
    if(date < otherDateTime.date)
    {
        return true;
    }
    else if(date > otherDateTime.date)
    {
        return false;
    }
    return time < otherDateTime.time;
}
//Overloaded more than operator. Needed for comparison
bool DateTime::operator >(const DateTime & otherDateTime) const
{
    if(date > otherDateTime.date)
    {
        return true;
    }
    else if(date < otherDateTime.date)
    {
        return false;
    }
    return time > otherDateTime.time;
}
//Overloaded equals operator. Needed for comparison
bool DateTime::operator==(const DateTime & otherDateTime) const
{
    return (date == otherDateTime.date) && (time == otherDateTime.time);
}
