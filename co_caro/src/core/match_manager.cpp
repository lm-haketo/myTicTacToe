#include "core/match_manager.h"

MatchManager::MatchManager() : format(MatchFormat::BO1), scoreX(0), scoreO(0), winsNeeded(1) {}

void MatchManager::updateWinsNeeded() {
    if (format == MatchFormat::BO1) {
        winsNeeded = 1;
    } else if (format == MatchFormat::BO3) {
        winsNeeded = 2;
    } else if (format == MatchFormat::BO5) {
        winsNeeded = 3;
    }
}

void MatchManager::resetSeries() {
    scoreX = 0;
    scoreO = 0;
    updateWinsNeeded();
}

void MatchManager::addScoreX() {
    scoreX++;
}

void MatchManager::addScoreO() {
    scoreO++;
}

int MatchManager::getScoreX() const {
    return scoreX;
}

int MatchManager::getScoreO() const {
    return scoreO;
}

int MatchManager::getWinsNeeded() const {
    return winsNeeded;
}

MatchFormat MatchManager::getFormat() const {
    return format;
}

std::string MatchManager::getFormatString() const {
    if (format == MatchFormat::BO1) return "1 van";
    if (format == MatchFormat::BO3) return "3 van (Cham 2)";
    return "5 van (Cham 3)";
}

std::string MatchManager::getShortFormatString() const {
    if (format == MatchFormat::BO1) return "1 van";
    if (format == MatchFormat::BO3) return "3 van";
    return "5 van";
}

void MatchManager::cycleFormat() {
    if (format == MatchFormat::BO1) format = MatchFormat::BO3;
    else if (format == MatchFormat::BO3) format = MatchFormat::BO5;
    else format = MatchFormat::BO1;
    updateWinsNeeded();
}

int MatchManager::getSeriesWinner() const {
    if (scoreX >= winsNeeded) return -1;
    if (scoreO >= winsNeeded) return 1;
    return 2;
}

void MatchManager::save(std::ofstream& out) const {
    out << static_cast<int>(format) << " " << scoreX << " " << scoreO << " " << winsNeeded << "\n";
}

void MatchManager::load(std::ifstream& in) {
    int formatInt = 0;
    if (in >> formatInt >> scoreX >> scoreO >> winsNeeded) {
        format = static_cast<MatchFormat>(formatInt);
    } else {
        resetSeries();
    }
}
