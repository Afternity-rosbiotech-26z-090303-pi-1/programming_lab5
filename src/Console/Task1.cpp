#include "ViewPrinter.h"
#include <iostream>
#include <cstdlib>
#include <memory>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include "Tasks.h"

using namespace std;

/// <summary>
/// Задача 1. Погодная станция
/// Тип: vector, map, try/catch
/// Описание: есть данные о температуре воздуха за несколько недель — по дням. Нужно построить статистику по неделям и найти аномалии.
/// Функционал:
/// Ввод количества недель и случайное заполнение температур для каждой недели (для хранения данных использовать vector std::vector<std::vector<double>>, где строки – недели, столбцы – дни.)
/// Реализация проверки на корректность температуры при добавлении с использованием try/catch (температура может быть от -60 до 60).
/// Вывод температур в виде таблицы
/// Найти среднюю температуру по каждой неделе (с использованием std::map<std::string, double> ключ – неделя, значение – средняя температура)
/// Найти самую холодную и самую теплую неделю. Выполнить через встроенные функции std::min_element, std::max_element по значениям из std::map для средней температуры
/// Сортировать температуру на каждой неделе по возрастанию (с использованием встроенной функции сортировки std::sort)
/// </summary>
void Tasks::Task1()
{
    int weeks{};
    char extra{};
    auto line = make_unique<string>();

    cout << "Введите количество недель (от 1 до 52): ";
    if (!getline(cin, *line))
        return;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> weeks) ||
        (*input >> extra) ||
        weeks < 1 ||
        weeks > 52)
    {
        ViewPrinter::Error("Некорректное количество недель.\n");

        return;
    }

    auto temperatures = make_unique<vector<vector<double>>>(weeks);
    auto averages = make_unique<map<string, double>>();

    generateTemperatures(*temperatures, *averages, weeks);

    printTemperatures(*temperatures, weeks);

    printWeeklyStatistics(*averages, weeks);

    sortAndPrintTemperatures(*temperatures, weeks);


}

void Tasks::generateTemperatures(vector<vector<double>>& temperatures, map<string, double>& averages, int weeks)
{
    bool printedAnomaly{};

    for (int i = 0; i < weeks; i++)
    {
        double sum{};

        while (temperatures[i].size() < 7)
        {
            const double temperature = (rand() % 1401 - 700) / 10.0;

            try
            {
                if (temperature < -60 ||
                    temperature > 60)
                    throw out_of_range("Температура вне диапазона от -60 до 60.");

                temperatures[i].push_back(temperature);
                sum += temperature;
            }
            catch (const out_of_range& error)
            {
                if (!printedAnomaly)
                    cout << '\n';

                printedAnomaly = true;

                ViewPrinter::Error("Аномалия: ", temperature, ". ", error.what(), " Повторная генерация.\n");
            }
        }

        averages["Неделя " + to_string(i + 1)] = sum / 7;
    }
}


void Tasks::printTemperatures(const vector<vector<double>>& temperatures, int weeks)
{
    cout << "\nТемпературы по дням:\n";
    cout << "Неделя\tПн\tВт\tСр\tЧт\tПт\tСб\tВс\n";

    for (int i = 0; i < weeks; i++)
    {
        cout << i + 1 << '\t';

        for (const auto& temperature : temperatures[i])
        {
            cout << temperature << '\t';
        }

        cout << '\n';
    }
}


void Tasks::printWeeklyStatistics(const map<string, double>& averages, int weeks)
{
    cout << "\nСредние температуры:\n";
    for (int i = 0; i < weeks; i++)
    {
        auto week = make_unique<string>("Неделя " + to_string(i + 1));

        cout << *week << ": " << averages.at(*week) << '\n';
    }

    const auto coldest = min_element(averages.begin(), averages.end(),
        [](const auto& left, const auto& right) { return left.second < right.second; });
    const auto warmest = max_element(averages.begin(), averages.end(),
        [](const auto& left, const auto& right) { return left.second < right.second; });

    cout << "Самая холодная неделя: " << coldest->first << " (" << coldest->second << ")\n";
    cout << "Самая тёплая неделя: " << warmest->first << " (" << warmest->second << ")\n";
}


void Tasks::sortAndPrintTemperatures(vector<vector<double>>& temperatures, int weeks)
{
    for (auto& week : temperatures)
    {
        sort(week.begin(), week.end());
    }

    cout << "\nТемпературы по возрастанию:\n";
    for (int i = 0; i < weeks; i++)
    {
        cout << i + 1 << ": ";
        for (const auto& temperature : temperatures[i])
        {
            cout << temperature << ' ';
        }

        cout << '\n';
    }
}
