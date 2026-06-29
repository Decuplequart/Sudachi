#include "BmsParser.h"
#include <fstream>
#include <iostream>
#include <algorithm>

bool BmsParser::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        parseLine(line);
    }

    return true;
}

void BmsParser::parseLine(const std::string& line) {
    if (line.empty()) return;

    // 初期BPM
    if (line.rfind("#BPM ", 0) == 0) {
        initialBpm = std::stod(line.substr(5));
        return;
    }

    // BPM定義 (#BPMxx)
    if (line.rfind("#BPM", 0) == 0 && line.size() > 7) {
        std::string key = line.substr(4, 2);
        double value = std::stod(line.substr(7));
        bpmTable[key] = value;
        return;
    }

    // 通常ノート処理
    if (line.size() < 7 || line[0] != '#') return;

    size_t colon = line.find(':');
    if (colon == std::string::npos) return;

    std::string header = line.substr(1, colon - 1);
    std::string data = line.substr(colon + 1);

    if (header.size() != 5) return;

    int measure = std::stoi(header.substr(0, 3));
    int lane = std::stoi(header.substr(3, 2));

    // ノーツ
    if (lane >= 11 && lane <= 19) {
        parseNoteData(measure, lane, data);
    }

    // BPM変更（08レーン）
    if (lane == 8) {
        int count = data.size() / 2;
        for (int i = 0; i < count; i++) {
            std::string v = data.substr(i * 2, 2);
            if (v == "00") continue;

            double beat =
                measure * 4.0 +
                (4.0 * i / count);

            if (bpmTable.count(v)) {
                BpmEvent e;
                e.beat = beat;
                e.bpm = bpmTable[v];
                bpmEvents.push_back(e);
            }
        }
    }
}

void BmsParser::printNotes() {
    std::cout << "notes count: " << notes.size() << "\n";

    for (const auto& n : notes) {
        std::cout << "time: " << n.time
                  << " measure: " << n.measure
                  << " lane: " << n.lane
                  << " pos: " << n.position
                  << "\n";
    }
}

void BmsParser::parseNoteData(int measure, int lane, const std::string& data) {
    int len = data.size();
    if (len % 2 != 0) return;

    int count = len / 2;

    for (int i = 0; i < count; i++) {
        std::string value = data.substr(i * 2, 2);
        if (value == "00") continue;

        Note note;
        note.measure = measure;
        note.lane = lane;
        note.position = i;
        note.divisions = count;
        note.value = value;

        // ★ここ重要
        note.beat = measure * 4.0 + (4.0 * i / count);

        note.time = 0.0;

        notes.push_back(note);
    }
}

void BmsParser::calculateTiming() {
    // BPMイベントをソート
    std::sort(bpmEvents.begin(), bpmEvents.end(),
              [](const BpmEvent& a, const BpmEvent& b) {
                  return a.beat < b.beat;
              });

    for (auto& n : notes) {
        double currentBeat = 0.0;
        double currentTime = 0.0;
        double currentBpm = initialBpm;

        for (const auto& e : bpmEvents) {
            if (e.beat >= n.beat) break;

            double deltaBeat = e.beat - currentBeat;
            currentTime += deltaBeat * (60.0 / currentBpm);

            currentBeat = e.beat;
            currentBpm = e.bpm;
        }

        double remainBeat = n.beat - currentBeat;
        currentTime += remainBeat * (60.0 / currentBpm);

        n.time = currentTime;
    }
}