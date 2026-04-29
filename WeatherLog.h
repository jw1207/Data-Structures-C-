#ifndef WEATHERLOG_H_INCLUDED
#define WEATHERLOG_H_INCLUDED

#include "Vector.h"
#include "WeatherRecord.h"

class WeatherLog
{
public:
    void AddRecords(const WeatherRecord& record);

    int Count() const;

    const Vector<WeatherRecord>& GetData() const;

private:
    Vector<WeatherRecord> weather_data;
};

#endif // WEATHERLOG_H_INCLUDED
