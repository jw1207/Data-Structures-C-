#ifndef MODELHELPERFORMULA_H_INCLUDED
#define MODELHELPERFORMULA_H_INCLUDED

#include "WeatherRecord.h"
#include "Vector.h"
#include "Bst.h"
#include "DateTime.h"
#include "Map.h"

    /**
     * @class ModelHelperFormula
     * @brief  Provides high-level data extraction and aggregation utilities for weather statistics.
     *
     * The ModelHelperFormula class serves as a bridge between raw weather data stored in
     * Maps<DateTime, Bst<WeatherRecord>> and the statistical computation layer (FormulasHelper).
     *
     * It provides specialized functions that:
     *  - Traverse the hierarchical data structure using BST traversals.
     *  - Extract relevant weather attributes (wind, temperature, solar radiation) into float vectors.
     *  - Filter data by year and/or month for downstream analysis.
     *
     * These methods utilize function pointers to determine what type of data to extract
     * (e.g., wind speed, temperature, solar radiation), maintaining modularity and reusability.
     *
     * @note This class does not compute formulas itself. It only organizes data for
     *       FormulasHelper to perform calculations such as mean, standard deviation,
     *       or sample Pearson correlation coefficient (sPCC).
     *
     * @see FormulasHelper
     * @see ModelHelper
     * @see WeatherRecord
     *
     * @todo Extend to support extraction by date range or custom user filters.
     * @bug No known bugs.
     * @version 01
     * @date 11/11/2025 Justin, Created and documented
     */

class ModelHelperFormula
{
public:
    /**
     * @brief  Extracts all records for a specified month (across all years) into a float vector.
     *
     * Iterates through the entire weather dataset and uses the provided traversal helper
     * to determine which attribute (wind, temperature, solar) to extract.
     * Each matching record is appended into the returned Vector<float>.
     *
     * @param weather_data Reference to the hierarchical Maps<DateTime, Bst<WeatherRecord>> dataset.
     * @param month        Month number (1–12) to filter data for extraction.
     * @param traverseHelper Pointer to a function defining what data field to extract
     *                       (e.g., addWindVector, addTempVector, addSolarVector).
     *
     * @return Vector<float> containing extracted numeric values for the specified month.
     *
     * @pre  Each DateTime key must contain valid month and data values.
     * @post Returned vector may be empty if no data matches the given month.
     */
    static Vector<float> extractToVectorMonth(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int month, void(*traverseHelper)(const WeatherRecord&, void* secFunc));
    /**
     * @brief  Extracts all records for a specified year and month combination into a float vector.
     *
     * This function traverses the map structure and applies the traversal helper
     * function to each WeatherRecord that matches the provided year and month.
     *
     * @param weather_data Reference to the Maps<DateTime, Bst<WeatherRecord>> dataset.
     * @param year         Target year for data extraction.
     * @param month        Target month for data extraction.
     * @param traverseHelper Function pointer that defines which attribute of WeatherRecord
     *                       to append to the float vector.
     *
     * @return Vector<float> containing all matching records’ selected attribute values.
     */
    static Vector<float> extractToVectorYearMonth(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int year, int month, void(*traverseHelper)(const WeatherRecord&, void* secFunc));
    /**
     * @brief  Traversal helper for extracting and converting wind speed values.
     *
     * Multiplies the wind speed by 3.6 to convert from m/s to km/h before storing it.
     *
     * @param record  WeatherRecord currently being visited in the BST.
     * @param secFunc Void pointer to a Vector<float> where values are stored (cast inside function).
     */
    static void addWindVector(const WeatherRecord& record, void* secFunc);
    /**
     * @brief  Traversal helper for extracting air temperature values.
     *
     * @param record  WeatherRecord currently being processed.
     * @param secFunc Void pointer to the output Vector<float> container.
     */
    static void addTempVector(const WeatherRecord& record, void* secFunc);
    /**
     * @brief  Traversal helper for extracting solar radiation values above 100 W/m².
     *
     * Converts the solar radiation reading from W/10 min /m² to kWh/m² before appending.
     *
     * @param record  WeatherRecord currently being processed.
     * @param secFunc Void pointer to the output Vector<float> container.
     */
    static void addSolarVector(const WeatherRecord& record, void* secFunc);
    /**
     * @brief  Traversal helper for extracting wind speeds only when solar radiation ≥ 100 W/m².
     *
     * Useful for correlation analysis (e.g., between wind speed and solar radiation).
     *
     * @param record  Current WeatherRecord during traversal.
     * @param secFunc Pointer to the target Vector<float>.
     */
    static void addWindSolarVector(const WeatherRecord& record, void* secFunc);
    /**
     * @brief  Traversal helper for extracting air temperature when solar radiation ≥ 100 W/m².
     *
     * Used in computing correlation between temperature and solar radiation.
     *
     * @param record  Current WeatherRecord during traversal.
     * @param secFunc Pointer to the target Vector<float>.
     */
    static void addTempSolarVector(const WeatherRecord& record, void* secFunc);


};
#endif // MODELHELPERFORMULA_H_INCLUDED
