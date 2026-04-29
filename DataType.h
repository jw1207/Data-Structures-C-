#ifndef DATATYPE_H_INCLUDED
#define DATATYPE_H_INCLUDED

    /**
	 * @enum DataType
	 * @brief  Represents the different types of weather data available.
	 *
	 * This enumeration is used throughout the weather logging program to
	 * indicate which specific data type (e.g., wind speed, air temperature,
	 * or solar radiation) is being accessed or processed.
	 *
	 * @author Justin
	 * @version 01
	 * @date 05/10/2025
	 *
	 * @bug No known bugs.
	 */

enum DataType
{
    WINDSPEED,
    AIRTEMPERATURE,
    SOLARRADIATION
};

#endif // DATATYPE_H_INCLUDED
