#ifndef DATALOADINGCSV_H_INCLUDED
#define DATALOADINGCSV_H_INCLUDED

#include "WeatherRecord.h"
#include "Map.h"
#include "Bst.h"
#include "DateTime.h"
#include <string>
    /**
     * @class DataLoadingCsv
     * @brief  Handles loading and parsing of weather data from CSV files.
     *
     * The DataLoadingCsv class provides static helper functions for reading and
     * processing CSV files that contain weather data entries. Each record is parsed
     * into a WeatherRecord object and stored hierarchically in a
     * Maps<DateTime, Bst<WeatherRecord>> structure, where each DateTime key
     * represents a day and each BST stores all WeatherRecord entries for that date.
     *
     * The CSV file must contain columns for Date, Time, WindSpeed, AirTemperature,
     * and SolarRadiation. Invalid or incomplete lines are skipped, and errors are
     * reported through the error message reference.
     *
     * @note This class does not perform data computation or statistical analysis.
     *       It is responsible solely for reading, parsing, and organizing data.
     *
     * @author Justin
     * @version 01
     * @date 09/11/2025 Justin, Created and documented
     *
     * @todo Add handling for malformed or missing CSV fields.
     * @bug No known bugs.
     */

class DataLoadingCsv
{
public:
        /**
         * @brief  Reads weather data from a specified CSV file into a map of BSTs.
         *
         * This function opens the provided CSV file, validates its structure, and extracts
         * relevant weather attributes. Each valid line in the file is converted into a
         * WeatherRecord object. Records are organized within a
         * Maps<DateTime, Bst<WeatherRecord>> container, where each key represents a unique
         * date and the associated BST stores WeatherRecord entries sorted by time.
         *
         * If the file cannot be opened or an error occurs during parsing, the function
         * returns false and stores a descriptive message in the provided error string.
         *
         * @param filename   The name or path of the CSV file to be read.
         * @param weather_data Reference to a Maps<DateTime, Bst<WeatherRecord>> container
         *                     that will be populated with WeatherRecord data.
         * @param errorMessg  Reference to a string that will hold an error description
         *                     if the operation fails.
         *
         * @return True if the file was successfully read and parsed; false otherwise.
         *
         * @pre  The CSV file must exist, be accessible, and contain a valid header row.
         * @post The weather_data structure contains all valid WeatherRecord objects
         *       grouped by DateTime and stored in BSTs.
         *
         * @warning If a parsing error occurs, the resulting dataset may contain incomplete data.
         *
         * @see WeatherRecord
         * @see Maps
         * @see Bst
         */
    static bool ReadCSV(const std::string& filename, Map<DateTime,Bst<WeatherRecord>>& weather_data, std::string& errorMessg);

private:
        /**
         * @brief  Parses the header line of the CSV to identify column indices.
         *
         * This helper function scans the first row (header) of the CSV file to determine
         * the column positions of key attributes such as Wind Speed, Air Temperature,
         * Solar Radiation, and Time. These indices are later used for consistent parsing
         * of the data rows.
         *
         * @param headerRow The first line (header) from the CSV file.
         * @param WASTidx   Reference to an integer where the index of the WAST (date/time)
         *                  column will be stored.
         * @param Sidx      Reference to an integer where the index of the wind speed
         *                  column will be stored.
         * @param SRidx     Reference to an integer where the index of the solar radiation
         *                  column will be stored.
         * @param Tidx      Reference to an integer where the index of the air temperature
         *                  column will be stored.
         *
         * @return True if all required headers were successfully found; false otherwise.
         *
         * @pre  The header row must contain correctly labeled column names.
         * @post Column indices are correctly identified for parsing subsequent rows.
         */
    static bool parseHeader(const std::string& headerRow, int& WASTidx, int& Sidx, int& SRidx, int& Tidx);
};


#endif // DATALOADINGCSV_H_INCLUDED
