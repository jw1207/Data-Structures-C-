#include "WeatherRecord.h"
//Default constructor for WeatherRecord
WeatherRecord::WeatherRecord()
{
    windSpeed = 0.0f;
    airTemp = 0.0f;
    solarRad = 0.0f;
}
//Paremeterised constructor for WeatherRecord. d and t are initialised using objects
WeatherRecord::WeatherRecord(const Date& date, const Time& time, float wind, float air, float solar)
{
    d = date;
    t = time;
    windSpeed = wind;
    airTemp = air;
    solarRad = solar;
}
//Accessor for date
Date WeatherRecord::GetDate() const
{
    return d;
}
//Accessor for Time
Time WeatherRecord::GetTime() const
{
    return t;
}
//Accessor for Wind Speed
float WeatherRecord::GetWindSpeed() const
{
    return windSpeed;
}
//Accessor for air temperature
float WeatherRecord::GetAirTemp() const
{
    return airTemp;
}
//Accessor for solar radiation
float WeatherRecord::GetSolar() const
{
    return solarRad;
}
//Mutator for date
void WeatherRecord::SetDate(const Date& date)
{
    d = date;
}
//Mutator for time
void WeatherRecord::SetTime(const Time& time)
{
    t = time;
}
//Mutator for wind speed
void WeatherRecord::SetWindSpeed(float w)
{
    windSpeed = w;
}
//Mutator for air temperature
void WeatherRecord::SetAirTemp(float a)
{
    airTemp = a;
}
//Mutator for solar radiation
void WeatherRecord::SetSolar(float s)
{
    solarRad = s;
}
//Overloaded comparison equals to operator
bool WeatherRecord::operator==(const WeatherRecord& other) const
{
        return (d == other.d && t == other.t &&
            windSpeed == other.windSpeed &&
            airTemp == other.airTemp &&
            solarRad == other.solarRad);
}
//Overloaded less than comparison operator
bool WeatherRecord::operator<(const WeatherRecord& other) const
{
    if (d < other.d)
    {
        return true;
    }
    if (d > other.d)
    {
        return false;
    }
    if (t < other.t)
    {
        return true;
    }
    return false;
}
//Overloaded more than comparison operator
bool WeatherRecord::operator>(const WeatherRecord& other) const
{
    if (d > other.GetDate())
    {
        return true;
    }
    if (d < other.GetDate())
    {
        return false;
    }
    return t > other.GetTime();
}
