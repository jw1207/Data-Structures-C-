#include <string>
#include "DataLoadingCsv.h"
#include "WeatherRecord.h"
#include "Views.h"
#include "Controllers.h"
#include "Map.h"
#include "Bst.h"
#include "DateTime.h"

int main()
{
    //Create a container called weather_data that is a Map of bst
    Map<DateTime, Bst<WeatherRecord>> weather_data;
    std::string file = "../data/data_source.txt";
    std::string errorMessg;

    if(!DataLoadingCsv::ReadCSV(file, weather_data, errorMessg))
    {
        Views::PrintErrorMessage(errorMessg);
        return 1;
    }
    Controllers::MenuInteractions(weather_data);

    return 0;
}


