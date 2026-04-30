#pragma once
#include "PltParser.h"
#include <functional>

class CPltPreviewWnd : public CStatic
{
    DECLARE_DYNAMIC(CPltPreviewWnd)

public:
    CPltPreviewWnd();
    virtual ~CPltPreviewWnd();

    void SetPltData(const CPltParser* pParser);

    // Callback invoked after OnPaint rendering is complete
    void SetOnPaintCompleteCallback(std::function<void()> callback);

protected:
    afx_msg void OnPaint();
    DECLARE_MESSAGE_MAP()

private:
    const CPltParser* m_pParser;
    std::function<void()> m_onPaintComplete;

    void DrawThumbnail(CDC* pDC, const CRect& rcClient);
};
