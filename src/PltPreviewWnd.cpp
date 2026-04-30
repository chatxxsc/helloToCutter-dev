#include "pch.h"
#include "PltPreviewWnd.h"

IMPLEMENT_DYNAMIC(CPltPreviewWnd, CStatic)

CPltPreviewWnd::CPltPreviewWnd()
    : m_pParser(nullptr)
{
}

CPltPreviewWnd::~CPltPreviewWnd()
{
}

void CPltPreviewWnd::SetPltData(const CPltParser* pParser)
{
    m_pParser = pParser;
    Invalidate();
    UpdateWindow();
}

void CPltPreviewWnd::SetOnPaintCompleteCallback(std::function<void()> callback)
{
    m_onPaintComplete = callback;
}

BEGIN_MESSAGE_MAP(CPltPreviewWnd, CStatic)
    ON_WM_PAINT()
END_MESSAGE_MAP()

void CPltPreviewWnd::OnPaint()
{
    CPaintDC dc(this);
    CRect rcClient;
    GetClientRect(&rcClient);

    // Fill background
    dc.FillSolidRect(&rcClient, RGB(255, 255, 255));

    // Draw border
    dc.DrawEdge(&rcClient, EDGE_SUNKEN, BF_RECT);

    if (m_pParser && !m_pParser->GetLines().empty())
    {
        DrawThumbnail(&dc, rcClient);
    }
    else
    {
        // Draw placeholder text
        dc.SetTextColor(RGB(128, 128, 128));
        dc.SetBkMode(TRANSPARENT);
        dc.DrawText(_T("No PLT preview"), -1, &rcClient,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    // Invoke callback after UI rendering is complete (matching CutterProCdr behavior)
    if (m_onPaintComplete)
    {
        m_onPaintComplete();
    }
}

void CPltPreviewWnd::DrawThumbnail(CDC* pDC, const CRect& rcClient)
{
    const std::vector<PltLine>& lines = m_pParser->GetLines();
    const PltBounds& bounds = m_pParser->GetBounds();

    if (lines.empty())
        return;

    // Determine drawing bounds
    int minX, minY, maxX, maxY;
    if (bounds.valid) {
        minX = bounds.left;
        minY = bounds.bottom;
        maxX = bounds.right;
        maxY = bounds.top;
    }
    else {
        // Compute from lines
        minX = maxX = lines[0].from.x;
        minY = maxY = lines[0].from.y;
        for (const auto& line : lines) {
            if (line.from.x < minX) minX = line.from.x;
            if (line.from.x > maxX) maxX = line.from.x;
            if (line.from.y < minY) minY = line.from.y;
            if (line.from.y > maxY) maxY = line.from.y;
            if (line.to.x < minX) minX = line.to.x;
            if (line.to.x > maxX) maxX = line.to.x;
            if (line.to.y < minY) minY = line.to.y;
            if (line.to.y > maxY) maxY = line.to.y;
        }
    }

    if (minX == maxX && minY == maxY)
        return;

    // Leave some margin
    int margin = 10;
    CRect rcDraw(rcClient);
    rcDraw.DeflateRect(margin, margin);

    if (rcDraw.Width() <= 0 || rcDraw.Height() <= 0)
        return;

    // Compute scale to fit while maintaining aspect ratio
    double dataWidth = (double)(maxX - minX);
    double dataHeight = (double)(maxY - minY);
    if (dataWidth == 0) dataWidth = 1;
    if (dataHeight == 0) dataHeight = 1;

    double scaleX = (double)rcDraw.Width() / dataWidth;
    double scaleY = (double)rcDraw.Height() / dataHeight;
    double scale = min(scaleX, scaleY);

    // Compute offset to center
    int drawWidth = (int)(dataWidth * scale);
    int drawHeight = (int)(dataHeight * scale);
    int offsetX = rcDraw.left + (rcDraw.Width() - drawWidth) / 2;
    int offsetY = rcDraw.top + (rcDraw.Height() - drawHeight) / 2;

    // Note: HPGL Y axis is upward, but screen Y is downward.
    // Flip Y to make it look correct.
    auto Transform = [&](int x, int y) -> CPoint {
        int sx = offsetX + (int)((x - minX) * scale);
        int sy = offsetY + (int)((maxY - y) * scale);
        return CPoint(sx, sy);
        };

    // Draw lines
    CPen pen(PS_SOLID, 1, RGB(0, 0, 0));
    CPen* pOldPen = pDC->SelectObject(&pen);

    for (const auto& line : lines)
    {
        CPoint pt1 = Transform(line.from.x, line.from.y);
        CPoint pt2 = Transform(line.to.x, line.to.y);
        pDC->MoveTo(pt1);
        pDC->LineTo(pt2);
    }

    pDC->SelectObject(pOldPen);
}
