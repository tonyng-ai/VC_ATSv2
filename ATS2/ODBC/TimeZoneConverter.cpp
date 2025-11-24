////////////////////////////////////////////////////////////////////////////
//Title:       Universal Time Converter In C++
//Author:      Arun Kumar.Y 
//Email:       arunkumar.yalamarthy@ge.com
//Environment: VC++ 5.0-6.0, NT 4.0, Win95/98
//Keywords:    TimeZones, UTC Converter,Uinversal Time Conversion.
//Level:       Beginner.
//Description: An application to convert LocalTimes to universal times and vice versa
//Section      Miscellaneous
//SubSection   General
////////////////////////////////////////////////////////////////////////////

// TimeZoneConverter.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "TimeZoneConverter.h"
#include "TimeZoneConverterDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTimeZoneConverterApp

BEGIN_MESSAGE_MAP(CTimeZoneConverterApp, CWinApp)
	//{{AFX_MSG_MAP(CTimeZoneConverterApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTimeZoneConverterApp construction

CTimeZoneConverterApp::CTimeZoneConverterApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CTimeZoneConverterApp object

CTimeZoneConverterApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CTimeZoneConverterApp initialization

BOOL CTimeZoneConverterApp::InitInstance()
{
	AfxEnableControlContainer();

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

/*
#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif
*/
	CTimeZoneConverterDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	// Since the dialog has been closed, return FALSE so that we exit the
	//  application, rather than start the application's message pump.
	return FALSE;
}


/*This function returns Whether the operating system is XP or Not.*/
int g_IsWindowsXPorLater()
{
/*
  OSVERSIONINFO version;
  version.dwOSVersionInfoSize=sizeof(OSVERSIONINFO);
  GetVersionEx(&version);

  return ((version.dwMajorVersion > 5) || ((version.dwMajorVersion == 5) && (version.dwMinorVersion >= 1)));
*/
	return 1;
}