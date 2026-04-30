## 测试3.0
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

    // fprintf(fp, "U%d,0;@", maxY - minY);
    {
        char buf[64];
        sprintf(buf, "U%d,0;@", maxY - minY + offsetY + 150);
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

## 测试2.0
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

    for (const auto& pt : m_points)
    {
        int tx = pt.x - minX;
        int ty = pt.y - minY;
        tx = (maxX - minX) - tx;

        if (pt.penUp)
            writeCmd("U", ty, tx);
        else
            writeCmd("D", ty, tx);
    }

    // Footer also goes through digit swap (matching sub_402A50)
    {
        char buf[64];
        sprintf(buf, "U%d,0;@", maxY - minY);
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

## 测试1.0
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
        int ty = pt.y - minY;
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

    fprintf(fp, "U%d,0;@", maxY - minY);
    fclose(fp);
    return true;
}