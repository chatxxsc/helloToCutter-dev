#pragma once

#ifndef __AFXWIN_H__
    #error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"

// CToCutterApp:
// See ToCutter.cpp for the implementation of this class
//

class CToCutterApp : public CWinApp
{
public:
    CToCutterApp();

// Overrides
public:
    virtual BOOL InitInstance();

// Implementation

    DECLARE_MESSAGE_MAP()
};
