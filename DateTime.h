#ifndef DATETIME_H_INCLUDED
#define DATETIME_H_INCLUDED

#include "Date.h"
#include "Time.h"

    /**
     * @class DateTime
     * @brief  Combines Date and Time objects into a single entity.
     *
     * The DateTime class encapsulates both a Date and a Time object to represent
     * a complete timestamp. It supports comparison operations and accessors for
     * retrieving individual components such as year, month, day, hour, and minute.
     *
     * This class is primarily used as the key in the Maps<DateTime, Bst<WeatherRecord>>
     * structure, allowing weather data to be organized chronologically.
     *
     * @note Comparison operators are defined to allow ordering and equality checks.
     *
     * @author Justin
     * @version 01
     * @date 09/11/2025 Justin, Created and documented
     *
     * @bug No known bugs.
     * @todo Add support for parsing DateTime from string inputs (e.g., "31/03/2016 09:00").
     */

class DateTime
{
public:
    /**
    * @brief Default constructor initializes date and time to default values.
    *
    * The Date and Time members are initialized using their respective
    * default constructors (e.g., 01/01/0000 00:00).
    *
    * @return void
    */
    DateTime();
    /**
    * @brief Constructs a DateTime from given Date and Time objects.
    *
    * @param d Reference to an existing Date object.
    * @param t Reference to an existing Time object.
    */
    DateTime(const Date& d, const Time& t);
    /**
    * @brief Constructs a DateTime from explicit numeric values.
    *
    * @param day    Day of the month.
    * @param month  Month number (1–12).
    * @param year   Year (e.g., 2011).
    * @param hour   Hour (0–23).
    * @param minute Minute (0–59).
    */
    DateTime(int day, int month, int year, int hour, int minute);
    /**
    * @brief Retrieves the Date component.
    * @return const Date& Reference to the internal Date object.
    */
    const Date& GetDate() const;
    /**
    * @brief Retrieves the Time component.
    * @return const Time& Reference to the internal Time object.
    */
    const Time& GetTime() const;
    /**
    * @brief Retrieves the day value.
    * @return int Day of the month.
    */
    int GetDay() const;
    /**
    * @brief Retrieves the month value.
    * @return int Month number (1–12).
    */
    int GetMonth() const;
    /**
    * @brief Retrieves the year value.
    * @return int Year (e.g., 2016).
    */
    int GetYear() const;
    /**
    * @brief Retrieves the hour value.
    * @return int Hour (0–23).
    */
    int GetHour() const;
    /**
    * @brief Retrieves the minute value.
    * @return int Minute (0–59).
    */
    int GetMinute() const;
    /**
    * @brief Less-than operator compares two DateTime objects.
    *
    * @param otherDateTime Reference to another DateTime object.
    * @return True if this DateTime occurs before the other.
    */
    bool operator <(const DateTime & otherDateTime) const;
    /**
    * @brief Greater-than operator compares two DateTime objects.
    *
    * @param otherDateTime Reference to another DateTime object.
    * @return True if this DateTime occurs after the other.
    */
    bool operator >(const DateTime & otherDateTime) const;
    /**
    * @brief Equality operator compares two DateTime objects for equality.
    *
    * @param otherDateTime Reference to another DateTime object.
    * @return True if both Date and Time components are identical.
    */
    bool operator ==(const DateTime & otherDateTime) const;

private:
    /// @brief The date portion of the timestamp.
    Date date;

    /// @brief The time portion of the timestamp.
    Time time;
};
    /**
     * @brief Stream insertion operator for displaying a DateTime object.
     *
     * Outputs the DateTime in a human-readable format (e.g., "31/03/2016 09:00").
     *
     * @param os Reference to the output stream.
     * @param dt Reference to the DateTime object to be printed.
     * @return std::ostream& Reference to the same output stream for chaining.
     */
std::ostream& operator<<(std::ostream& os, const DateTime& dt);


#endif // DATETIME_H_INCLUDED
