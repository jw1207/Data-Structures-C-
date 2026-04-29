#include "Date.h"
//Default constructor to initialise day = 0, month = 1 and year = 0
Date::Date()
{
    day = 0;
    month = 1;
    year = 0;
}
//Default parameterised constructor for day, month and year
Date::Date(const int day, const int month, const int year)
{
    this->day = day;
    this->month = month;
    this->year = year;
}
//Accessor method for day
int Date::GetDay()const
{
    return this->day;
}
//Mutator method for day
void Date::SetDay(const int NewDay)
{
    this->day = NewDay;
}
//Accessor method for month
int Date::GetMonth()const
{
    return this->month;
}
//Mutator for month
void Date::SetMonth(int NewMonth)
{
    this->month = NewMonth;
}
//Accessor for year
int Date::GetYear()const
{
    return this->year;
}
//Mutator for year
void Date::SetYear(const int NewYear)
{
    this->year = NewYear;
}
//Overloaded less than operator. This is needed for comparing dates.
bool Date::operator<(const Date& other) const
{
    if(year < other.year)
    {
        return true;
    }
    else if(year > other.year)
    {
        return false;
    }
    if(month < other.month)
    {
        return true;
    }
    else if (month > other.month)
    {
        return false;
    }
    return day < other.day;

}
//Overloaded more than operator. This is needed for comparing dates.
bool Date::operator>(const Date& other) const
{
    if (year > other.year)
    {
        return true;
    }
    else if (year < other.year)
    {
        return false;
    }
    if(month > other.month)
    {
        return true;
    }
    else if (month < other.month)
    {
        return false;
    }
    return day > other.day;
}
//Overloaded equals to operator. This is needed for comparing dates.
bool Date::operator==(const Date& other) const
{
    return (year == other.year && month == other.year && day == other.day);
}
//Overloaded insertion operator
std::istream & operator >> (std::istream & input, Date & d)
{
    std::string day;
    std::string month;
    std::string year;

    getline(input, day, '/');
    getline(input, month, '/');
    getline(input, year);

    d.SetDay(stoi(day));
    d.SetMonth(stoi(month));
    d.SetYear(stoi(year));

    return input;
}

