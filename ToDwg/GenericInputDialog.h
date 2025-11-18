#pragma once

// 通用输入对话框类 - 基于CSDN方案的内存对话框模板实现
class CGenericInputDialog
{
public:
    CGenericInputDialog();
    virtual ~CGenericInputDialog();

    // 设置对话框属性
    void SetDialogTitle(const CString& title);
    void SetLabelText(const CString& labelText);
    void SetInputText(const CString& text);
    
    // 获取结果
    CString GetInputText() const;
    
    // 显示对话框
    int DoModal(CWnd* pParent = nullptr);
    
    // 静态便捷方法
    static CString ShowInputDialog(
        const CString& title,
        const CString& prompt,
        const CString& defaultValue = _T(""),
        CWnd* pParent = nullptr
    );

private:
    CString m_strTitle;      // 对话框标题
    CString m_strLabel;      // 标签文本
    CString m_strInput;      // 输入文本
    CString m_strResult;     // 结果文本
    HWND m_hDialog;          // 对话框句柄
    HWND m_hEditBox;         // 输入框句柄
    
    // 设置中文文本
    void SetChineseTexts();
    
    // 基于CSDN方案的内存对话框模板实现
    bool ShowMemoryDialog(HWND hParent, CString& userInput);
    LPWORD AlignDWORD(LPWORD lpIn);
    static BOOL CALLBACK MemoryDialogProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
    
    // 用于内存对话框的静态成员变量
    static CString s_strCurrentInput;  // 静态成员用于消息处理函数
    static CString s_strTitle;         // 静态成员用于标题
    
    // 控件ID定义
    enum {
        IDC_STATIC_LABEL = 1001,
        IDC_EDIT_INPUT = 1002,
        IDC_BTN_OK = IDOK,
        IDC_BTN_CANCEL = IDCANCEL
    };
};