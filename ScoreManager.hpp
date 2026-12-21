#pragma once
#include <vector>
#include <string>
#include <iostream>

struct Score {
    int points;
    int time;
};

class ScoreManager {
    private:
        std::vector<Score> scores;
        const int maxWynikow = 10;
    public:
        void add(Score s);
        const std::vector<Score>& getScores() const { return scores; }

        void save(std::ostream& out) const;
        void load(std::istream& in);

        bool saveToFile(const std::string& sciezka) const;
        bool loadFromFile(const std::string& sciezka);
};