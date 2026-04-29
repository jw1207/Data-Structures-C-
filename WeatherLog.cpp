#include "WeatherLog.h"

void WeatherLog::AddRecords(const WeatherRecord& record)
{
    weather_data.AddEle(record);
}

int WeatherLog::Count() const
{
    return weather_data.VecCurSize();
}

const Vector<WeatherRecord>& WeatherLog::GetData() const
{
    return weather_data;
}
