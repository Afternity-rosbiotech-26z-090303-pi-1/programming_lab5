#include "ViewPrinter.h"
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>
#include <stdexcept>
#include "Tasks.h"
#include "Train.h"

using namespace std;

/// <summary>
/// Задача 4. Расписание поездов
/// Тип: vector<Struct>, сортировка с лямбда-выражениями, map
/// Описание: реализовать функционал для расписания поездов
/// Функционал:
/// Добавление поезда. Поезд должен быть представлен в виде структуры (номер, станция отправления, станция назначения, время отправления в формате строки чч:мм). Поезда добавляются в вектор
/// Произвести проверку корректности времени отправления при добавлении нового поезда с использованием try/catch.
/// Вывод всего расписания поездов
/// Отсортировать поезда по времени отправления через std::sort + лямбда-выражение и вывести на экран
/// Вывести статистику по станциям назначения – сколько поездов нужно на каждую станцию (использовать std::map<std::string, int>)
/// </summary>
void Tasks::Task4()
{
    int trainCount{};
    char extra{};
    auto line = make_unique<string>();

    cout << "Введите количество поездов (от 0 до 1000): ";
    if (!getline(cin, *line))
        return;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> trainCount) ||
        (*input >> extra) ||
        trainCount < 0 ||
        trainCount > 1000)
    {
        ViewPrinter::Error("Некорректное количество поездов.\n");

        return;
    }

    auto trains = make_unique<vector<Train>>();
    auto destinations = make_unique<map<string, int>>();

    for (int i = 0; i < trainCount;)
    {
        Train train{};

        if (!readTrain(train, i + 1))
        {
            if (!cin)
                return;

            continue;
        }

        trains->push_back(train);
        (*destinations)[train.destination]++;
        i++;
    }

    cout << "\nВсё расписание:\n";

    if (trains->empty())
    {
        cout << "Расписание пусто.\n";

        return;
    }

    printSchedule(*trains);

    sort(trains->begin(), trains->end(),
        [](const auto& left, const auto& right) { return left.time < right.time; });

    cout << "\nРасписание по времени отправления:\n";
    printSchedule(*trains);

    printDestinationStatistics(*destinations);


}

bool Tasks::readTrain(Train& train, int number)
{
    cout << "\nПоезд " << number << ". Номер: ";
    if (!getline(cin, train.number))
        return false;

    cout << "Станция отправления: ";
    if (!getline(cin, train.departure))
        return false;

    cout << "Станция назначения: ";
    if (!getline(cin, train.destination))
        return false;

    cout << "Время отправления (чч:мм): ";
    if (!getline(cin, train.time))
        return false;

    try
    {
        if (train.number.find_first_not_of(" \t") == string::npos ||
            train.departure.find_first_not_of(" \t") == string::npos ||
            train.destination.find_first_not_of(" \t") == string::npos)
            throw invalid_argument("Номер и станции не могут быть пустыми.");

        if (train.time.size() != 5 ||
            train.time[2] != ':' ||
            (train.time[0] < '0' || train.time[0] > '9') ||
            (train.time[1] < '0' || train.time[1] > '9') ||
            (train.time[3] < '0' || train.time[3] > '9') ||
            (train.time[4] < '0' || train.time[4] > '9'))
            throw invalid_argument("Неверный формат времени.");

        const int hours = (train.time[0] - '0') * 10 + train.time[1] - '0';
        const int minutes = (train.time[3] - '0') * 10 + train.time[4] - '0';

        if (hours > 23 ||
            minutes > 59)
            throw invalid_argument("Недопустимое время отправления.");
    }
    catch (const invalid_argument& error)
    {
        ViewPrinter::Error(error.what(), " Повторите ввод поезда.\n");

        return false;
    }

    return true;
}


void Tasks::printSchedule(const vector<Train>& trains)
{
    for (const auto& train : trains)
    {
        cout << train.number << " | " << train.departure << " -> " << train.destination
            << " | " << train.time << '\n';
    }
}


void Tasks::printDestinationStatistics(const map<string, int>& destinations)
{
    cout << "\nСтатистика по станциям назначения:\n";
    for (const auto& destination : destinations)
    {
        cout << destination.first << ": " << destination.second << '\n';
    }
}
