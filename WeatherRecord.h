#ifndef WEATHERRECORD_H_INCLUDED
#define WEATHERRECORD_H_INCLUDED

#include "Date.h"
#include "Time.h"

    /**
     * @class WeatherRecord
     * @brief  Represents a single weather observation entry.
     *
     * This class encapsulates all relevant weather data for a specific
     * date and time, including wind speed, air temperature, and solar radiation.
     *
     * It provides getter and setter methods for each field, allowing controlled
     * access and modification of weather attributes.
     *
     * WeatherRecord objects are typically stored inside Vector or BST structures
     * and are used for analysis, aggregation, and statistical computation
     * throughout the WeatherLog system.
     *
     * @note Units of measurement:
     *       - Wind Speed: meters per second (m/s) or converted to km/h
     *       - Air Temperature: degrees Celsius (°C)
     *       - Solar Radiation: watts per square meter (W/m²)
     *
     * @bug No known bugs.
     */

class WeatherRecord
{
public:
    /**
    * @brief  Default constructor.
    *
    * Initializes all fields to default values.
    * Date and Time are set to their default constructors, and
    * numeric values are initialized to zero.
    */
    WeatherRecord();
    /**
    * @brief  Constructs a WeatherRecord object with specified attributes.
    *
    * @param date The Date object representing the record’s observation date.
    * @param time The Time object representing the observation time.
    * @param wind Wind speed value for the record.
    * @param air Air temperature value for the record.
    * @param solar Solar radiation value for the record.
    */
    WeatherRecord(const Date& date, const Time& time, float wind, float air, float solar);
    /**
    * @brief  Retrieves the date of the weather record.
    * @return A Date object representing the record’s date.
    */
    Date GetDate() const;
    /**
    * @brief  Retrieves the time of the weather record.
    * @return A Time object representing the record’s time.
    */
    Time GetTime() const;
    /**
    * @brief  Retrieves the wind speed of the weather record.
    * @return The wind speed value (in m/s or km/h).
    */
    float GetWindSpeed() const;
    /**
    * @brief  Retrieves the air temperature of the weather record.
    * @return The air temperature value (in °C).
    */
    float GetAirTemp() const;
    /**
    * @brief  Retrieves the solar radiation of the weather record.
    * @return The solar radiation value (in W/m²).
    */
    float GetSolar() const;
    /**
    * @brief  Updates the date of the weather record.
    * @param date The new Date value to assign.
    */
    void SetDate(const Date& date);
    /**
    * @brief  Updates the time of the weather record.
    * @param time The new Time value to assign.
    */
    void SetTime(const Time& time);
    /**
    * @brief  Updates the wind speed of the weather record.
    * @param w The new wind speed value.
    */
    void SetWindSpeed(float w);
    /**
    * @brief  Updates the air temperature of the weather record.
    * @param a The new air temperature value.
    */
    void SetAirTemp(float a);
    /**
    * @brief  Updates the solar radiation of the weather record.
    * @param s The new solar radiation value.
    */
    void SetSolar(float s);
    /**
    * @brief Equality comparison operator.
    *
    * Compares two WeatherRecord objects and returns true if all attributes
    * (date, time, and measurement values) are equal.
    *
    * @param other The WeatherRecord object to compare with.
    * @return True if both records are identical, false otherwise.
    */
    bool operator == (const WeatherRecord& other) const;
    /**
    * @brief Less-than comparison operator.
    *
    * Enables ordering of WeatherRecord objects, primarily based on
    * date and time sequence.
    *
    * @param other The WeatherRecord object to compare with.
    * @return True if this record precedes the other, false otherwise.
    */
    bool operator < (const WeatherRecord& other) const;
    /**
    * @brief Greater-than comparison operator.
    *
    * Enables ordering of WeatherRecord objects, primarily based on
    * date and time sequence.
    *
    * @param other The WeatherRecord object to compare with.
    * @return True if this record follows the other, false otherwise.
    */
    bool operator > (const WeatherRecord& other) const;

private:
    /// Stores the observation date.
    Date d;
    /// Stores the observation time.
    Time t;
    /// Wind speed measurement for the record (m/s or km/h).
    float windSpeed;
    /// Air temperature measurement for the record (°C).
    float airTemp;
    /// Solar radiation measurement for the record (W/m²).
    float solarRad;
};

#endif // WEATHERRECORD_H_INCLUDED
