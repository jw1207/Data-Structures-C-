#include "Formulas.h"

float Formulas::SumArray(const WeatherlogType & weather_data, DataType DT)
{
    float sum = 0.0f;
    for (int i = 0; i <weather_data.VecCurSize(); i++)
    {
        switch(DT)
        {
        case WINDSPEED:
            sum += weather_data[i].windSpeed * 3.6;
            break;
        case AIRTEMPERATURE:
            sum += weather_data[i].airTemp;
            break;
        case SOLARRADIATION:
            if (weather_data[i].solarRad >= 100)
            {
               sum += (weather_data[i].solarRad * (1.0f/6.0f))/1000.0f;
            }

            break;
        }
    }
    return sum;
}

float Formulas::MeanArray(const WeatherlogType & weather_data, DataType DT)
{
    if (weather_data.VecCurSize() == 0)
    {
        return 0.0f;
    }
    return Formulas::SumArray(weather_data, DT) / weather_data.VecCurSize();
}

float Formulas::Summation(const WeatherlogType & weather_data, DataType DT)
{
    if(weather_data.VecCurSize() <= 1)
    {
        return 0.0f;
    }
    float sumSquares = 0.0f;

    float mean = Formulas::MeanArray(weather_data, DT);

    for(int i = 0; i < weather_data.VecCurSize(); i++)
    {
        float result = 0.0f;
        switch(DT)
        {
        case WINDSPEED:
            result = weather_data[i].windSpeed * 3.6;
            break;
        case AIRTEMPERATURE:
            result = weather_data[i].airTemp;
            break;
        }
        float difference = result - mean;
        sumSquares += difference * difference;

    }
    float summation = sumSquares / (weather_data.VecCurSize() - 1);

    return summation;
}

float Formulas::SquareRoot(float summation)
{

    return sqrt(summation);
}
