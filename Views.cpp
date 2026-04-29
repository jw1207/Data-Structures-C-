#include <string>
#include <iomanip>
#include <fstream>
#include <limits>
#include "Views.h"
#include "Controllers.h"

//Overloaded output operator for date objects
std::ostream & operator << (std::ostream & os, const Date & d)
{
    os << d.GetDay() << " " << Views::FormatMonth(d.GetMonth()) << " "
       << d.GetYear();
    return os;
}
//Overloaded output operator for datetime objects
std::ostream & operator << (std::ostream & os, const DateTime& dt)
{
    os << std::setfill('0')
       << std::setw(2) << dt.GetDay() << "/"
       << std::setw(2) << dt.GetMonth() << "/"
       << dt.GetYear() << " "
       << std::setw(2) << dt.GetHour() << ":"
       << std::setw(2) << dt.GetMinute();
    return os;
}
//Function to convert int month to a string month
std::string Views::FormatMonth(int month)
{
    static const std::string Month[12] = {"January", "February", "March", "April",
                                  "May", "June", "July", "August",
                                  "September", "October", "November", "December"};
    if (month < 1 || month > 12)
    {
        return "Invalid Month";
    }
    return Month[month - 1];
}
// Overloaded output operator for time objects
std::ostream & operator << (std::ostream & os, const Time & t)
{
    os << std::setw(2) << std::setfill('0') << ":" <<std::setw(2) << std::setfill('0') << t.GetMinutes();
    return os;
}
// Function to display choices for users in the menu
void Views::MenuOptionsView()
{
    std::cout << "Choice 1: Wind Speed (S) average and standard deviation " << std::endl;
    std::cout << "Choice 2: Air Temperature (T)" << std::endl;
    std::cout << "Choice 3: Sample Pearson Correlation Coefficient" << std::endl;
    std::cout << "Choice 4: Export data by year" << std::endl;
    std::cout << "Choice 5: Exit" << std::endl;
}
// Function to ask for year as an input from users
int Views::AskForYear()
{
    int year;
    std::cout << "Enter Year: " << std::endl;
    std::cin >> year;

    return year;
}
// Function to ask for month as an input from users
int Views::AskForMonth()
{
    int month;
    std::cout << "Enter Month: " << std::endl;
    std::cin >> month;
    if (month < 1 || month > 12)
    {
        std::cout << "Invalid Month entered" << std::endl;
    }
    else
    {
       return month;
    }

}
// Function to Print wind mean and standard deviation rounded to 2 decimal
void Views::PrintWind(int year, int month, float mean, float sd)
{

    std::cout << Views::FormatMonth(month) <<" " << year << ":" << std::endl
         << "Average speed: " << std::fixed << std::setprecision(2) <<mean << " km/h" << std::endl
         << "Sample stdev: "
         << sd << std::endl;
}
// Function to print temperature mean and standard deviation
void Views::PrintTemp(int year, int month, float mean, float sd, bool flag)
{
    if(flag == true)
    {
        std::cout << std::endl << Views::FormatMonth(month) << ":" << "average: " << std::fixed << std::setprecision(2) << mean << " degrees C,"
             << "stdev: " << std::setprecision(2) << sd << std::endl;
    }
    else
    {
        std::cout << std::endl << Views::FormatMonth(month) << ":" << "No Data" << std::endl;
    }
}
//Function to print no data is found for the year
void Views::PrintNoDataFound(int year)
{
    std::cout << "No data found for the year " << year << std::endl;
}
//Function to print year
void Views::PrintYear(int year)
{
    std::cout << year << std::endl;
}
//Function to print file error
void Views::PrintFileError()
{
    std::cerr << "Error opening file" << std::endl;
}
//Function to print error message
void Views::PrintErrorMessage(const std::string& errorMessg)
{
    std::cerr << errorMessg << std::endl;
}
// Function to ask user for options
int Views::AskForOptions()
{
    int choice;
    std::cout << "Please enter your choice (1-5): ";
    std::cin >> choice;

    while(std::cin.fail())
    {
        std::cin.clear();
        //As choice only takes in a int. This statement will ignore while input is not a integer.
        //The expression inside ignore returns the maximum possible number of streamsize
        //This ensures that no matter how long the invalid input is it will return -1
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;

    }

    return choice;
}
//Function to print exit from program
void Views::PrintQuit()
{
    std::cout << "Program quit successfully" << std::endl;
}
//Function to print default case for switch menu
void Views::DefaultOutput()
{
    std::cout << "Invalid option entered" << std::endl;
}
//Function that tells user whether file is printed successfully or if year given is not found
void Views::SuccessfulFileMessage(bool flag)
{
    if(flag)
    {
       std::cout << "File written successfully " << std::endl;
    }
    else
    {
        std::cout << "Year not found" << std::endl;
    }

}
// Function for writing of data into a csvFile
void Views::PrintCSV(std::ofstream& file, int month,
    bool windDataExists, float windAvg, float windStdev,
    bool tempDataExists, float tempAvg, float tempStdev,
    bool solarDataExists, float totalSolar, float windMeanAbs, float tempMeanAbs)
{
    file << Views::FormatMonth(month) << ",";
    //The following blocks of statement check if the the respective data exits and are not equals to 0 before writing
    if(windDataExists &&(windAvg != 0.0f || windStdev != 0.0f))
    {
        file << std::fixed << std::setprecision(1) << windAvg << "(" << windStdev << ", "<< windMeanAbs << ")";
    }
    file << ",";

    if(tempDataExists &&(tempAvg != 0.0f || tempStdev != 0.0f))
    {
        file << std::fixed << std::setprecision(1) << tempAvg << "(" << tempStdev << ", "<< tempMeanAbs << ")";
    }
    file << ",";
    if(solarDataExists && totalSolar != 0.0f)
    {
        file << std::fixed << std::setprecision(1) << totalSolar;
    }
    file << std::endl;
}
//Function to print out sPCC message
void Views::PrintSpccMesg(int month)
{
    std::cout << "Sample Pearson Correlation Coefficient for " << Views::FormatMonth(month) << std::endl;
}
//Function to print results after calculation of sPCC.
void Views::displaySpcc(float st, float sr, float tr)
{
    std::cout << "S_T: " <<std::fixed<<std::setprecision(2)<< st << std::endl;
    std::cout << "S_R: " <<std::fixed<<std::setprecision(2)<< sr << std::endl;
    std::cout << "T_R: " <<std::fixed<<std::setprecision(2)<< tr << std::endl;
}
