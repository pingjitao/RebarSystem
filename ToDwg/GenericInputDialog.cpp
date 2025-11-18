#include "pch.h"
#include "GenericInputDialog.h"
#include <afxwin.h>

// 控件ID定义
#define IDC_STATIC_LABEL    1001
#define IDC_EDIT_INPUT      1002

// 静态成员变量初始化
CString CGenericInputDialog::s_strCurrentInput;
CString CGenericInputDialog::s_strTitle;

// 实现 CGenericInputDialog 类
CGenericInputDialog::CGenericInputDialog()
    : m_hDialog(NULL)
    , m_hEditBox(NULL)
{
    // 使用英文初始化，在运行时设置中文
    m_strTitle = _T("Input Dialog");
    m_strLabel = _T("Please enter content:");
    m_strInput = _T("");
    m_strResult = _T("");
    
    // 运行时设置中文文本
    SetChineseTexts();
}

void CGenericInputDialog::SetChineseTexts()
{
    // 使用SetWindowText在运行时设置，避免编译时编码问题
    m_strTitle.Format(_T("%c%c%c%c%c"), 0x8F93, 0x5165, 0x5BF9, 0x8BDD, 0x6846);  // 输入对话框
    m_strLabel.Format(_T("%c%c%c%c%c%c"), 0x8BF7, 0x8F93, 0x5165, 0x5185, 0x5BB9, 0xFF1A);  // 请输入内容：
}

CGenericInputDialog::~CGenericInputDialog()
{
    if (m_hDialog && IsWindow(m_hDialog))
    {
        DestroyWindow(m_hDialog);
    }
}

void CGenericInputDialog::SetDialogTitle(const CString& title)
{
    m_strTitle = title;
}

void CGenericInputDialog::SetLabelText(const CString& labelText)
{
    m_strLabel = labelText;
}

void CGenericInputDialog::SetInputText(const CString& text)
{
    m_strInput = text;
}

CString CGenericInputDialog::GetInputText() const
{
    return m_strResult;
}

// 使用基于CSDN方案的内存对话框模板实现
int CGenericInputDialog::DoModal(CWnd* pParent)
{
    HWND hParent = pParent ? pParent->GetSafeHwnd() : NULL;
    
    // 使用内存对话框模板的方式，参考CSDN方案
    CString userInput = m_strInput;
    
    // 创建内存对话框模板
    if (ShowMemoryDialog(hParent, userInput))
    {
        m_strResult = userInput;
        return IDOK;
    }
    else
    {
        m_strResult.Empty();
        return IDCANCEL;
    }
}

// 基于内存对话框模板的实现（参考CSDN方案）
bool CGenericInputDialog::ShowMemoryDialog(HWND hParent, CString& userInput)
{
    try
    {
        HGLOBAL hgbl;
        LPDLGTEMPLATE lpdt;
        LPDLGITEMTEMPLATE lpdit;
        LPWORD lpw;
        LPWSTR lpwsz;
        
        // 分配更大的内存，确保足够的空间
        hgbl = GlobalAlloc(GMEM_ZEROINIT, 4096);  // 增加到4KB
        if (!hgbl)
            return false;
            
        lpdt = (LPDLGTEMPLATE)GlobalLock(hgbl);
        if (!lpdt)  // 添加安全检查
        {
            GlobalFree(hgbl);
            return false;
        }
        
        // 定义对话框
        lpdt->style = WS_POPUP | WS_BORDER | WS_SYSMENU | DS_MODALFRAME | WS_CAPTION;
        lpdt->cdit = 4;  // 控件数量：标签、输入框、确定按钮、取消按钮
        lpdt->x = 10;
        lpdt->y = 10;
        lpdt->cx = 200;
        lpdt->cy = 100;
        
        lpw = (LPWORD)(lpdt + 1);
        *lpw++ = 0;   // 没有菜单
        *lpw++ = 0;   // 默认对话框类
        
        // 设置对话框标题，增加安全检查
        lpwsz = (LPWSTR)lpw;
        CT2W titleW(m_strTitle);
        size_t titleLen = wcslen(titleW);
        if (titleLen > 0)
        {
            wcsncpy_s(lpwsz, 100, titleW, _TRUNCATE);  // 使用更安全的函数
            lpw += titleLen + 1;
        }
        else
        {
            *lpwsz = 0;  // 空标题
            lpw += 1;
        }
        
        // 创建静态文本标签
        lpw = AlignDWORD(lpw);
        lpdit = (LPDLGITEMTEMPLATE)lpw;
        lpdit->x = 10;
        lpdit->y = 10;
        lpdit->cx = 180;
        lpdit->cy = 14;
        lpdit->id = IDC_STATIC_LABEL;
        lpdit->style = WS_CHILD | WS_VISIBLE | SS_LEFT;
        
        lpw = (LPWORD)(lpdit + 1);
        *lpw++ = 0xFFFF;
        *lpw++ = 0x0082;    // static class
        
        lpwsz = (LPWSTR)lpw;
        CT2W labelW(m_strLabel);
        size_t labelLen = wcslen(labelW);
        if (labelLen > 0)
        {
            wcsncpy_s(lpwsz, 50, labelW, _TRUNCATE);
            lpw += labelLen + 1;
        }
        else
        {
            // 使用Unicode字符码设置默认标签
            lpwsz[0] = 0x8BF7;  // 请
            lpwsz[1] = 0x8F93;  // 输
            lpwsz[2] = 0x5165;  // 入
            lpwsz[3] = 0xFF1A;  // ：
            lpwsz[4] = 0x0000;  // 结束符
            lpw += 5;
        }
        *lpw++ = 0;  // 没有创建数据
        
        // 创建输入框
        lpw = AlignDWORD(lpw);
        lpdit = (LPDLGITEMTEMPLATE)lpw;
        lpdit->x = 10;
        lpdit->y = 30;
        lpdit->cx = 180;
        lpdit->cy = 14;
        lpdit->id = IDC_EDIT_INPUT;
        lpdit->style = ES_LEFT | WS_BORDER | WS_TABSTOP | WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL;
        
        lpw = (LPWORD)(lpdit + 1);
        *lpw++ = 0xFFFF;
        *lpw++ = 0x0081;    // edit class
        
        lpwsz = (LPWSTR)lpw;
        CT2W inputW(m_strInput);
        size_t inputLen = wcslen(inputW);
        if (inputLen > 0)
        {
            wcsncpy_s(lpwsz, 50, inputW, _TRUNCATE);
            lpw += inputLen + 1;
        }
        else
        {
            *lpwsz = 0;  // 空输入
            lpw += 1;
        }
        *lpw++ = 0;  // 没有创建数据
        
        // 创建确定按钮
        lpw = AlignDWORD(lpw);
        lpdit = (LPDLGITEMTEMPLATE)lpw;
        lpdit->x = 50;
        lpdit->y = 55;
        lpdit->cx = 50;
        lpdit->cy = 14;
        lpdit->id = IDOK;
        lpdit->style = WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON;
        
        lpw = (LPWORD)(lpdit + 1);
        *lpw++ = 0xFFFF;
        *lpw++ = 0x0080;    // button class
        
        lpwsz = (LPWSTR)lpw;
        // 使用Unicode字符码避免中文编码问题
        lpwsz[0] = 0x786E;  // 确
        lpwsz[1] = 0x5B9A;  // 定
        lpwsz[2] = 0x0000;  // 结束符
        lpw += 3;  // 两个中文字符 + 结束符
        *lpw++ = 0;  // 没有创建数据
        
        // 创建取消按钮
        lpw = AlignDWORD(lpw);
        lpdit = (LPDLGITEMTEMPLATE)lpw;
        lpdit->x = 110;
        lpdit->y = 55;
        lpdit->cx = 50;
        lpdit->cy = 14;
        lpdit->id = IDCANCEL;
        lpdit->style = WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON;
        
        lpw = (LPWORD)(lpdit + 1);
        *lpw++ = 0xFFFF;
        *lpw++ = 0x0080;    // button class
        
        lpwsz = (LPWSTR)lpw;
        // 使用Unicode字符码避免中文编码问题
        lpwsz[0] = 0x53D6;  // 取
        lpwsz[1] = 0x6D88;  // 消
        lpwsz[2] = 0x0000;  // 结束符
        lpw += 3;  // 两个中文字符 + 结束符
        *lpw++ = 0;  // 没有创建数据
        
        GlobalUnlock(hgbl);
        
        // 保存当前输入值，供对话框过程使用
        s_strCurrentInput = userInput;  // 使用静态成员变量
        s_strTitle = m_strTitle;        // 保存标题
        
        // 显示模态对话框，增加异常处理
        INT_PTR result = IDCANCEL;
        try
        {
            result = DialogBoxIndirect(
                AfxGetInstanceHandle(),
                (LPDLGTEMPLATE)hgbl,
                hParent,
                (DLGPROC)MemoryDialogProc
            );
        }
        catch (...)
        {
            result = IDCANCEL;  // 异常情况下返回取消
        }
        
        GlobalFree(hgbl);
        
        if (result == IDOK)
        {
            userInput = s_strCurrentInput;  // 获取结果
            return true;
        }
        
        return false;
    }
    catch (...)
    {
        return false;
    }
}

// DWORD对齐函数——参考CSDN方案，增加安全检查
LPWORD CGenericInputDialog::AlignDWORD(LPWORD lpIn)
{
    if (!lpIn)  // 空指针检查
        return lpIn;
        
    ULONG_PTR ul = (ULONG_PTR)lpIn;  // 使瘦64位兼容的类型
    ul += 3;
    ul >>= 2;
    ul <<= 2;
    return (LPWORD)ul;
}

// 内存对话框消息处理函数——参考CSDN方案
BOOL CALLBACK CGenericInputDialog::MemoryDialogProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
        case WM_INITDIALOG:
            // 初始化对话框，设置输入框的默认文本
            SetDlgItemText(hDlg, IDC_EDIT_INPUT, s_strCurrentInput);
            
            // 实现对话框居中显示和置顶
            {
                // 获取屏幕尺寸
                int screenWidth = GetSystemMetrics(SM_CXSCREEN);
                int screenHeight = GetSystemMetrics(SM_CYSCREEN);
                
                // 获取对话框尺寸
                RECT dialogRect;
                GetWindowRect(hDlg, &dialogRect);
                int dialogWidth = dialogRect.right - dialogRect.left;
                int dialogHeight = dialogRect.bottom - dialogRect.top;
                
                // 计算居中位置
                int centerX = (screenWidth - dialogWidth) / 2;
                int centerY = (screenHeight - dialogHeight) / 2;
                
                // 设置对话框位置到屏幕中心，并置顶显示
                SetWindowPos(hDlg, HWND_TOPMOST, centerX, centerY, 0, 0, 
                           SWP_NOSIZE | SWP_SHOWWINDOW);
            }

            
            // 设置焦点到输入框
            SetFocus(GetDlgItem(hDlg, IDC_EDIT_INPUT));
            // 选中所有文本
            SendDlgItemMessage(hDlg, IDC_EDIT_INPUT, EM_SETSEL, 0, -1);
            return FALSE; // 返回FALSE因为我们自己设置了焦点
            
        case WM_COMMAND:
            switch (LOWORD(wParam))
            {
                case IDC_EDIT_INPUT:
                    // 当输入框内容变化时，获取最新的输入值
                    if (HIWORD(wParam) == EN_CHANGE)
                    {
                        TCHAR buffer[1024];
                        GetDlgItemText(hDlg, IDC_EDIT_INPUT, buffer, 1023);
                        s_strCurrentInput = buffer;
                    }
                    return TRUE;
                    
                case IDOK:
                    // 获取输入框的最终内容
                    {
                        TCHAR buffer[1024];
                        GetDlgItemText(hDlg, IDC_EDIT_INPUT, buffer, 1023);
                        s_strCurrentInput = buffer;
                    }
                    EndDialog(hDlg, IDOK);
                    return TRUE;
                    
                case IDCANCEL:
                    EndDialog(hDlg, IDCANCEL);
                    return TRUE;
            }
            break;
            
        case WM_CLOSE:
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
    }
    
    return FALSE;
}

// 静态便捷方法实现
CString CGenericInputDialog::ShowInputDialog(
    const CString& title,
    const CString& prompt,
    const CString& defaultValue,
    CWnd* pParent)
{
    CGenericInputDialog dlg;
    dlg.SetDialogTitle(title);
    dlg.SetLabelText(prompt);
    dlg.SetInputText(defaultValue);
    
    if (dlg.DoModal(pParent) == IDOK)
    {
        return dlg.GetInputText();
    }
    
    return _T(""); // 用户取消或出错
}