#pragma once
#include <string>
#include <vector>
#include <map>
#include <utility>
#include "Track.h"
#include "Train.h"

using namespace std;

class Tasks
{
public:
    void Task1();

private:
    void generateTemperatures(vector<vector<double>>& temperatures, map<string, double>& averages, int weeks);

    void printTemperatures(const vector<vector<double>>& temperatures, int weeks);

    void printWeeklyStatistics(const map<string, double>& averages, int weeks);

    void sortAndPrintTemperatures(vector<vector<double>>& temperatures, int weeks);

public:

    void Task2();

private:
    bool collectVotes(int voteCount, map<string, double>& votes, map<string, int>& counts);

    void printFilmVotes(const map<string, double>& votes, const map<string, int>& counts);

    void printFilmRanking(const vector<pair<string, double>>& ranking);

    void findFilm(const vector<pair<string, double>>& ranking, const map<string, int>& counts);

public:

    void Task3();

private:
    bool readTrack(Track& track, int number);

    void printPlaylist(const vector<Track>& tracks);

    bool findTrack(const vector<Track>& tracks);

    void printPlaylistStatistics(const vector<Track>& tracks);

public:

    void Task4();

private:
    bool readTrain(Train& train, int number);

    void printSchedule(const vector<Train>& trains);

    void printDestinationStatistics(const map<string, int>& destinations);
};
