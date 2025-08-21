#pragma once
#include "FrameViewer.h"
#include "FrameButton.h"


// FrameMain dialog
class FrameMain : public CDialogEx
{
// Construction
public:
	FrameMain(CWnd* pParent = nullptr);	// standard constructor

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_IMAGEPROCESSING_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg void OnGetMinMaxInfo(MINMAXINFO* lpMMI);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg LRESULT OnMsgCommand(WPARAM wParam, LPARAM lParam);
	afx_msg HCURSOR OnQueryDragIcon();
	virtual void PostNcDestroy();
	afx_msg void OnButtonClicked(UINT nID);
	afx_msg void OnCancel();
	DECLARE_MESSAGE_MAP()

private:
	FrameViewer* m_pViewer;
	FrameButton* m_pButtons;
	CMenu* m_pMenuBar;
};
