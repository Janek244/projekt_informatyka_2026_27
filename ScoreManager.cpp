#include <fstream>
#include "ScoreManager.hpp"

void ScoreManager::add(Score s) {
    scores.push_back(s);
    if (scores.size() > maxWynikow) {
        scores.erase(scores.begin());
    }
}

void ScoreManager::save(std::ostream& out) const {
    for (const auto& s : scores) {
        out << s.points << " " << s.time << "\n";
    }
}

void ScoreManager::load(std::istream& in) {
    scores.clear();
    Score s;
    while (in >> s.points >> s.time) {
        add(s);
    }
}

bool ScoreManager::saveToFile(const std::string& sciezka) const {
    std::ofstream plik(sciezka);
    if (!plik) return false;
    save(plik);
    return true;
}

bool ScoreManager::loadFromFile(const std::string& sciezka) {
    std::ifstream plik(sciezka);
    if (!plik) return false;
    load(plik);
    return true;
}