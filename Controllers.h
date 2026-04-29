#ifndef CONTROLLERS_H_INCLUDED
#define CONTROLLERS_H_INCLUDED
#include "WeatherRecord.h"
#include "Map.h"
#include "Bst.h"
#include "DateTime.h"

        /**
         * @class Controllers
         * @brief  Handles all user interaction logic and menu operations for the WeatherLog system.
         *
         * This class provides a collection of static functions that manage user commands,
         * perform analytical computations, and display corresponding results based on weather data.
         *
         * Each menu option corresponds to a specific weather analysis task such as calculating averages,
         * identifying maximum values, or performing correlation analysis.
         *
         * The class functions serve as the bridge between the data layer (WeatherLog, WeatherRecord)
         * and the presentation layer (Views).
         *
         * @note This class does not modify the data; it only orchestrates program flow and output.
         *
         * @author Justin
         * @version 01
         * @date 05/11/2025 Justin, Created
         *
         * @bug No known bugs.
         */

class Controllers
{
public:
        /**
         * @brief  Handles Menu Option 1 – Displays average wind speed and air temperature for each month.
         *
         * This function extracts and processes the weather data to compute and display
         * the average wind speed (in km/h) and mean air temperature for every month
         * available in the dataset.
         *
         * @param weather_data Reference to a vector of WeatherRecord objects.
         * @return void
         * @pre weather_data must be loaded and contain valid records.
         * @post Monthly averages will be displayed to the user.
         */
    static void MenuOptionOne(const Map<DateTime, Bst<WeatherRecord>>& weather_data);
        /**
         * @brief  Handles Menu Option 1 – Displays average wind speed and air temperature for each month.
         *
         * This function extracts and processes the weather data to compute and display
         * the average wind speed (in km/h) and mean air temperature for every month
         * available in the dataset.
         *
         * @param weather_data Reference to a vector of WeatherRecord objects.
         * @return void
         * @pre weather_data must be loaded and contain valid records.
         * @post Monthly averages will be displayed to the user.
         */
    static void MenuOptionTwo(const Map<DateTime, Bst<WeatherRecord>>& weather_data);
        /**
         * @brief  Handles Menu Option 3 – Computes correlation for a selected year.
         *
         * This function performs a correlation analysis (e.g., Pearson correlation coefficient)
         * between selected weather variables (such as air temperature and solar radiation)
         * for the specified year.
         *
         * @param weather_data Reference to a vector of WeatherRecord objects.
         * @param month The month of all years for which correlation is to be computed.
         * @return void
         * @pre weather_data must contain entries for the given month of all years.
         * @post Displays the computed correlation value for the selected month of all years.
         */
    static void MenuOptionThree(const Map<DateTime, Bst<WeatherRecord>>& weather_data);
        /**
         * @brief  Handles Menu Option 4 – Computes monthly weather statistics and exports results to a CSV file.
         *
         * This function processes the given weather dataset for a specified year and calculates
         * the following monthly statistics:
         * - Average and standard deviation of wind speed (km/h)
         * - Average and standard deviation of air temperature (°C)
         * - Total solar radiation (kWh/m²)
         *
         * The computed values for each month are written to an output CSV file named
         * **"WindTempSolar.csv"**, which serves as a summary of the selected year's
         * meteorological statistics.
         *
         * If the file cannot be created or opened, an error message is displayed.
         * If the specified year has no available data, the file will contain the year
         * followed by the line `"No Data"`.
         *
         * @param weather_data Reference to a vector containing all WeatherRecord entries.
         * @param year The target year for which monthly weather statistics will be computed and exported.
         *
         * @return void
         *
         * @pre The weather_data vector must be loaded and contain valid records.
         * @post A CSV file named "WindTempSolar.csv" is generated or overwritten in the program directory.
         *
         * @note The CSV file includes the year header and 12 lines of monthly data if available.
         * @warning The function overwrites any existing file named "WindTempSolar.csv".
         *
         * @see ModelHelperFormula::GetStatsWind()
         * @see ModelHelperFormula::GetStatsTemp()
         * @see ModelHelperFormula::GetStatsSolar()
         * @see Views::PrintCSV()
         * @see Views::PrintFileError()
         * @see Views::SuccessfulFileMessage()
         */
    static void MenuOptionFour(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int year);
        /**
         * @brief  Manages user interaction and dispatches menu selections.
         *
         * This function displays the main menu, reads user input, and calls the appropriate
         * function based on the selected option.
         *
         * @param weather_data Reference to a vector of WeatherRecord objects.
         * @return void
         * @pre Program must have successfully loaded weather data from CSV files.
         * @post Executes and displays the results of the chosen analysis.
         */
    static void MenuInteractions(const Map<DateTime, Bst<WeatherRecord>>& weather_data);

};

#endif // CONTROLLERS_H_INCLUDED
