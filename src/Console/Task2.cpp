#include "ViewPrinter.h"
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include <algorithm>
#include <utility>
#include "Tasks.h"

using namespace std;

/// <summary>
/// Задача 2. Голосование за фильм
/// Тип: map
/// Описание: группа людей голосует за фильмы. Нужно подсчитать голоса и определить победителя.
/// Функционал:
/// Ввод голосов людей (при вводе данных каждый человек вводит название фильма). Голос человека – оценка фильма от 1 до 10 (целое число)
/// Реализовать подсчёт среднего балла за фильм при вводе нового голоса. Хранить данные о голосах в std::map<std::string, double>, где ключ – название фильма, значение – средняя оценка пользователей.
/// Вывод всех фильмов с количеством голосов. Для реализации применить обход std::map через for (<тип данных> пара : голоса)
/// Сортировка фильмов по средней оценке пользователей (от лучшего к худшему). Для реализации скопировать std::map в std::vector<std::pair<std::string, double>>, затем применить std::sort с лямбда-выражением, сравнивающим значения по убыванию
/// Вывод топ 3 лучших и топ 3 худших фильма. Для реализации использовать уже отсортированный вектор
/// Поиск конкретного фильма по названию через встроенную функцию std::find_if в отсортированном векторе.
/// </summary>
void Tasks::Task2()
{
    int voteCount{};
    char extra{};
    auto line = make_unique<string>();

    cout << "Введите количество голосов (от 0 до 1000): ";
    if (!getline(cin, *line))
        return;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> voteCount) ||
        (*input >> extra) ||
        voteCount < 0 ||
        voteCount > 1000)
    {
        ViewPrinter::Error("Некорректное количество голосов.\n");

        return;
    }

    auto votes = make_unique<map<string, double>>();
    auto counts = make_unique<map<string, int>>();

    if (!collectVotes(voteCount, *votes, *counts))
        return;

    if (votes->empty())
    {
        cout << "\nГолосов нет.\n";

        return;
    }

    printFilmVotes(*votes, *counts);

    auto ranking = make_unique<vector<pair<string, double>>>(votes->begin(), votes->end());

    sort(ranking->begin(), ranking->end(),
        [](const auto& left, const auto& right)
        {
            return left.second == right.second ? left.first < right.first : left.second > right.second;
        });

    printFilmRanking(*ranking);

    findFilm(*ranking, *counts);


}

bool Tasks::collectVotes(int voteCount, map<string, double>& votes, map<string, int>& counts)
{
    auto line = make_unique<string>();
    char extra{};

    auto sums = make_unique<map<string, int>>();

    for (int i = 0; i < voteCount;)
    {
        auto title = make_unique<string>();
        int rating{};

        cout << "\nГолос " << i + 1 << ". Название фильма: ";
        if (!getline(cin, *title))
            return false;

        if (title->find_first_not_of(" \t") == string::npos)
        {
            ViewPrinter::Error("Название фильма не может быть пустым.\n");

            continue;
        }

        cout << "Оценка от 1 до 10: ";
        if (!getline(cin, *line))
            return false;

        auto input = make_unique<istringstream>(*line);

        if (!(*input >> rating) ||
            (*input >> extra) ||
            rating < 1 ||
            rating > 10)
        {
            ViewPrinter::Error("Некорректная оценка. Повторите голос.\n");

            continue;
        }

        int& count = counts[*title];
        int& sum = (*sums)[*title];
        double& average = votes[*title];

        sum += rating;
        count++;
        average = (double)(sum) / count;
        i++;
    }

    return true;
}


void Tasks::printFilmVotes(const map<string, double>& votes, const map<string, int>& counts)
{
    cout << "\nВсе фильмы:\n";
    for (const auto& film : votes)
    {
        cout << film.first << " | голосов: " << counts.at(film.first)
            << " | средняя оценка: " << film.second << '\n';
    }
}


void Tasks::printFilmRanking(const vector<pair<string, double>>& ranking)
{
    cout << "\nРейтинг фильмов:\n";
    for (const auto& film : ranking)
    {
        cout << film.first << ": " << film.second << '\n';
    }

    cout << "\nПобедители по средней оценке:\n";
    for (const auto& film : ranking)
    {
        if (film.second != ranking.front().second)
            break;

        cout << film.first << ": " << film.second << '\n';
    }

    const int topCount = min(3, (int)(ranking.size()));

    cout << "\nТоп лучших:\n";
    for (int i = 0; i < topCount; i++)
    {
        cout << ranking[i].first << ": " << ranking[i].second << '\n';
    }

    cout << "\nТоп худших:\n";
    for (int i = (int)(ranking.size()) - 1; i >= (int)(ranking.size()) - topCount; i--)
    {
        cout << ranking[i].first << ": " << ranking[i].second << '\n';
    }
}


void Tasks::findFilm(const vector<pair<string, double>>& ranking, const map<string, int>& counts)
{
    auto line = make_unique<string>();

    cout << "\nВведите название фильма для поиска: ";
    if (!getline(cin, *line))
        return;

    const auto found = find_if(ranking.begin(), ranking.end(),
        [&line](const auto& film) { return film.first == *line; });

    if (found != ranking.end())
        cout << "\nФильм найден: " << found->first << " | голосов: " << counts.at(found->first)
            << " | средняя оценка: " << found->second << '\n';
    else
        cout << "\nФильм не найден.\n";
}
