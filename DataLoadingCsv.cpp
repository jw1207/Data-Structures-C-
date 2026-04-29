#include "DataLoadingCsv.h"
#include "WeatherRecord.h"
#include "Vector.h"
#include <fstream>
#include <sstream>
#include <iostream>


bool DataLoadingCsv::ReadCSV(const std::string& filename, Map<DateTime,Bst<WeatherRecord>>& weather_data, std::string& errorMessg)
{
    //reads the first file which if filename. This points to data_source.txt
    std::ifstream firstFile(filename);
    //If file cannot be open error message will be printed
    if(!firstFile)
    {
        errorMessg = "File cannot be opened " + filename;
        return false;
    }
    std::string outerFile;
    //This while loops will keep running until all files inside the has been read(until EOF)
    while(getline(firstFile, outerFile))
    {
        std::ifstream file("../data/" + outerFile);
        if(!file)
        {
            errorMessg = "File cannot be opened " + outerFile;
            return false;
        }
        //Creates a string called headerRow and getline the file(inner file)
        std::string headerRow;
        // Read each inner file starting from the first
        getline(file, headerRow);
        // Set integer index of the headers (WAST, S, SR, T)
        int WASTidx = 0;
        int Sidx = 0;
        int SRidx = 0;
        int Tidx = 0;
        //Calls the parseHeader, locate the index where the headers are and store the 4 headers in.
        if(!parseHeader(headerRow, WASTidx, Sidx, SRidx, Tidx))
        {
            //Outputs error message if headers is not found
            errorMessg = "Headers not found";
            return false;
        }

        std::string line;
        //This getline will first handle the first line, which is the row where all the headers are found
        while(getline(file, line))
        {
            if(line.empty())
            {
                continue;
            }
            //used to treat each line as a separate input stream.(Used for processing)
            std::stringstream linestream(line);
            std::string value;
            //Create a Vector of string name fields
            Vector<std::string>fields;
            //Keeps reading until a comma and store the value inside the fields
            while(getline(linestream, value, ','))
            {
                fields.AddEle(value);
            }
            //Set WAST into the fields(vector) of WASTidx
            std::string WAST = fields[WASTidx];
            //Spacefinder stores the .find(' ') find the first index of space
            std::size_t spaceFinder = WAST.find(' ');
            //Stores date into datefinder using substr
            std::string dateFinder = WAST.substr(0, spaceFinder);
            //Stores time into timefinder using substr
            std::string timeFinder = WAST.substr(spaceFinder + 1);
            //Creates object of Date and Time
            Date d;
            Time t;
            //If condition to check for "N/A" and for empty()
            if(dateFinder == "N/A" || dateFinder.empty() || timeFinder == "N/A" || timeFinder.empty())
            {
                continue;
            }
            //Converts dateFinder in into a stringstream so that it can be passed insert into the object
            std::stringstream Datestream(dateFinder);
            Datestream >> d;
            //Same for TimeStream
            std::stringstream TimeStream(timeFinder);
            TimeStream >> t;

            //If data files do not have N/A store the data into a temp weatherRecord.
            if(fields[Sidx] != "N/A" && fields[Tidx] != "N/A" && fields[SRidx] != "N/A")
            {
                WeatherRecord temp;
                temp.SetDate(d);
                temp.SetTime(t);
                temp.SetWindSpeed(stof(fields[Sidx]));
                temp.SetAirTemp(stof(fields[Tidx]));
                temp.SetSolar(stof(fields[SRidx]));

                DateTime dt(d, t);
                //Ensures there is no duplication of DateTime
                if(weather_data.Contains(dt))
                {
                    continue;
                }
                else
                {
                    //Insert data into bst
                    Bst<WeatherRecord>bst;
                    bst.Insert(temp);
                    weather_data.Insert(dt,bst);
                }
            }
            else
            {
                continue;
            }
        }
        file.close();
    }
    return true;
}
//Helper method to parse header returns a boolean value.
bool DataLoadingCsv::parseHeader(const std::string& headerRow, int& WASTidx, int& Sidx, int& SRidx, int& Tidx)
{
    WASTidx = -1;
    Sidx = -1;
    SRidx = -1;
    Tidx = -1;

    std::stringstream ss(headerRow);
    std::string SensorCodes;
    int idx = 0;
    while(getline(ss, SensorCodes, ','))
    {
        if(SensorCodes == "WAST")
        {
            WASTidx = idx;
        }
        else if(SensorCodes =="S")
        {
            Sidx = idx;
        }
        else if(SensorCodes == "SR")
        {
            SRidx = idx;
        }
        else if(SensorCodes == "T")
        {
            Tidx = idx;
        }
        idx++;
    }
    return (WASTidx != -1 && Sidx != -1 && SRidx != -1 && Tidx != -1);
}
