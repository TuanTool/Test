#include "pch.h"
#include "FrameButton.h"
#include "Resource.h"

BEGIN_MESSAGE_MAP(FrameButton, CStatic)
	ON_WM_CREATE()
	ON_COMMAND_RANGE(
		ID_START_BUTTON,
		ID_END_BUTTON,
		&FrameButton::OnButtonClicked
	)
END_MESSAGE_MAP()

FrameButton::FrameButton() {}
FrameButton::~FrameButton() {}

int FrameButton::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CStatic::OnCreate(lpCreateStruct) == -1)
		return -1;

	int left = 20;
	int top = 30;
	int right = 100;
	int bottom = 55;

	m_txZoom.Create(_T("Zoom"), WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(left, top, right, bottom), this, ID_STATIC_TEXT);
	m_btnZoomOut.Create(_T("-"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(right, top - 5, right + 60, bottom - 5), this, ID_ZOOM_OUT_BUTTON);
	m_btnZoomIn.Create(_T("+"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(right + 70, top - 5, right + 130, bottom - 5), this, ID_ZOOM_IN_BUTTON);

	top += 60; bottom += 60;
	m_txFlip.Create(_T("Flip"), WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(left, top, right, bottom), this, ID_STATIC_TEXT);
	m_btnFlipX.Create(_T("X"), WS_CHILD | WS_VISIBLE | BS_TEXT, CRect(right, top - 5, right + 60, bottom - 5), this, ID_FLIP_X_BUTTON);
	m_btnFlipY.Create(_T("Y"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(right + 70, top - 5, right + 130, bottom - 5), this, ID_FLIP_Y_BUTTON);

	top += 60; bottom += 60;
	m_txRotate.Create(_T("Rotate"), WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(left, top, right, bottom), this, ID_STATIC_TEXT);
	m_btnRotateL.Create(_T("-90"), WS_CHILD | WS_VISIBLE | BS_TEXT, CRect(right, top - 5, right + 60, bottom - 5), this, ID_ROTATE_LEFT_BUTTON);
	m_btnRotateR.Create(_T("+90"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(right + 70, top - 5, right + 130, bottom - 5), this, ID_ROTATE_RIGHT_BUTTON);

	top += 60; bottom += 60;
	m_txBrightness.Create(_T("Brightness"), WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(left, top, right, bottom), this, ID_STATIC_TEXT);
	m_btnInBrightness.Create(_T("-"), WS_CHILD | WS_VISIBLE | BS_TEXT, CRect(right, top - 5, right + 60, bottom - 5), this, ID_DECREASE_BRIGHTNESS_BUTTON);
	m_btnDeBrightness.Create(_T("+"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(right + 70, top - 5, right + 130, bottom - 5), this, ID_INCREASE_BRIGHTNESS_BUTTON);

	top += 60; bottom += 60;
	m_txContrast.Create(_T("Contrast"), WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(left, top, right, bottom), this, ID_STATIC_TEXT);
	m_btnInContrast.Create(_T("-"), WS_CHILD | WS_VISIBLE | BS_TEXT, CRect(right, top - 5, right + 60, bottom - 5), this, ID_DECREASE_CONTRAST_BUTTON);
	m_btnDeContrast.Create(_T("+"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(right + 70, top - 5, right + 130, bottom - 5), this, ID_INCREASE_CONTRAST_BUTTON);

	top += 60; bottom += 60;
	m_btnPanUp.Create(_T("Up"), WS_CHILD | WS_VISIBLE | BS_TEXT, CRect(right + 35, top - 5, right + 95, bottom - 5), this, ID_PAN_UP_BUTTON);
	top += 30; bottom += 30;
	m_txPan.Create(_T("Pan"), WS_CHILD | WS_VISIBLE | SS_LEFT, CRect(left, top, right, bottom), this, ID_STATIC_TEXT);
	m_btnPanLeft.Create(_T("Left"), WS_CHILD | WS_VISIBLE | BS_TEXT, CRect(right, top - 5, right + 60, bottom - 5), this, ID_PAN_LEFT_BUTTON);
	m_btnPanRight.Create(_T("Right"), WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, CRect(right + 70, top - 5, right + 130, bottom - 5), this, ID_PAN_RIGHT_BUTTON);
	top += 30; bottom += 30;
	m_btnPanDown.Create(_T("Down"), WS_CHILD | WS_VISIBLE | BS_TEXT, CRect(right + 35, top - 5, right + 95, bottom - 5), this, ID_PAN_DOWN_BUTTON);
	
	return 0;
}

void FrameButton::OnButtonClicked(UINT nID)
{
	GetParent()->SendMessage(WM_SEND_COMMAND, MAKEWPARAM(nID, 0), NULL);
}

void FrameButton::OnPaint()
{
	Invalidate(TRUE);
}
