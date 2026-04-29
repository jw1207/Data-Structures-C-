#include "ModelHelperFormula.h"
#include "ModelHelper.h"

//Helper method to extract data based on month into a vector. This method is used in FormulasHelper.cpp to do calculation. Void(*traverseHelper) as this point knows nothing.
//*traverseHelper is a function pointer that takes in a const WeatherRecord&.
// void* secFunc is a generic pointer parameter (it is not needed here but it provides clarity to show it mirrors the below helper methods).
Vector<float> ModelHelperFormula::extractToVectorMonth(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int month, void(*traverseHelper)(const WeatherRecord&, void* secFunc))
{
    Vector<float> extracted;
    typename Map<DateTime, Bst<WeatherRecord>>:: const_iterator itr;
    for(itr = weather_data.start(); itr != weather_data.finish(); itr++)
    {
        const DateTime& date = itr->first;
        if(date.GetMonth() == month)
        {
            const Bst<WeatherRecord>& bst = itr->second;
            bst.inOrderTraversal(traverseHelper, &extracted);
        }
    }
    return extracted;
}
//Helper method to extract data based on month and year into a vector. This method is used in FormulasHelper.cpp to do calculation. Void(*traverseHelper) as this point knows nothing.
//*traverseHelper is a function pointer that takes in a const WeatherRecord&.
// void* secFunc is a generic pointer parameter (it is not needed here but it provides clarity to show it mirrors the below helper methods).
Vector<float> ModelHelperFormula::extractToVectorYearMonth(const Map<DateTime, Bst<WeatherRecord>>& weather_data, int year, int month, void(*traverseHelper)(const WeatherRecord&, void* secFunc))
{
    Vector<float> extracted;
    //Creating a const iterator called itr(read only/ No-EDIT)
    typename Map<DateTime, Bst<WeatherRecord>>:: const_iterator itr;
    for(itr = weather_data.start(); itr != weather_data.finish(); itr++)
    {
        // itr->first is the DateTime key. date is just a variable.
        const DateTime& date = itr->first;
        // If statement to check key for year and month
        if(date.GetYear() == year && date.GetMonth() == month)
        {
            //This line is not needed. It is here to show that bst is a value of the map.
            const Bst<WeatherRecord>& bst = itr->second;
            //Calls Bst traversal methods to go through. traverseHelper is a function pointer, but at this point it does not know what to do when it visits the node.
            //&extracted is the address of the Vector declared at line 27.
            bst.inOrderTraversal(traverseHelper, &extracted);
        }
    }
    return extracted;
}
// This is a callback, Used in the Bst Traversal. secFunc is initially a void pointer. But it is static casted into a Vecotr<float> so that when it is used during callback,
// The methods above can be called. *traverseHelper will take in this addWindVector as it matches the function signature, void*(const WeatherRecord, void)
void ModelHelperFormula::addWindVector(const WeatherRecord& record, void* secFunc)
{
    //static_cast secFunc to point to Vector<float>
    Vector<float>* vec = static_cast<Vector<float>*>(secFunc);
    vec->AddEle(record.GetWindSpeed() * 3.6);
}

void ModelHelperFormula::addTempVector(const WeatherRecord& record, void* secFunc)
{
    Vector<float>* vec = static_cast<Vector<float>*>(secFunc);
    vec->AddEle(record.GetAirTemp());
}
// The following 3 functions work the same way as the 2 above.
// They are needed to compare solar radiation for sPCC.
// Assignment 1 requirements only use solar radiation that is more than a 100.
// This 3 will only extract its relevant data if its solar radiation is more than a 100
void ModelHelperFormula::addSolarVector(const WeatherRecord& record, void* secFunc)
{
    Vector<float>* vec = static_cast<Vector<float>*>(secFunc);
    if(record.GetSolar() >= 100.0f)
    {
        // GetSolar converts to kWh
        vec->AddEle(record.GetSolar()* ((1.0f/6.0f))/1000.0f);
    }
}

void ModelHelperFormula::addWindSolarVector(const WeatherRecord& record, void* secFunc)
{
    Vector<float>* vec = static_cast<Vector<float>*>(secFunc);
    if(record.GetSolar() >= 100.0f)
    {
        // GetWindSpeed converts to per hour.
        vec->AddEle(record.GetWindSpeed() * 3.6f);
    }
}

void ModelHelperFormula::addTempSolarVector(const WeatherRecord& record, void* secFunc)
{
    Vector<float>* vec = static_cast<Vector<float>*>(secFunc);
    if(record.GetSolar() >= 100.0f)
    {
        vec->AddEle(record.GetAirTemp());
    }
}
