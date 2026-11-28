#pragma once

#include "core/constants.h"
#include <fstream>
#include <string>

class MatchManager {
private:
    MatchFormat format;
    int scoreX;
    int scoreO;
    int winsNeeded;

    void updateWinsNeeded();

public:
    MatchManager();

    void resetSeries();
    void cycleFormat();

    MatchFormat getFormat() const;
    std::string getFormatString() const;
    std::string getShortFormatString() const;

    void addScoreX();
    void addScoreO();

    int getScoreX() const;
    int getScoreO() const;
    int getWinsNeeded() const;
    int getSeriesWinner() const;

    void save(std::ofstream& out) const;
    void load(std::ifstream& in);
};
