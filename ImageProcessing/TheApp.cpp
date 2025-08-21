#include "pch.h"
#include "framework.h"
#include "TheApp.h"
#include "FrameMain.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


BEGIN_MESSAGE_MAP(TheApp, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()


TheApp::TheApp()
{
	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;
}

TheApp theApp;


BOOL TheApp::InitInstance()
{
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();


	AfxEnableControlContainer();

	CShellManager *pShellManager = new CShellManager;

	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	SetRegistryKey(_T("Local AppWizard-Generated Applications"));

	FrameMain* pDlg = new FrameMain();

	if (!pDlg->Create(IDD_IMAGEPROCESSING_DIALOG))
	{
		TRACE(traceAppMsg, 0, "Warning: dialog creation failed.\n");
		return FALSE;
	}

	m_pMainWnd = pDlg;
	pDlg->ShowWindow(SW_SHOW);
	pDlg->UpdateWindow();

	if (pShellManager != nullptr)
	{
		delete pShellManager;
	}

	return TRUE;
}

