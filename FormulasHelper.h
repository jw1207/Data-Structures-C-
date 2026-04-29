#ifndef FORMULASHELPER_H_INCLUDED
#define FORMULASHELPER_H_INCLUDED

#include "WeatherLog.h"
    /**
     * @class FormulasHelper
     * @brief  Provides statistical and mathematical helper functions for weather data analysis.
     *
     * The FormulasHelper class contains static functions for performing a range of
     * statistical and mathematical calculations on weather data stored in Vector structures.
     * These functions compute core metrics such as summation, mean, variance, standard deviation,
     * and correlation, which are essential for data analysis and reporting.
     *
     * Each method in this class is static and designed for read-only numerical computation.
     * The input data remains unmodified, ensuring safe reuse across multiple analyses.
     *
     * @note The functions assume that all input Vectors contain valid numerical data.
     *
     * @author Justin
     * @version 01
     * @date 09/11/2025 Justin, Created and documented
     *
     * @bug No known bugs.
     * @todo Extend functionality to include median, mode, and range calculations.
     */
class FormulasHelper
{
public:
    /**
    * @brief  Computes the total summation of all elements in a numeric vector.
    *
    * @param extractedData Reference to a Vector containing numeric data.
    * @return The sum of all values in the vector.
    *
    * @pre The vector must not be empty.
    * @post Returns 0.0f if the vector contains no elements.
    */
    static float sum(const Vector<float>& extractedData);
    /**
    * @brief  Calculates the arithmetic mean (average) of a numeric vector.
    *
    * The mean is computed as the total summation divided by the number of elements.
    *
    * @param extractedData Reference to a Vector containing numeric data.
    * @return The average value of the vector.
    *
    * @pre The vector must contain at least one element.
    * @post Returns 0.0f if the vector is empty.
    *
    * @see sum()
    */
    static float mean(const Vector<float>& extractedData);
    /**
    * @brief  Calculates the arithmetic mean (average) of a numeric vector.
    *
    * The mean is computed as the total summation divided by the number of elements.
    *
    * @param extractedData Reference to a Vector containing numeric data.
    * @return The average value of the vector.
    *
    * @pre The vector must contain at least one element.
    * @post Returns 0.0f if the vector is empty.
    *
    * @see sum()
    */
    static float variance(const Vector<float>& extractedData);
    /**
    * @brief  Computes the sample standard deviation of a given numeric value.
    *
    * This function calculates the square root of the variance or any summation value.
    * It is typically used to compute the dispersion of data points around the mean.
    *
    * @param summation The numeric value to compute the square root of (commonly variance).
    * @return The square root of the input value.
    *
    * @pre summation must be non-negative.
    * @post Returns NaN or undefined behavior if input is negative.
    *
    * @see variance()
    */
    static float standardDev(float summation);
    /**
    * @brief  Calculates the Sample Pearson Correlation Coefficient (SPCC) between two variables.
    *
    * The SPCC measures the linear relationship between two sets of values.
    * It returns a coefficient \( r \) in the range [−1, 1]:
    * - \( r = 1 \): Perfect positive correlation
    * - \( r = −1 \): Perfect negative correlation
    * - \( r = 0 \): No correlation
    *
    * @param x Reference to a Vector of X-variable numeric values.
    * @param y Reference to a Vector of Y-variable numeric values.
    * @return The computed Pearson correlation coefficient.
    *
    * @pre Both vectors must be of equal length and contain at least two elements.
    * @post Returns 0.0f if variance of either variable is zero.
    *
    * @see mean()
    * @see variance()
    */
    static float sPCC(const Vector<float>& x, const Vector<float>& y);
    /**
    * @brief  Computes the Mean Absolute Deviation (MAD) of a numeric vector.
    *
    * MAD represents the average absolute difference between each data point and the mean,
    * providing a simple measure of variability.
    *
    * @param temp Reference to a Vector containing numeric data.
    * @return The mean absolute deviation of the dataset.
    *
    * @pre The vector must contain at least one element.
    * @post Returns 0.0f if the vector is empty.
    *
    * @see mean()
    */
    static float mad(const Vector<float>& temp);
};

#endif // FORMULASHELPER_H_INCLUDED
