#include "Controllers.h"
#include "Views.h"
#include "ModelHelper.h"
#include "WeatherRecord.h"
#include "FormulasHelper.h"
#include "ModelHelperFormula.h"
#include "Map.h"
#include "Bst.h"
#include "DateTime.h"
#include <fstream>
#include <iomanip>


void Controllers::MenuOptionOne(const Map<DateTime, Bst<WeatherRecord>>& weather_data)
{
    int WindYear;
    int month;
    //Stores the input of a cin in WindYear (AskForYear belongs to the View class)
    WindYear = Views::AskForYear();
    //Stores the input of a cin in month (AskForMonth belongs to the View class)
    month = Views::AskForMonth();
    //Calls the helper method to extract Wind Data of a given year from Map of Bsts using the traversal methods and store into a vector.
    Vector<float> windVec = ModelHelperFormula::extractToVectorYearMonth(weather_data, WindYear, month, ModelHelperFormula::addWindVector);
    if(windVec.VecCurSize() == 0)
    {
        //Calls upon the view to print out no data found
        Views::PrintNoDataFound(WindYear);
    }
    else
    {
        //If windVec(float Vector) is not empty, calculations will be done.
        float mean = FormulasHelper::mean(windVec);
        float stdDev = FormulasHelper::standardDev(FormulasHelper::variance(windVec));
        //Calls upon view to print out wind
        Views::PrintWind(WindYear, month, mean, stdDev);
    }
}

void Controllers::MenuOptionTwo(const Map<DateTime, Bst<WeatherRecord>>& weather_data)
{
    //Calls upon the view for user input and prints the year that user enters.
    int year = Views::AskForYear();
    Views::PrintYear(year);
    //Iterates through month
    for(int month = 1; month <=12; month++)
    {
        float meanTemp = 0.0f;
        float stdDevTemp = 0.0f;
        bool flag = false;
        //Stores a temporary Float vector by extracting data through traversal from Map of Bst. addTempVector is a function pointer
        Vector<float> tempVec = ModelHelperFormula::extractToVectorYearMonth(weather_data, year, month, ModelHelperFormula::addTempVector);
        //Only runs if the size of the temporary vector is more than 0.
        if (tempVec.VecCurSize() > 0)
        {
            flag = true;
            //Calculates the mean and standard deviation using helper methods
            meanTemp = FormulasHelper::mean(tempVec);
            stdDevTemp = FormulasHelper::standardDev(FormulasHelper::variance(tempVec));

        }
        //Calls upon the view class to print out the mean and standard deviation of the wind based on all months of a year
        Views::PrintTemp(year, month, meanTemp, stdDevTemp, flag);
    }
}

void Controllers::MenuOptionThree(const Map<DateTime, Bst<WeatherRecord>>& weather_data)
{
    //Calls upon the view to ask user for input
    int month = Views::AskForMonth();
    //Checks if user entered lesser than 1 or more than 12 which are invalid months.
    if(month < 1 || month > 12)
    {
        return;
    }
    //These 5 float vectors calls the extractToVectorMonth using a function pointer to their respective data defined functions.
    //It uses function pointer(takes a WeatherRecord and a function pointer and a void function pointer)
    Vector<float> windVec = ModelHelperFormula::extractToVectorMonth(weather_data, month, ModelHelperFormula::addWindVector);
    Vector<float> tempVec = ModelHelperFormula::extractToVectorMonth(weather_data, month, ModelHelperFormula::addTempVector);
    Vector<float> solarWindVec = ModelHelperFormula::extractToVectorMonth(weather_data, month, ModelHelperFormula::addWindSolarVector);
    Vector<float> solarTempVec = ModelHelperFormula::extractToVectorMonth(weather_data, month, ModelHelperFormula::addTempSolarVector);
    Vector<float> solarVec = ModelHelperFormula::extractToVectorMonth(weather_data, month, ModelHelperFormula::addSolarVector);

    Views::PrintSpccMesg(month);
    //Calls upon the sPCC function for calculation.
    float s_t = FormulasHelper::sPCC(windVec, tempVec);
    float s_r = FormulasHelper::sPCC(solarWindVec, solarVec);
    float t_r = FormulasHelper::sPCC(solarTempVec, solarVec);
    //Calls on the View to display
    Views::displaySpcc(s_t, s_r, t_r);

}

void Controllers::MenuOptionFour(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int year)
{
    //Create a file named "WindTempSolar.csv"
    std::ofstream MyFile("WindTempSolar.csv");
    //If file cannot be open calls upon the view to print an error message
    if(!MyFile.is_open())
    {
        Views::PrintFileError();
        return;
    }
    // Firstly writes the Year into the file and newline
    MyFile << year << std::endl;
    //Creates a flag for year
    bool yearExists = false;
    //Calls upon the boolean method to check if the year exists in the Map of Bst
    yearExists = ModelHelper::YearExists(weather_data, year);
    //Only if yearExists is not found, writes "No Data" into the file
    if(!yearExists)
    {
        MyFile << "No Data" << std::endl;
        //Prints a Year not found when nothing is found.
        Views::SuccessfulFileMessage(yearExists);
        MyFile.close();
        return;
    }
    else
    {
        //Prints a successful message if year is found and populated with data
        Views::SuccessfulFileMessage(yearExists);
    }
    //Iterates through month 1 to 12 writing data for each month
    for (int month = 1; month <= 12; month++)
    {
        //Initialises float variables and set to 0.0f
        float windAvg = 0.0f;
        float windStdev = 0.0f;
        float tempAvg = 0.0f;
        float tempStdev = 0.0f;
        float totalSolar = 0.0f;
        float wMeanAbs = 0.0f;
        float tMeanAbs = 0.0f;

        //3 Float vectors that passes in data for a specific year and month(from for loop). Data is extracted from Map of Bst(using function pointers)
        //extractToVectorYearMonth has a function pointer which takes in a void* parameter which is their respective datatype functions
        Vector<float> windVec = ModelHelperFormula::extractToVectorYearMonth(weather_data, year, month, ModelHelperFormula::addWindVector);
        Vector<float> tempVec = ModelHelperFormula::extractToVectorYearMonth(weather_data, year, month, ModelHelperFormula::addTempVector);
        Vector<float> solarVec = ModelHelperFormula::extractToVectorYearMonth(weather_data, year, month, ModelHelperFormula::addSolarVector);
        //These are bool variables that sets to true if vectors are more than 0(means there is data)
        bool windDataExists = (windVec.VecCurSize() > 0);
        bool tempDataExists = (tempVec.VecCurSize() > 0);
        bool solarDataExists = (solarVec.VecCurSize() > 0);
        //If data exits/true calls upon the calculation functions to calculate mean, standard deviation and mean absolute deviation
        if(windDataExists == true)
        {
            windAvg = FormulasHelper::mean(windVec);
            windStdev = FormulasHelper::standardDev(FormulasHelper::variance(windVec));
            wMeanAbs = FormulasHelper::mad(windVec);

        }
        if(tempDataExists == true)
        {
            tempAvg = FormulasHelper::mean(tempVec);
            tempStdev = FormulasHelper::standardDev(FormulasHelper::variance(tempVec));
            tMeanAbs = FormulasHelper::mad(tempVec);
        }
        if(solarDataExists == true)
        {
            totalSolar = FormulasHelper::sum(solarVec);
        }
        //If data exits, calls upon the View to write to csv
        if (windDataExists || tempDataExists || solarDataExists)
        {
            Views::PrintCSV(MyFile, month, windDataExists, windAvg, windStdev, tempDataExists, tempAvg, tempStdev, solarDataExists, totalSolar, wMeanAbs, tMeanAbs);
        }
    }
}
// Handles the menu flow with a switch case that breaks if a number that is more than 5 or lesser than 0 is added.
void Controllers::MenuInteractions(const Map<DateTime, Bst<WeatherRecord>>& weather_data)
{
    int choice;
    bool quit = false;

    do
    {
        Views::MenuOptionsView(); // Just prints menu
        choice = Views::AskForOptions();

        switch(choice)
        {
        case 1:
            Controllers::MenuOptionOne(weather_data);
            break;
        case 2:
            Controllers::MenuOptionTwo(weather_data);
            break;
        case 3:
            Controllers::MenuOptionThree(weather_data);
            break;
        case 4:
        {
            int outputYear = Views::AskForYear();
            Controllers::MenuOptionFour(weather_data, outputYear);
            break;
        }
        case 5:
            Views::PrintQuit();
            quit = true;
            break;
        default:
            Views::DefaultOutput();
        }

    }
    while(!quit);
}
