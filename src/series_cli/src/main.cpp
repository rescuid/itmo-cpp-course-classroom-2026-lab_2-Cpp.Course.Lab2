
#include "lab2/series/series.hpp"

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace lab2::series;

const std::string FILE_NAME = "series_data.txt";

bool read_number(const std::string& text, double& number)
{
    std::istringstream input(text);

    if (!(input >> number))
    {
        return false;
    }

    input >> std::ws;

    if (!input.eof())
    {
        return false;
    }

    if (!std::isfinite(number))
    {
        return false;
    }

    return true;
}

bool read_size(const std::string& text, std::size_t& size)
{
    std::istringstream input(text);

    input >> std::ws;

    if (input.peek() == '-')
    {
        return false;
    }

    if (!(input >> size))
    {
        return false;
    }

    input >> std::ws;

    if (!input.eof())
    {
        return false;
    }

    if (size == 0)
    {
        return false;
    }

    return true;
}

bool save_series(const MeasurementSeries& series)
{
    std::ofstream file(FILE_NAME);

    if (!file)
    {
        return false;
    }

    file << series.size << '\n';

    for (std::size_t i = 0; i < series.size; ++i)
    {
        file << series.data[i] << '\n';
    }

    if (!file.good())
    {
        return false;
    }

    return true;
}

bool load_series(MeasurementSeries& series)
{
    std::ifstream file(FILE_NAME);

    if (!file)
    {
        return false;
    }

    std::size_t size = 0;

    if (!(file >> size))
    {
        return false;
    }

    if (size == 0)
    {
        return false;
    }

    if (!create(series, size))
    {
        return false;
    }

    for (std::size_t i = 0; i < size; ++i)
    {
        if (!(file >> series.data[i]))
        {
            destroy(series);
            return false;
        }

        if (!std::isfinite(series.data[i]))
        {
            destroy(series);
            return false;
        }
    }

    return true;
}

void print_series(const MeasurementSeries& series)
{
    for (std::size_t i = 0; i < series.size; ++i)
    {
        if (i > 0)
        {
            std::cout << " ";
        }

        std::cout << series.data[i];
    }

    std::cout << '\n';
}

void print_help()
{
    std::cout << "Available commands:\n";
    std::cout << "series_cli load N\n";
    std::cout << "series_cli print\n";
    std::cout << "series_cli stats\n";
    std::cout << "series_cli greater THRESHOLD\n";
    std::cout << "series_cli shift DELTA\n";
    std::cout << "series_cli normalize\n";
    std::cout << "series_cli filter THRESHOLD\n";
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        print_help();
        return 1;
    }

    std::string command = argv[1];

    if (command == "load")
    {
        std::size_t size = 0;

        if (argc != 3)
        {
            std::cout << "Error: invalid size\n";
            return 1;
        }

        if (!read_size(argv[2], size))
        {
            std::cout << "Error: invalid size\n";
            return 1;
        }

        MeasurementSeries series;

        if (!create(series, size))
        {
            std::cout << "Error: cannot create array\n";
            return 1;
        }

        std::cout << "Enter " << size << " numbers:\n";

        for (std::size_t i = 0; i < size; ++i)
        {
            if (!(std::cin >> series.data[i]))
            {
                std::cout << "Error: invalid input\n";
                destroy(series);
                return 1;
            }

            if (!std::isfinite(series.data[i]))
            {
                std::cout << "Error: invalid input\n";
                destroy(series);
                return 1;
            }
        }

        if (!save_series(series))
        {
            std::cout << "Error: cannot save data\n";
            destroy(series);
            return 1;
        }

        destroy(series);

        std::cout << "Data loaded successfully\n";

        return 0;
    }

    if (command != "print" && command != "stats" && command != "greater" && command != "shift" &&
        command != "normalize" && command != "filter")
    {
        std::cout << "Error: unknown command\n";
        return 1;
    }

    if (command == "print" || command == "stats" || command == "normalize")
    {
        if (argc != 2)
        {
            std::cout << "Error: invalid arguments\n";
            return 1;
        }
    }

    if (command == "greater" || command == "shift" || command == "filter")
    {
        if (argc != 3)
        {
            std::cout << "Error: invalid arguments\n";
            return 1;
        }
    }

    double argument = 0.0;

    if (command == "greater" || command == "shift" || command == "filter")
    {
        if (!read_number(argv[2], argument))
        {
            std::cout << "Error: invalid number\n";
            return 1;
        }
    }

    MeasurementSeries series;

    if (!load_series(series))
    {
        std::cout << "Error: no loaded series\n";
        return 1;
    }

    if (command == "print")
    {
        print_series(series);
    }

    else if (command == "stats")
    {
        double min_value = 0.0;
        double max_value = 0.0;
        double average = 0.0;

        minimum(series, min_value);
        maximum(series, max_value);
        mean(series, average);

        std::cout << "min=" << min_value;
        std::cout << " max=" << max_value;
        std::cout << " mean=" << average << '\n';
    }

    else if (command == "greater")
    {
        std::size_t count = count_greater(series, argument);

        std::cout << count << '\n';
    }

    else if (command == "shift")
    {
        shift(series, argument);

        if (!save_series(series))
        {
            std::cout << "Error: cannot save data\n";
            destroy(series);
            return 1;
        }

        std::cout << "Series shifted successfully\n";
    }

    else if (command == "normalize")
    {
        if (!normalize(series))
        {
            std::cout << "Error: cannot normalize series\n";
            destroy(series);
            return 1;
        }

        if (!save_series(series))
        {
            std::cout << "Error: cannot save data\n";
            destroy(series);
            return 1;
        }

        std::cout << "Series normalized successfully\n";
    }

    else if (command == "filter")
    {
        MeasurementSeries result;

        if (!filter(series, argument, result))
        {
            std::cout << "Error: filtering failed\n";
            destroy(series);
            return 1;
        }

        print_series(result);

        destroy(result);
    }

    destroy(series);

    return 0;
}
