#include "pch.h"
#include "framework.h"
#include "ToCutter.h"
#include "ToCutterDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CToCutterDlg 对话框

IMPLEMENT_DYNAMIC(CToCutterDlg, CDialogEx)

CToCutterDlg::CToCutterDlg(CWnd* pParent /*=nullptr*/)
    : CDialogEx(IDD_TOCUTTER_DIALOG, pParent)
    , m_bCornerCompensation(FALSE)
    , m_bCloseCompensation(FALSE)
    , m_dCornerValue(0.0)
    , m_dCloseValue(0.0)
    , m_dOffsetX(0.0)
    , m_dOffsetY(0.0)
    , m_nSelectedPort(-1)
    , m_bPortOpen(FALSE)
{
}

CToCutterDlg::~CToCutterDlg()
{
}

void CToCutterDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO_PORT, m_comboPort);
    DDX_Control(pDX, IDC_PROGRESS, m_progress);
    DDX_Control(pDX, IDC_EDIT_STATUS, m_editStatus);
    DDX_Control(pDX, IDC_BTN_START, m_btnStart);
    DDX_Control(pDX, IDC_BTN_CANCEL, m_btnCancel);
    DDX_Control(pDX, IDC_BTN_CLOSE, m_btnClose);
    DDX_Control(pDX, IDC_BTN_SAVE_PLT, m_btnSavePlt);
    DDX_Control(pDX, IDC_BTN_ABOUT, m_btnAbout);
    DDX_Control(pDX, IDC_CHK_CORNER, m_chkCorner);
    DDX_Control(pDX, IDC_CHK_CLOSE, m_chkClose);
    DDX_Control(pDX, IDC_EDIT_CORNER_VAL, m_editCornerVal);
    DDX_Control(pDX, IDC_EDIT_CLOSE_VAL, m_editCloseVal);
    DDX_Control(pDX, IDC_EDIT_OFFSET_X, m_editOffsetX);
    DDX_Control(pDX, IDC_EDIT_OFFSET_Y, m_editOffsetY);
    DDX_Control(pDX, IDC_STATIC_FRAME_VIEW, m_preview);
    
    DDX_Check(pDX, IDC_CHK_CORNER, m_bCornerCompensation);
    DDX_Check(pDX, IDC_CHK_CLOSE, m_bCloseCompensation);
    DDX_Text(pDX, IDC_EDIT_CORNER_VAL, m_dCornerValue);
    DDX_Text(pDX, IDC_EDIT_CLOSE_VAL, m_dCloseValue);
    DDX_Text(pDX, IDC_EDIT_OFFSET_X, m_dOffsetX);
    DDX_Text(pDX, IDC_EDIT_OFFSET_Y, m_dOffsetY);
}

BEGIN_MESSAGE_MAP(CToCutterDlg, CDialogEx)
    ON_BN_CLICKED(IDC_BTN_START, &CToCutterDlg::OnBnClickedBtnStart)
    ON_BN_CLICKED(IDC_BTN_CANCEL, &CToCutterDlg::OnBnClickedBtnCancel)
    ON_BN_CLICKED(IDC_BTN_CLOSE, &CToCutterDlg::OnBnClickedBtnClose)
    ON_BN_CLICKED(IDC_BTN_SAVE_PLT, &CToCutterDlg::OnBnClickedBtnSavePlt)
    ON_BN_CLICKED(IDC_BTN_ABOUT, &CToCutterDlg::OnBnClickedBtnAbout)
    ON_CBN_SELCHANGE(IDC_COMBO_PORT, &CToCutterDlg::OnCbnSelchangeComboPort)
    ON_BN_CLICKED(IDC_CHK_CORNER, &CToCutterDlg::OnBnClickedChkCorner)
    ON_BN_CLICKED(IDC_CHK_CLOSE, &CToCutterDlg::OnBnClickedChkClose)
    ON_EN_CHANGE(IDC_EDIT_CORNER_VAL, &CToCutterDlg::OnEnChangeEditCornerVal)
    ON_EN_CHANGE(IDC_EDIT_CLOSE_VAL, &CToCutterDlg::OnEnChangeEditCloseVal)
END_MESSAGE_MAP()

// CToCutterDlg 消息处理程序

BOOL CToCutterDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // 设置窗口图标
    SetIcon(m_hIcon, TRUE);
    SetIcon(m_hIcon, FALSE);

    // 初始化进度条
    m_progress.SetRange(0, 100);
    m_progress.SetPos(0);
    
    // 初始化端口列表
    InitPortList();
    
    // 加载设置
    LoadSettings();
    
    // 更新按钮状态
    UpdateButtonStates();
    
    // 设置状态文本
    if (GetSystemDefaultLangID() == 2052) // 简体中文
    {
        SetChineseText();
    }
    else
    {
        SetEnglishText();
    }
    
    // 初始状态：端口关闭
    m_editStatus.SetWindowText(_T("port closed"));
    m_bPortOpen = FALSE;
    
    // 更新数据到控件
    UpdateData(FALSE);
    
    // 加载PLT缩略图
    LoadPltThumbnail();
    
    return TRUE;
}

void CToCutterDlg::InitPortList()
{
    // 添加USB端口
    for (int i = 0; i < 10; i++)
    {
        CString strPort;
        strPort.Format(_T("USB_%d"), i);
        m_comboPort.AddString(strPort);
    }
    
    // 添加COM端口
    for (int i = 1; i <= 20; i++)
    {
        CString strPort;
        strPort.Format(_T("COM%d"), i);
        m_comboPort.AddString(strPort);
    }
    
    // 添加TCP/IP选项
    m_comboPort.AddString(_T("TCP/IP"));
    
    // 默认选择第一个端口
    m_comboPort.SetCurSel(0);
    m_nSelectedPort = 0;
}

void CToCutterDlg::UpdateButtonStates()
{
    // 根据端口状态更新按钮
    m_btnStart.EnableWindow(m_bPortOpen ? FALSE : TRUE);
    m_btnCancel.EnableWindow(m_bPortOpen ? TRUE : FALSE);
    m_btnClose.EnableWindow(m_bPortOpen ? TRUE : FALSE);
    m_btnSavePlt.EnableWindow(TRUE);
    
    // 根据补偿选项启用/禁用编辑框
    m_editCornerVal.EnableWindow(m_bCornerCompensation);
    m_editCloseVal.EnableWindow(m_bCloseCompensation);
}

void CToCutterDlg::LoadSettings()
{
    // 从注册表或配置文件加载设置
    // 这里使用默认值
    m_bCornerCompensation = FALSE;
    m_bCloseCompensation = FALSE;
    m_dCornerValue = 0.5;
    m_dCloseValue = 0.3;
    m_dOffsetX = 0.0;
    m_dOffsetY = 0.0;
}

void CToCutterDlg::SaveSettings()
{
    // 保存设置到注册表或配置文件
    // UpdateData(TRUE) 已经获取了当前值
}

void CToCutterDlg::SetChineseText()
{
    SetWindowText(_T("ToCutter 6.07"));
    
    CWnd* pWnd = GetDlgItem(1014);
    if (pWnd) pWnd->SetWindowText(_T("端口选择："));
    
    pWnd = GetDlgItem(1016);
    if (pWnd) pWnd->SetWindowText(_T("状态："));
    
    pWnd = GetDlgItem(1017);
    if (pWnd) pWnd->SetWindowText(_T("补偿设置"));
    
    pWnd = GetDlgItem(1008);
    if (pWnd) pWnd->SetWindowText(_T("尖角补偿"));
    
    pWnd = GetDlgItem(1009);
    if (pWnd) pWnd->SetWindowText(_T("闭合补偿"));
    
    pWnd = GetDlgItem(1039);
    if (pWnd) pWnd->SetWindowText(_T("原点偏移"));
    
    pWnd = GetDlgItem(IDC_BTN_START);
    if (pWnd) pWnd->SetWindowText(_T("开始"));
    
    pWnd = GetDlgItem(IDC_BTN_CANCEL);
    if (pWnd) pWnd->SetWindowText(_T("取消"));
    
    pWnd = GetDlgItem(IDC_BTN_CLOSE);
    if (pWnd) pWnd->SetWindowText(_T("关闭"));
    
    pWnd = GetDlgItem(IDC_BTN_SAVE_PLT);
    if (pWnd) pWnd->SetWindowText(_T("保存PLT文件"));
    
    pWnd = GetDlgItem(IDC_BTN_ABOUT);
    if (pWnd) pWnd->SetWindowText(_T("关于..."));
}

void CToCutterDlg::SetEnglishText()
{
    SetWindowText(_T("ToCutter 6.07"));
    
    CWnd* pWnd = GetDlgItem(1014);
    if (pWnd) pWnd->SetWindowText(_T("Port:"));
    
    pWnd = GetDlgItem(1016);
    if (pWnd) pWnd->SetWindowText(_T("Status:"));
    
    pWnd = GetDlgItem(1017);
    if (pWnd) pWnd->SetWindowText(_T("Compensation Settings"));
    
    pWnd = GetDlgItem(1008);
    if (pWnd) pWnd->SetWindowText(_T("Corner Compensation"));
    
    pWnd = GetDlgItem(1009);
    if (pWnd) pWnd->SetWindowText(_T("Close Compensation"));
    
    pWnd = GetDlgItem(1039);
    if (pWnd) pWnd->SetWindowText(_T("Origin Offset"));
    
    pWnd = GetDlgItem(IDC_BTN_START);
    if (pWnd) pWnd->SetWindowText(_T("Start"));
    
    pWnd = GetDlgItem(IDC_BTN_CANCEL);
    if (pWnd) pWnd->SetWindowText(_T("Cancel"));
    
    pWnd = GetDlgItem(IDC_BTN_CLOSE);
    if (pWnd) pWnd->SetWindowText(_T("Close"));
    
    pWnd = GetDlgItem(IDC_BTN_SAVE_PLT);
    if (pWnd) pWnd->SetWindowText(_T("Save .Plt"));
    
    pWnd = GetDlgItem(IDC_BTN_ABOUT);
    if (pWnd) pWnd->SetWindowText(_T("About..."));
}

void CToCutterDlg::OnBnClickedBtnStart()
{
    UpdateData(TRUE);
    
    // 获取选中的端口
    CString strPort;
    m_comboPort.GetLBText(m_nSelectedPort, strPort);
    
    // 这里添加打开端口和开始切割的逻辑
    m_editStatus.SetWindowText(_T("切割中..."));
    m_progress.SetPos(50);
    m_bPortOpen = TRUE;
    UpdateButtonStates();
}

void CToCutterDlg::OnBnClickedBtnCancel()
{
    // 取消当前操作
    m_editStatus.SetWindowText(_T("已取消"));
    m_progress.SetPos(0);
    m_bPortOpen = FALSE;
    UpdateButtonStates();
}

void CToCutterDlg::OnBnClickedBtnClose()
{
    // 关闭端口
    m_editStatus.SetWindowText(_T("port closed"));
    m_bPortOpen = FALSE;
    UpdateButtonStates();
}

void CToCutterDlg::OnBnClickedBtnSavePlt()
{
    // 保存PLT文件
    CFileDialog dlg(FALSE, _T("plt"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        _T("PLT Files (*.plt)|*.plt|All Files (*.*)|*.*||"));
    
    if (dlg.DoModal() == IDOK)
    {
        CString strPath = dlg.GetPathName();
        // 这里添加保存PLT文件的逻辑
        m_editStatus.SetWindowText(_T("文件已保存: ") + strPath);
    }
}

void CToCutterDlg::OnBnClickedBtnAbout()
{
    MessageBox(_T("ToCutter 6.07\n\n切割控制软件"), _T("关于"), MB_OK | MB_ICONINFORMATION);
}

void CToCutterDlg::OnCbnSelchangeComboPort()
{
    m_nSelectedPort = m_comboPort.GetCurSel();
}

void CToCutterDlg::OnBnClickedChkCorner()
{
    UpdateData(TRUE);
    m_editCornerVal.EnableWindow(m_bCornerCompensation);
    SaveSettings();
}

void CToCutterDlg::OnBnClickedChkClose()
{
    UpdateData(TRUE);
    m_editCloseVal.EnableWindow(m_bCloseCompensation);
    SaveSettings();
}

void CToCutterDlg::OnEnChangeEditCornerVal()
{
    UpdateData(TRUE);
    SaveSettings();
}

void CToCutterDlg::OnEnChangeEditCloseVal()
{
    UpdateData(TRUE);
    SaveSettings();
}

void CToCutterDlg::LoadPltThumbnail()
{
    CString strPath = _T("c:\\CutterProCdr\\teneth.plt");
    
    if (m_pltParser.LoadFromFile(strPath))
    {
        // Set callback to generate teneth.th2 after UI rendering completes
        // (matching CutterProCdr behavior: sub_403640 called after preview)
        m_preview.SetOnPaintCompleteCallback([this]() {
            CString strTh2Path = _T("c:\\CutterProCdr\\teneth_v2.plt");
            if (m_pltParser.SaveToTh2(strTh2Path))
            {
                m_editStatus.SetWindowText(_T("PLT loaded, TH2 generated"));
            }
            else
            {
                m_editStatus.SetWindowText(_T("PLT loaded, TH2 generation failed"));
            }
        });
        
        m_preview.SetPltData(&m_pltParser);
    }
    else
    {
        m_preview.SetPltData(nullptr);
        m_preview.SetOnPaintCompleteCallback(nullptr);
        m_editStatus.SetWindowText(_T("Failed to load PLT file"));
    }
}
