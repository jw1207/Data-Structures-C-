#ifndef DATE_H_INCLUDED
#define DATE_H_INCLUDED

#include <iostream>
#include <string>

    /**
     * @class Date
     * @brief  Manages date-related information including day, month, and year.
     *
     * This class represents a simple date object that stores and manages
     * day, month, and year values. It provides getter and setter methods
     * for each attribute, along with comparison and stream operators.
     *
     * The Date class is used throughout the WeatherLog system for timestamping
     * weather records and enabling chronological comparisons between entries.
     *
     * @note This class assumes basic validation and does not handle leap years
     *       or invalid calendar dates.
     *
     * @bug No known bugs.
     */

class Date
{
public:
    /**
    * @brief Default constructor.
    *
    * Constructs a new Date object with default values.
    */
    Date();
    /**
    *@brief Constructs a Date with day, month and year
    *@param day is an int containing day of the month
    *@param month is an int containing month in numbers
    *@param year is an int containing the year
    */
    Date(const int day, const int month, const int year);
    /**
    * @brief Gets the day
    * @return The day
    */
    int GetDay() const;
    /**
    * @brief Sets the day
    * @param NewDay the New Day to be set for the date
    */
    void SetDay(const int NewDay);
    /**
    * @brief Gets the month
    * @return The month
    */
    int GetMonth() const;
    /**
    * @brief Sets the Month
    * @param NewMonth the new month to be set for the date
    */
    void SetMonth(const int NewMonth);
    /**
    * @brief Gets the Year
    * @return The Year
    */
    int GetYear() const;
    /**
    * @brief Sets the Year
    * @param NewYear the new year to be set for the date
    */
    void SetYear(const int NewYear);
    /**
    * @brief  Compares two Date objects to determine if the current date is earlier.
    *
    * @param other Reference to another Date object for comparison.
    * @return True if the current date is earlier than the other date; false otherwise.
    */
    bool operator<(const Date& other) const;
    /**
    * @brief  Compares two Date objects to determine if the current date is later.
    *
    * @param other Reference to another Date object for comparison.
    * @return True if the current date is later than the other date; false otherwise.
    */
    bool operator>(const Date& other) const;
    /**
    * @brief  Checks if two Date objects are equal.
    *
    * @param other Reference to another Date object for comparison.
    * @return True if both dates represent the same day, month, and year; false otherwise.
    */
    bool operator==(const Date& other) const;

private:
    /// Stores the day of the month.
    int day;
    /// Stores the month number (1–12).
    int month;
    /// Stores the year.
    int year;
};

    /**
    *@brief Stream insertion operator
    *
    *Outputs the day, month and year of the result release date to the output stream.
    *
    *@param os Output stream.
    *@param d Date object to insert into the stream
    *@return Reference to the output stream
    */
    std::ostream & operator <<( std::ostream & os, const Date & d );
    /**
    *@brief Stream extraction operator
    *
    *Outputs the day, month and year of the result release date to the output stream.
    *
    *@param input Input stream.
    *@param d Date object to extract into the stream
    *@return Reference to the input stream
    */
    std::istream & operator >>( std::istream & input, Date & d );



#endif // DATE_H_INCLUDED
