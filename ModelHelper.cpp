#include "ModelHelper.h"

//Helper to extract data from Map of Bst to a float vector.
Vector<WeatherRecord> ModelHelper::MonthFilterByYears(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int month)
{
    Vector<WeatherRecord> results;
    //Creates a const_iterator that traverses through the map
    typename Map<DateTime, Bst<WeatherRecord>>::const_iterator itr;
    for(itr = weather_data.start(); itr != weather_data.finish(); ++itr)
    {
        //Key equal to Map<DateTime>
        const DateTime& dateMonth = itr->first;
        if(dateMonth.GetMonth() == month)
        {
            // Value equal to Bst<WeatherRecord>
            const Bst<WeatherRecord>& bst = itr->second;
            //In order traversal to add data to the vector. Uses function pointer to can calls addToVec. So for every node it visits results will be updated
            bst.inOrderTraversal(ModelHelper::addToVec, &results);
        }
    }
    return results;
}
//Boolean method that checks if the year exists.
bool ModelHelper::YearExists(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int year)
{
    //Creates a const_iterator that loops through the map
    typename Map<DateTime, Bst<WeatherRecord>>::const_iterator itr;
    //For loop to loop through the map
    for(itr = weather_data.start(); itr != weather_data.finish(); ++itr)
    {
        //dateYear = key
        const DateTime& dateYear = itr->first;
        //Checks if year is in the key
        if(dateYear.GetYear() == year)
        {
            return true;
        }
    }
    return false;
}

void ModelHelper::addToVec(const WeatherRecord& record, void* secFunc)
{
    //Static_cast is used to convert secFunc into a Vector<WeatherRecord>
    Vector<WeatherRecord>* vec = static_cast<Vector<WeatherRecord>*>(secFunc);
    //As vec is a pointer -> is used to add data
    vec->AddEle(record);
}
