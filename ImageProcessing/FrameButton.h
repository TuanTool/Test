#pragma once

class FrameButton : public CStatic
{
public:
	FrameButton();
	virtual ~FrameButton();

protected:
	CButton m_btnZoomIn, m_btnZoomOut, m_btnFlipX, m_btnFlipY, m_btnRotateL, m_btnRotateR, m_btnInBrightness, m_btnDeBrightness,
		m_btnInContrast, m_btnDeContrast, m_btnPanUp, m_btnPanDown, m_btnPanLeft, m_btnPanRight;

	CStatic m_txZoom, m_txFlip, m_txRotate, m_txBrightness, m_txContrast, m_txPan;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnButtonClicked(UINT nID);
	DECLARE_MESSAGE_MAP()
};
