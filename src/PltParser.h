#pragma once
#include <vector>
#include <string>

struct PltPoint {
    int x;
    int y;
};

struct PltLine {
    PltPoint from;
    PltPoint to;
};

struct PltCommandPoint {
    int x;
    int y;
    bool penUp;  // true = PU (pen up), false = PD (pen down)
};

struct PltBounds {
    int left;
    int bottom;
    int right;
    int top;
    bool valid;

    PltBounds() : left(0), bottom(0), right(0), top(0), valid(false) {}

    void Set(int l, int b, int r, int t) {
        left = l; bottom = b; right = r; top = t; valid = true;
    }

    void Include(int x, int y) {
        if (!valid) {
            left = right = x;
            bottom = top = y;
            valid = true;
        }
        else {
            if (x < left) left = x;
            if (x > right) right = x;
            if (y < bottom) bottom = y;
            if (y > top) top = y;
        }
    }
};

class CPltParser
{
public:
    CPltParser();
    ~CPltParser();

    bool LoadFromFile(LPCTSTR lpszFileName);
    void Clear();

    const std::vector<PltLine>& GetLines() const { return m_lines; }
    const std::vector<PltCommandPoint>& GetPoints() const { return m_points; }
    const PltBounds& GetBounds() const { return m_bounds; }

    // Generate TH2 file from parsed PLT data (matching CutterProCdr teneth.th2 format)
    bool SaveToTh2(LPCTSTR lpszFileName) const;

private:
    std::vector<PltLine> m_lines;
    std::vector<PltCommandPoint> m_points;
    PltBounds m_bounds;
    int m_currX;
    int m_currY;
    bool m_penDown;

    void ProcessCommand(const std::string& cmd);
    void AddLine(int x1, int y1, int x2, int y2);
    void AddPoint(int x, int y, bool penUp);
};
