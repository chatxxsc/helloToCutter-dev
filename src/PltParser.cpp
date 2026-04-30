#include "pch.h"
#include "PltParser.h"
#include <stdio.h>

CPltParser::CPltParser()
    : m_currX(0), m_currY(0), m_penDown(false)
{
}

CPltParser::~CPltParser()
{
}

void CPltParser::Clear()
{
    m_lines.clear();
    m_points.clear();
    m_bounds = PltBounds();
    m_currX = 0;
    m_currY = 0;
    m_penDown = false;
}

void CPltParser::AddPoint(int x, int y, bool penUp)
{
    PltCommandPoint pt;
    pt.x = x;
    pt.y = y;
    pt.penUp = penUp;
    m_points.push_back(pt);
}

bool CPltParser::SaveToTh2(LPCTSTR lpszFileName) const
{
    if (m_points.empty())
        return false;

    // Compute bounds (matching sub_402A90)
    int minX = m_points[0].x, maxX = m_points[0].x;
    int minY = m_points[0].y, maxY = m_points[0].y;
    for (const auto& pt : m_points)
    {
        if (pt.x < minX) minX = pt.x;
        if (pt.x > maxX) maxX = pt.x;
        if (pt.y < minY) minY = pt.y;
        if (pt.y > maxY) maxY = pt.y;
    }

    FILE* fp = nullptr;
    _tfopen_s(&fp, lpszFileName, _T("w"));
    if (!fp)
        return false;

    fprintf(fp, "TKN;U0,0;");

    // 添加头部Y轴偏移 5cm
    int offsetY = 0*40;  // 头部偏移量mm单位
    // {
    //     char buf[64];
    //     sprintf(buf, "U%d,0;", offsetY);  // 5cm偏移
    //     if (buf[1])
    //     {
    //         switch (buf[1])
    //         {
    //         case '3': buf[1] = '4'; break;
    //         case '4': buf[1] = '3'; break;
    //         case '6': buf[1] = '7'; break;
    //         case '7': buf[1] = '6'; break;
    //         }
    //     }
    //     fprintf(fp, "%s", buf);
    // }

    auto writeCmd = [fp](const char* prefix, int y, int x)
    {
        char buf[64];
        sprintf(buf, "%s%d,%d;", prefix, y, x);
        // Digit swap at buf[1]: 3↔4, 6↔7 (matching sub_402A50)
        if (buf[1])
        {
            switch (buf[1])
            {
            case '3': buf[1] = '4'; break;
            case '4': buf[1] = '3'; break;
            case '6': buf[1] = '7'; break;
            case '7': buf[1] = '6'; break;
            }
        }
        fprintf(fp, "%s", buf);
    };

    int prev_ty = 0, prev_tx = 0;
    bool bPrevPenUp = false;
    for (const auto& pt : m_points)
    {
        int tx = pt.x - minX;
        int ty = pt.y - minY + offsetY;
        tx = (maxX - minX) - tx;

        if (pt.penUp)
        {
            writeCmd("U", ty, tx);
            bPrevPenUp = true;
            prev_ty = ty;
            prev_tx = tx;
        }
        else
        {
            // Every penDown after penUp: insert D at the PU position first
            if (bPrevPenUp)
            {
                writeCmd("D", prev_ty, prev_tx);
                bPrevPenUp = false;
            }
            writeCmd("D", ty, tx);
        }
    }

    // fprintf(fp, "U%d,0;@", maxY - minY); 37.69*40
    {
        char buf[64];
        sprintf(buf, "U%d,0;@", maxY - minY + offsetY + 1508);
        if (buf[1])
        {
            switch (buf[1])
            {
            case '3': buf[1] = '4'; break;
            case '4': buf[1] = '3'; break;
            case '6': buf[1] = '7'; break;
            case '7': buf[1] = '6'; break;
            }
        }
        fprintf(fp, "%s", buf);
    }    
    fclose(fp);
    return true;
}

bool CPltParser::LoadFromFile(LPCTSTR lpszFileName)
{
    Clear();

    FILE* fp = nullptr;
    _tfopen_s(&fp, lpszFileName, _T("rb"));
    if (!fp)
        return false;

    fseek(fp, 0, SEEK_END);
    long len = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (len <= 0) {
        fclose(fp);
        return false;
    }

    std::vector<char> buffer(len + 1);
    fread(buffer.data(), 1, len, fp);
    buffer[len] = '\0';
    fclose(fp);

    // Parse commands separated by ';'
    std::string cmd;
    for (long i = 0; i < len; ++i)
    {
        char c = buffer[i];
        if (c == '\r' || c == '\n')
            continue;

        if (c == ';')
        {
            if (!cmd.empty())
            {
                ProcessCommand(cmd);
                cmd.clear();
            }
        }
        else
        {
            cmd += c;
        }
    }

    // Process last command if no trailing semicolon
    if (!cmd.empty())
    {
        ProcessCommand(cmd);
    }

    return true;
}

void CPltParser::ProcessCommand(const std::string& cmd)
{
    if (cmd.length() < 2)
        return;

    if (cmd[0] == 'P' && (cmd[1] == 'D' || cmd[1] == 'U'))
    {
        bool isPenUp = (cmd[1] == 'U');

        size_t i = 2;
        while (i < cmd.length())
        {
            // Skip non-digit, non-'-'
            while (i < cmd.length() && !((cmd[i] >= '0' && cmd[i] <= '9') || cmd[i] == '-'))
                i++;
            if (i >= cmd.length()) break;

            // Parse X
            size_t start = i;
            while (i < cmd.length() && ((cmd[i] >= '0' && cmd[i] <= '9') || cmd[i] == '-'))
                i++;
            int x = atoi(cmd.substr(start, i - start).c_str());

            // Skip separator
            while (i < cmd.length() && cmd[i] != ',' && cmd[i] != ' ' && cmd[i] != ';')
                i++;
            if (i < cmd.length() && (cmd[i] == ',' || cmd[i] == ' '))
                i++;

            // Parse Y
            start = i;
            while (i < cmd.length() && ((cmd[i] >= '0' && cmd[i] <= '9') || cmd[i] == '-'))
                i++;
            if (start == i) break; // No Y value
            int y = atoi(cmd.substr(start, i - start).c_str());

            // Process point
            if (isPenUp)
            {
                AddPoint(x, y, true);  // Record pen-up move
                m_currX = x;
                m_currY = y;
                m_penDown = false;
            }
            else
            {
                if (m_penDown)
                {
                    AddLine(m_currX, m_currY, x, y);
                    AddPoint(x, y, false);  // Record pen-down draw
                }
                else
                {
                    // First point after pen-up: record as pen-up move to start, then pen-down
                    AddPoint(x, y, false);  // Record pen-down draw
                }
                m_currX = x;
                m_currY = y;
                m_penDown = true;
            }

            // Skip trailing separator
            while (i < cmd.length() && (cmd[i] == ',' || cmd[i] == ' '))
                i++;
        }
    }
    else if ((cmd[0] == 'T' && cmd[1] == 'B') || (cmd[0] == 'D' && cmd[1] == 'B'))
    {
        size_t i = 2;
        int count = 0;
        int values[4] = { 0 };

        while (i < cmd.length() && count < 4)
        {
            while (i < cmd.length() && !((cmd[i] >= '0' && cmd[i] <= '9') || cmd[i] == '-'))
                i++;
            if (i >= cmd.length()) break;

            size_t start = i;
            while (i < cmd.length() && ((cmd[i] >= '0' && cmd[i] <= '9') || cmd[i] == '-'))
                i++;
            values[count++] = atoi(cmd.substr(start, i - start).c_str());

            while (i < cmd.length() && (cmd[i] == ',' || cmd[i] == ' '))
                i++;
        }

        if (count >= 4)
        {
            m_bounds.Set(values[0], values[1], values[2], values[3]);
        }
    }
}

void CPltParser::AddLine(int x1, int y1, int x2, int y2)
{
    PltLine line;
    line.from.x = x1;
    line.from.y = y1;
    line.to.x = x2;
    line.to.y = y2;
    m_lines.push_back(line);

    m_bounds.Include(x1, y1);
    m_bounds.Include(x2, y2);
}
