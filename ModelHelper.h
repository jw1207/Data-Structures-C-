#ifndef MODELHELPER_H_INCLUDED
#define MODELHELPER_H_INCLUDED

#include "Vector.h"
#include "WeatherRecord.h"
#include "Map.h"
#include "Bst.h"
#include "DateTime.h"

    /**
     * @class ModelHelper
     * @brief  Provides data filtering and validation utilities for the WeatherLog system.
     *
     * The ModelHelper class offers static functions that facilitate data extraction, filtering,
     * and validation from complex weather data structures. It is primarily responsible for
     * organizing records by temporal parameters (month, year, etc.) before analytical processing.
     *
     * Each method operates on the hierarchical Maps<DateTime, Bst<WeatherRecord>> structure,
     * enabling efficient retrieval of relevant records without modifying the original dataset.
     *
     * @note This class focuses on data segmentation and existence checks rather than computation.
     *
     * @author Justin
     * @version 01
     * @date 09/11/2025 Justin, Created and documented
     *
     * @bug No known bugs.
     * @todo Extend functionality to support filtering by date ranges or custom time intervals.
     */

class ModelHelper
{
public:
        /**
         * @brief  Filters and returns all weather records that match a given month across all years.
         *
         * This function iterates through the provided weather data map, identifies all DateTime keys
         * corresponding to the specified month (regardless of year), and aggregates the matching
         * WeatherRecord objects into a single vector.
         *
         * This allows long-term or inter-annual trend analysis (e.g., comparing all January readings
         * across multiple years).
         *
         * @param weather_data Reference to a Maps<DateTime, Bst<WeatherRecord>> structure containing
         *                     all available weather data.
         * @param month        The target month (1–12) for which records are to be extracted.
         *
         * @return Vector<WeatherRecord> containing all records that occur in the specified month
         *         across all years.
         *
         * @pre The map must contain valid DateTime keys and WeatherRecord values.
         * @post Returns an empty vector if no records match the specified month.
         *
         * @see YearExists()
         */
    static Vector<WeatherRecord> MonthFilterByYears (const Map<DateTime, Bst<WeatherRecord>>& weather_data, int month);
        /**
         * @brief  Checks if a given year exists within the dataset.
         *
         * This function scans the provided weather data structure and determines whether at least one
         * DateTime key corresponds to the specified year. It is primarily used for validation checks
         * before performing year-based computations.
         *
         * @param weather_data Reference to a Maps<DateTime, Bst<WeatherRecord>> structure containing
         *                     all weather data.
         * @param year         The target year to search for in the dataset.
         *
         * @return True if the specified year exists; false otherwise.
         *
         * @pre  The weather_data map must be initialized and non-empty.
         * @post Returns false if no DateTime key matches the specified year.
         *
         * @see MonthFilterByYears()
         */
    static bool YearExists(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int year);
private:
        /**
         * @brief  Internal helper used for inserting WeatherRecord objects into a vector.
         *
         * This static function acts as a traversal callback when performing in-order traversals
         * on the Bst<WeatherRecord> structure. Each record visited is appended to the provided
         * Vector<WeatherRecord> through the void pointer.
         *
         * @param record  Reference to the WeatherRecord being processed during traversal.
         * @param secFunc Pointer to a Vector<WeatherRecord> object, cast internally from void*.
         *
         * @return void
         *
         * @pre secFunc must point to a valid Vector<WeatherRecord> instance.
         * @post The referenced vector will contain one additional WeatherRecord element.
         */
    static void addToVec(const WeatherRecord& record, void* secFunc);
};
#endif // MODELHELPER_H_INCLUDED
