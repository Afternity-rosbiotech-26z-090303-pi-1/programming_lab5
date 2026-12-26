#include "ViewPrinter.h"
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include "Tasks.h"
#include "Track.h"

using namespace std;

/// <summary>
/// Задача 3. Музыкальный плейлист
/// Тип: vector<Struct>, сортировка с лямбда-выражениями
/// Описание: представлен плейлист с треками, необходимо выполнить следующий функционал.
/// Функционал:
/// Добавление треков. Трек должен быть представлен в виде структуры Struct Track (в структуру входит: название, исполнитель, длительность трека в секундах, жанр). Трек добавляется в std::vector<Track>
/// Вывод всего плейлиста
/// Отсортировать треки по длительности (по возрастанию) через std::sort + лямбда-выражение и вывести на экран
/// Отсортировать треки по исполнителю (по алфавиту) через std::sort + лямбда-выражение и вывести на экран
/// Найти трек по названию через std::find_if
/// Найти трек длиннее 5 минут через std::count_if
/// Посчитать общую длительность плейлиста в формате часы:минуты:секунды
/// </summary>
void Tasks::Task3()
{
    int trackCount{};
    char extra{};
    auto line = make_unique<string>();

    cout << "Введите количество треков (от 0 до 1000): ";
    if (!getline(cin, *line))
        return;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> trackCount) ||
        (*input >> extra) ||
        trackCount < 0 ||
        trackCount > 1000)
    {
        ViewPrinter::Error("Некорректное количество треков.\n");

        return;
    }

    auto tracks = make_unique<vector<Track>>();

    for (int i = 0; i < trackCount;)
    {
        Track track{};

        if (!readTrack(track, i + 1))
        {
            if (!cin)
                return;

            continue;
        }

        tracks->push_back(track);
        i++;
    }

    cout << "\nВесь плейлист:\n";

    if (tracks->empty())
    {
        cout << "Плейлист пуст.\n";
        cout << "Количество треков длиннее 5 минут: 0\n";
        cout << "Общая длительность: 00:00:00\n";

        return;
    }

    printPlaylist(*tracks);

    sort(tracks->begin(), tracks->end(),
        [](const auto& left, const auto& right) { return left.duration < right.duration; });

    cout << "\nСортировка по длительности:\n";
    printPlaylist(*tracks);

    sort(tracks->begin(), tracks->end(),
        [](const auto& left, const auto& right) { return left.artist < right.artist; });

    cout << "\nСортировка по исполнителю:\n";
    printPlaylist(*tracks);

    if (!findTrack(*tracks))
        return;

    printPlaylistStatistics(*tracks);


}

bool Tasks::readTrack(Track& track, int number)
{
    auto line = make_unique<string>();
    char extra{};

    cout << "\nТрек " << number << ". Название: ";
    if (!getline(cin, track.title))
        return false;

    cout << "Исполнитель: ";
    if (!getline(cin, track.artist))
        return false;

    cout << "Длительность в секундах: ";
    if (!getline(cin, *line))
        return false;

    auto input = make_unique<istringstream>(*line);

    cout << "Жанр: ";
    if (!getline(cin, track.genre))
        return false;

    if (!(*input >> track.duration) ||
        (*input >> extra) ||
        track.duration <= 0 ||
        track.title.find_first_not_of(" \t") == string::npos ||
        track.artist.find_first_not_of(" \t") == string::npos ||
        track.genre.find_first_not_of(" \t") == string::npos)
    {
        ViewPrinter::Error("Некорректные данные трека. Повторите ввод.\n");

        return false;
    }

    return true;
}


void Tasks::printPlaylist(const vector<Track>& tracks)
{
    for (const auto& track : tracks)
    {
        cout << track.title << " | " << track.artist << " | " << track.duration
            << " с | " << track.genre << '\n';
    }
}


bool Tasks::findTrack(const vector<Track>& tracks)
{
    auto line = make_unique<string>();

    cout << "\nВведите название трека для поиска: ";
    if (!getline(cin, *line))
        return false;

    const auto found = find_if(tracks.begin(), tracks.end(),
        [&line](const auto& track) { return track.title == *line; });

    if (found != tracks.end())
        cout << "\nТрек найден: " << found->title << " | " << found->artist << " | " << found->duration << " с\n";
    else
        cout << "\nТрек не найден.\n";

    return true;
}


void Tasks::printPlaylistStatistics(const vector<Track>& tracks)
{
    const auto longTracks = count_if(tracks.begin(), tracks.end(),
        [](const auto& track) { return track.duration > 300; });

    cout << "\nКоличество треков длиннее 5 минут: " << longTracks << '\n';

    for (const auto& track : tracks)
    {
        if (track.duration > 300)
            cout << track.title << " | " << track.duration << " с\n";
    }

    long long totalSeconds{};

    for (const auto& track : tracks)
    {
        totalSeconds += track.duration;
    }

    const long long hours = totalSeconds / 3600;
    const long long minutes = totalSeconds / 60 % 60;
    const long long seconds = totalSeconds % 60;
    auto hoursText = make_unique<string>(to_string(hours));
    auto minutesText = make_unique<string>(to_string(minutes));
    auto secondsText = make_unique<string>(to_string(seconds));

    if (hoursText->size() < 2)
        hoursText->insert(0, 1, '0');

    if (minutesText->size() < 2)
        minutesText->insert(0, 1, '0');

    if (secondsText->size() < 2)
        secondsText->insert(0, 1, '0');

    cout << "Общая длительность: " << *hoursText << ':' << *minutesText << ':' << *secondsText << '\n';
}
