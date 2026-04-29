#ifndef VIEWS_H_INCLUDED
#define VIEWS_H_INCLUDED

#include "Date.h"
#include "DateTime.h"
#include "Time.h"

#include <string>

    /**
     * @class Views
     * @brief  Handles all display and output formatting for the WeatherLog system.
     *
     * This class contains static methods that manage all user interface and output
     * operations, including formatted console displays, file export formatting,
     * error messages, and structured reporting of calculated results.
     *
     * The Views class separates presentation logic from business logic, ensuring
     * that model and controller classes remain independent of output formatting.
     *
     * @note This class performs only display and output operations; it does not
     *       perform any data processing or validation.
     *
     * @author Justin
     * @version 01
     * @date 05/11/2025 Justin, Created Views class for system output and display handling.
     *
     * @bug No known bugs.
     */

class Views
{
public:
    /**
    * @brief  Prints a formatted Date object to the output stream.
    *
    * @param os Reference to the output stream.
    * @param d Reference to the Date object to print.
    * @return void
    */
    static void PrintDate(std::ostream & os, const Date & d);
    /**
    * @brief  Converts a numeric month value into its corresponding month name.
    *
    * @param month Integer value of the month (1–12).
    * @return String containing the month name (e.g., "January").
    */
    static std::string FormatMonth(int month);
    /**
    * @brief  Displays the main menu options to the user.
    *
    * This function lists all available analysis options such as
    * calculating averages, total solar radiation, and exporting data.
    *
    * @return void
    */
    static void MenuOptionsView();
    /**
    * @brief  Prompts the user to enter a target year for analysis.
    * @return The year entered by the user.
    */
    static int AskForYear();
    /**
    * @brief  Prompts the user to enter a target month for analysis.
    * @return The month (1–12) entered by the user.
    */
    static int AskForMonth();
    /**
    * @brief  Displays wind speed statistics (mean and standard deviation).
    *
    * @param year The selected year.
    * @param month The selected month.
    * @param mean The mean wind speed (km/h).
    * @param sd The standard deviation of wind speed.
    * @param flag Indicates whether valid data exists for the month.
    *
    * @return void
    */
    static void PrintWind (int year, int month, float mean, float sd);
    /**
    * @brief  Displays air temperature statistics (mean and standard deviation).
    *
    * @param year The selected year.
    * @param month The selected month.
    * @param mean The mean air temperature (°C).
    * @param sd The standard deviation of air temperature.
    * @param flag Indicates whether valid data exists for the month.
    *
    * @return void
    */
    static void PrintTemp (int year, int month, float mean, float sd, bool flag);
    /**
    * @brief  Prints a message when no data is found for the specified year.
    *
    * @param year The year for which no data was found.
    * @return void
    */
    static void PrintNoDataFound (int year);
    /**
    * @brief  Displays the current year as a header in formatted output.
    *
    * @param year The year to display.
    * @return void
    */
    static void PrintYear (int year);
    /**
    * @brief  Displays an error message when a file fails to open or write.
    *
    * @return void
    */
    static void PrintFileError();
    /**
    * @brief  Displays a generic error message passed from another component.
    *
    * @param errorMessg The error message string to display.
    * @return void
    */
    static void PrintErrorMessage(const std::string& errorMessg);
    /**
    * @brief  Prompts the user to select a menu option.
    * @return The option number entered by the user.
    */
    static int AskForOptions();
    /**
    * @brief  Displays a program termination message.
    * @return void
    */
    static void PrintQuit();
    /**
    * @brief  Displays a default message for invalid input or unrecognized options.
    * @return void
    */
    static void DefaultOutput();
    /**
    * @brief  Prints a message indicating file operation success or failure.
    *
    * @param flag True if file operations succeeded; false otherwise.
    * @return void
    */
    static void SuccessfulFileMessage(bool flag);
    /**
    * @brief  Writes formatted monthly weather statistics into a CSV file.
    *
    * This function exports mean wind speed, mean air temperature, and
    * total solar radiation into a CSV file. Each line corresponds to
    * a specific month.
    *
    * @param file Reference to an open output file stream.
    * @param month The month number (1–12).
    * @param windDataExists Flag indicating if wind data is available.
    * @param windAvg The average wind speed (km/h).
    * @param windStdev The standard deviation of wind speed.
    * @param tempDataExists Flag indicating if temperature data is available.
    * @param tempAvg The average air temperature (°C).
    * @param tempStdev The standard deviation of air temperature.
    * @param solarDataExists Flag indicating if solar radiation data is available.
    * @param totalSolar The total solar radiation (kWh/m²).
    *
    * @return void
    *
    * @pre The output file stream must be open and writable.
    * @post A formatted CSV line is appended to the file.
    */
    static void PrintCSV(std::ofstream& file, int month,
    bool windDataExists, float windAvg, float windStdev,
    bool tempDataExists, float tempAvg, float tempStdev,
    bool solarDataExists, float totalSolar, float windMeanAbs, float tempMeanAbs);
    /**
    * @brief  Displays a message before printing the SPCC (Sample Pearson Correlation Coefficient).
    *
    * @param month The current month being processed.
    * @return void
    */
    static void PrintSpccMesg(int month);
    /**
    * @brief  Displays the SPCC (Sample Pearson Correlation Coefficient) results.
    *
    * @param st The correlation between solar radiation and temperature.
    * @param sr The correlation between solar radiation and wind speed.
    * @param tr The correlation between temperature and wind speed.
    * @return void
    */
    static void displaySpcc(float st, float sr, float tr);

};

#endif // VIEWS_H_INCLUDED
