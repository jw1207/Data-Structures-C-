#ifndef FORMULAS_H_INCLUDED
#define FORMULAS_H_INCLUDED

#include "ReadWindData.h"
#include "Vector.h"
#include "DataType.h"
#include <cmath>

    /**
     * @file Formulas.h
     * @brief Provides mathematical utility functions for analyzing wind data.
     *
     * This header defines the Formulas class, which contains static methods
     * for performing common statistical and mathematical calculations on wind data.
     * Functions include summation, mean calculation, variance summation, and
     * square root evaluation.
     *
     * These methods are designed to be utility-style (static), so they can be called
     * without creating an instance of the Formulas class.
     *
     * @author Justin
     * @version 01
     * @date 03/10/2025 Justin, Created statistical utility functions
     *
     * @todo Add functions for standard deviation, variance, and correlation.
     * @todo Optimize for large datasets (consider streaming vs in-memory).
     *
     * @bug No known bugs at this time.
     */

class Formulas
{
 public:
     /**
     * @brief Computes the total sum of wind speeds in the dataset.
     *
     * Iterates over all wind records in the given dataset and calculates
     * the total sum of their speed values.
     *
     * @param weather_data Reference to a WindlogType container of wind records.
     * @return The total sum of all wind speeds in the dataset.
     */
     static float SumArray(const WeatherlogType & weather_data, DataType DT);
    /**
     * @brief Calculates the mean wind speed.
     *
     * Uses the total sum of wind speeds and the number of records in the dataset
     * to compute the arithmetic mean.
     *
     * @param TotalSum Pre-computed sum of all wind speeds.
     * @param weather_data Reference to a WindlogType container of wind records.
     * @return The mean wind speed.
     */
     static float MeanArray(const WeatherlogType & weather_data, DataType DT);
    /**
     * @brief Computes the summation of squared deviations from the mean.
     *
     * Iterates through all records and calculates the sum of
     * (speed - mean)^2, which is useful in variance and standard deviation calculations.
     *
     * @param weather_data Reference to a WindlogType container of wind records.
     * @param mean The mean wind speed.
     * @return The summation of squared deviations from the mean.
     */
     static float Summation(const WeatherlogType & weather_data, DataType DT);
    /**
     * @brief Calculates the square root of a given value.
     *
     * A wrapper around the standard math library's square root function
     * for clarity and consistency within the project.
     *
     * @param summation The value for which the square root will be computed.
     * @return The square root of the provided value.
     */
     static float SquareRoot(float summation);

};


#endif // FORMULAS_H_INCLUDED
