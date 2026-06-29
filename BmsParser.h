#pragma once
#include <string>
#include <vector>
#include <map>

struct BpmEvent {
    double beat;   // 何拍目で変わるか
    double bpm;
};

struct Note {
    int measure;
    int lane;
    int position;
    int divisions;
    std::string value;

    double beat;   // ← 追加（拍）
    double time;
};

class BmsParser {
public:
    bool load(const std::string& filename);
    void printNotes();
    void calculateTiming();

private:
    std::vector<Note> notes;
    std::vector<BpmEvent> bpmEvents;

    std::map<std::string, double> bpmTable; // BPMxx

    double initialBpm = 120.0;

    void parseLine(const std::string& line);
    void parseNoteData(int measure, int lane, const std::string& data);
};


void calculateTiming(double bpm);
