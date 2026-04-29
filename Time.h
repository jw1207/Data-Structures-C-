#ifndef TIME_H_INCLUDED
#define TIME_H_INCLUDED
#include <iostream>

    /**
     * @file Time.h
     * @brief Defines a Time class for representing hours and minutes.
     *
     * The Time class provides a lightweight abstraction for storing and manipulating
     * time values in hours and minutes. It supports construction, modification,
     * retrieval of values, and formatted input/output through stream operators.
     *
     * This class is intended for use with wind log data but is general enough
     * to be reused for other applications requiring simple time representations.
     *
     * @author Justin
     * @version 01
     * @date 03/10/2025 Justin, Created Time class with basic functionality
     *
     * @todo Add validation to ensure hours (0–23) and minutes (0–59) remain within valid ranges.
     * @todo Consider adding support for seconds if higher precision is needed.
     *
     * @bug None known at this time.
     */

     /**
     * @class Time
     * @brief Represents a simple time value with hours and minutes.
     *
     * Provides methods for setting and retrieving hours and minutes, as well as
     * stream operator overloads for formatted input and output.
     */

class Time



{
public:
    /**
     * @brief Default constructor. Initializes time to 00:00.
     */
    Time();
    /**
     * @brief Constructs a Time object with specific hour and minute values.
     *
     * @param hours The hour value (typically 0–23).
     * @param minutes The minute value (typically 0–59).
     */
    Time(const int hours, const int minutes);
    /**
     * @brief Gets the hour value.
     * @return The current hour.
     */
    int GetHours() const;
    /**
     * @brief Gets the minute value.
     * @return The current minute.
     */
    int GetMinutes() const;
    /**
     * @brief Sets the hour value.
     * @param h The new hour (should be in range 0–23).
     */
    void SetHours(const int h);
    /**
     * @brief Sets the minute value.
     * @param m The new minute (should be in range 0–59).
     */
    void SetMinutes(const int m);
    /**
    * @brief  Compares two Time objects to determine if the current time is earlier.
    *
    * @param other Reference to another Time object for comparison.
    * @return True if the current time is earlier than the other; false otherwise.
    */
    bool operator<(const Time& other) const;
    /**
    * @brief  Compares two Time objects to determine if the current time is later.
    *
    * @param other Reference to another Time object for comparison.
    * @return True if the current time is later than the other; false otherwise.
    */
    bool operator>(const Time& other) const;
    /**
    * @brief  Checks if two Time objects represent the same time.
    *
    * @param other Reference to another Time object for comparison.
    * @return True if both times are equal; false otherwise.
    */
    bool operator==(const Time& other) const;

private:
    /// Stores the hour component (0–23).
    int hours;
    /// Stores the minute component (0–59).
    int minutes;
};
    /**
     * @brief Overloaded stream insertion operator for Time.
     *
     * Allows formatted output of a Time object (e.g., "HH:MM").
     *
     * @param os Reference to output stream.
     * @param t The Time object to output.
     * @return Reference to the output stream.
     */
std::ostream & operator <<( std::ostream & os, const Time & t );
    /**
     * @brief Overloaded stream extraction operator for Time.
     *
     * Allows formatted input of a Time object (expects "HH:MM" format).
     *
     * @param input Reference to input stream.
     * @param t Reference to the Time object to populate.
     * @return Reference to the input stream.
     */
std::istream & operator >>( std::istream & input, Time & t );

#endif // TIME_H_INCLUDED
