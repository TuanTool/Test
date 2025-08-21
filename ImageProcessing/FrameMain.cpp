
// ImageProcessingDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "TheApp.h"
#include "FrameMain.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CAboutDlg dialog used for App About

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// FrameMain dialog



FrameMain::FrameMain(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_IMAGEPROCESSING_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_pButtons = NULL;
	m_pViewer = NULL;
	m_pMenuBar = NULL;
}

void FrameMain::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(FrameMain, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_GETMINMAXINFO()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(WM_SEND_COMMAND, &FrameMain::OnMsgCommand)
	ON_COMMAND_RANGE(
		ID_START_BUTTON,
		ID_END_BUTTON,
		&FrameMain::OnButtonClicked
	)
	ON_WM_SIZE()
END_MESSAGE_MAP()


// FrameMain message handlers

BOOL FrameMain::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon


	LONG style = GetWindowLong(m_hWnd, GWL_STYLE);
	style &= ~WS_THICKFRAME;
	style &= ~WS_MAXIMIZEBOX;
	SetWindowLong(m_hWnd, GWL_STYLE, style);

	// TODO: Add extra initialization here

	m_pViewer = new FrameViewer();
	m_pViewer->Create(NULL, WS_CHILD | WS_VISIBLE | WS_BORDER | SS_BLACKFRAME, CRect(), this);

	m_pButtons = new FrameButton();
	m_pButtons->Create(NULL, WS_CHILD | WS_VISIBLE | SS_GRAYFRAME, CRect(), this);

	m_pMenuBar = new CMenu();
	m_pMenuBar->CreateMenu();

	CMenu fileMenu;
	fileMenu.CreatePopupMenu();
	fileMenu.AppendMenu(MF_STRING, ID_OPEN_BUTTON, _T("Open"));
	fileMenu.AppendMenu(MF_STRING, ID_SAVE_BUTTON, _T("Save"));
	fileMenu.AppendMenu(MF_SEPARATOR);
	fileMenu.AppendMenu(MF_STRING, ID_CLOSE_BUTTON, _T("Close Project"));
	m_pMenuBar->AppendMenu(MF_POPUP, (UINT_PTR)fileMenu.Detach(), _T("File"));
	m_pMenuBar->AppendMenu(MF_POPUP, (UINT_PTR)fileMenu.Detach(), _T("View"));
	m_pMenuBar->AppendMenu(MF_POPUP, (UINT_PTR)fileMenu.Detach(), _T("Setting"));
	m_pMenuBar->AppendMenu(MF_POPUP, (UINT_PTR)fileMenu.Detach(), _T("Help"));

	SetMenu(m_pMenuBar);

	return TRUE;
}

void FrameMain::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void FrameMain::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}


void FrameMain::OnGetMinMaxInfo(MINMAXINFO* lpMMI)
{
	CDialogEx::OnGetMinMaxInfo(lpMMI);
	lpMMI->ptMinTrackSize.x = 1080;
	lpMMI->ptMinTrackSize.y = 600;
}


void FrameMain::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (m_pViewer && ::IsWindow(m_pViewer->GetSafeHwnd()))
	{
		m_pViewer->MoveWindow(10, 10, cx - 280, cy - 20);
	}

	if (m_pButtons && ::IsWindow(m_pButtons->GetSafeHwnd()))
	{
		m_pButtons->MoveWindow(cx - 260, 10, 250, cy - 20);
	}

	UpdateWindow();
}


// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR FrameMain::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void FrameMain::PostNcDestroy()
{
	CDialogEx::PostNcDestroy();
	AfxGetApp()->PostThreadMessage(WM_QUIT, 0, 0);
}


void FrameMain::OnCancel()
{
	DestroyWindow();
}

void FrameMain::OnButtonClicked(UINT nID)
{
	OnMsgCommand(MAKEWPARAM(nID, 0), NULL);
}

LRESULT FrameMain::OnMsgCommand(WPARAM wParam, LPARAM lParam)
{
	UINT nID = LOWORD(wParam);
	switch (nID)
	{
	case ID_OPEN_BUTTON:
	{
		m_pViewer->OpenImageFile();
		break;
	}
	case ID_CLOSE_BUTTON:
	{
		m_pViewer->CloseImageFile();
		break;
	}
	case ID_SAVE_BUTTON:
	{
		m_pViewer->SaveImageFile();
		break;
	}
	case ID_ZOOM_IN_BUTTON:
	{
		m_pViewer->ZoomIn();
		break;
	}
	case ID_ZOOM_OUT_BUTTON:
	{
		m_pViewer->ZoomOut();
		break;
	}
	case ID_FLIP_X_BUTTON:
	{
		m_pViewer->FlipX();
		break;
	}
	case ID_FLIP_Y_BUTTON:
	{
		m_pViewer->FlipY();
		break;
	}
	case ID_ROTATE_LEFT_BUTTON:
	{
		m_pViewer->RotateLeft();
		break;
	}
	case ID_ROTATE_RIGHT_BUTTON:
	{
		m_pViewer->RotateRight();
		break;
	}
	case ID_INCREASE_BRIGHTNESS_BUTTON:
	{
		m_pViewer->InBrightness();
		break;
	}
	case ID_DECREASE_BRIGHTNESS_BUTTON:
	{
		m_pViewer->DeBrightness();
		break;
	}
	case ID_INCREASE_CONTRAST_BUTTON:
	{
		m_pViewer->InContrast();
		break;
	}
	case ID_DECREASE_CONTRAST_BUTTON:
	{
		m_pViewer->DeContrast();
		break;
	}
	case ID_PAN_UP_BUTTON:
	{
		m_pViewer->PanY(TRUE);
		break;
	}
	case ID_PAN_DOWN_BUTTON:
	{
		m_pViewer->PanY(FALSE);
		break;
	}
	case ID_PAN_LEFT_BUTTON:
	{
		m_pViewer->PanX(FALSE);
		break;
	}
	case ID_PAN_RIGHT_BUTTON:
	{
		m_pViewer->PanX(TRUE);
		break;
	}
	default:
	{
	}
	}

	return 0;
}

