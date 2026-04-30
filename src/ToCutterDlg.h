#pragma once
#include "afxcmn.h"
#include "afxwin.h"
#include "PltPreviewWnd.h"
#include "PltParser.h"

// CToCutterDlg 对话框
class CToCutterDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CToCutterDlg)

public:
    CToCutterDlg(CWnd* pParent = nullptr);
    virtual ~CToCutterDlg();

    // 对话框数据
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_TOCUTTER_DIALOG };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();

    afx_msg void OnBnClickedBtnStart();
    afx_msg void OnBnClickedBtnCancel();
    afx_msg void OnBnClickedBtnClose();
    afx_msg void OnBnClickedBtnSavePlt();
    afx_msg void OnBnClickedBtnAbout();
    afx_msg void OnCbnSelchangeComboPort();
    afx_msg void OnBnClickedChkCorner();
    afx_msg void OnBnClickedChkClose();
    afx_msg void OnEnChangeEditCornerVal();
    afx_msg void OnEnChangeEditCloseVal();

    DECLARE_MESSAGE_MAP()

private:
    // 控件变量
    CComboBox m_comboPort;
    CProgressCtrl m_progress;
    CEdit m_editStatus;
    CButton m_btnStart;
    CButton m_btnCancel;
    CButton m_btnClose;
    CButton m_btnSavePlt;
    CButton m_btnAbout;
    CButton m_chkCorner;
    CButton m_chkClose;
    CEdit m_editCornerVal;
    CEdit m_editCloseVal;
    CEdit m_editOffsetX;
    CEdit m_editOffsetY;
    CPltPreviewWnd m_preview;
    
    // 成员变量
    HICON m_hIcon;
    BOOL m_bCornerCompensation;
    BOOL m_bCloseCompensation;
    double m_dCornerValue;
    double m_dCloseValue;
    double m_dOffsetX;
    double m_dOffsetY;
    int m_nSelectedPort;
    BOOL m_bPortOpen;
    CPltParser m_pltParser;
    
    // 私有方法
    void InitPortList();
    void UpdateButtonStates();
    void LoadSettings();
    void SaveSettings();
    void SetChineseText();
    void SetEnglishText();
    void LoadPltThumbnail();
};
