#include "pch.h"
#include "FrameViewer.h"
#include "Algorithm.h"
#include <gdiplus.h>
using namespace Gdiplus;


BEGIN_MESSAGE_MAP(FrameViewer, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()

FrameViewer::FrameViewer() {}
FrameViewer::~FrameViewer() {}

void FrameViewer::OpenImageFile()
{
	CFileDialog dlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST, _T("Image Files (*.jpg;*.png)|*.jpg;*.png|JPG Files (*.jpg)|*.jpg|PNG Files (*.png)|*.png||"));
	if (dlg.DoModal() == IDOK)
	{
		CString path = dlg.GetPathName();
		LoadImageFile(path);
	}
}

void FrameViewer::CloseImageFile()
{
	ClearImage();
}

void FrameViewer::SaveImageFile()
{
	if (!m_image || m_image.IsNull())
	{
		AfxMessageBox(_T("Image not found!"));
		return;
	}

	CFileDialog dlg(FALSE, _T(".jpg"), _T("image"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, 
		_T("Image Files (*.jpg;*.png)|*.jpg;*.png|JPG Files (*.jpg)|*.jpg|PNG Files (*.png)|*.png||"));

	if (dlg.DoModal() == IDOK)
	{
		CString path = dlg.GetPathName();

		HBITMAP hBitmap = (HBITMAP)m_image;
		Gdiplus::Bitmap bitmap(hBitmap, NULL);

		// Apply Algorithm
		Gdiplus::ImageAttributes imageAttributes;
		Algorithm::ApplyFlipToBitmap(&bitmap, m_transform.flipX, m_transform.flipY);
		Algorithm::ApplyRotateToBitmap(&bitmap, m_transform.rotation);
		Algorithm::ApplyColorMatrixToBitmap(&imageAttributes, m_transform.brightness, m_transform.contrast);

		Gdiplus::Bitmap processedBitmap(bitmap.GetWidth(), bitmap.GetHeight(), bitmap.GetPixelFormat());
		Gdiplus::Graphics graphics(&processedBitmap);
		graphics.DrawImage(&bitmap,Gdiplus::Rect(0, 0, bitmap.GetWidth(), bitmap.GetHeight()),
			0, 0, bitmap.GetWidth(), bitmap.GetHeight(), Gdiplus::UnitPixel, &imageAttributes);

		CLSID clsid;
		if (dlg.GetFileExt() == "jpg")
			Algorithm::GetEncoderClsid
			(L"image/jpeg", &clsid);
		else
			Algorithm::GetEncoderClsid(L"image/png", &clsid);

		processedBitmap.Save(path, &clsid, NULL);

		AfxMessageBox(_T("Save file successfully!"));
	}
}

void FrameViewer::ZoomIn()
{
	m_transform.zoom *= 1.1;
	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::ZoomOut()
{
	m_transform.zoom /= 1.1;
	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::FlipX()
{
	m_transform.flipX = !m_transform.flipX;
	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::FlipY()
{
	m_transform.flipY = !m_transform.flipY;
	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::RotateLeft()
{
	if (m_transform.rotation == 0) {
		m_transform.rotation = 270;
	}
	else
	{
		m_transform.rotation -= 90;
	}

	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::RotateRight()
{
	if (m_transform.rotation == 270) {
		m_transform.rotation = 0;
	}
	else
	{
		m_transform.rotation += 90;
	}

	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::InBrightness()
{
	m_transform.brightness += 0.1;
	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::DeBrightness()
{
	m_transform.brightness -= 0.1;
	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::InContrast()
{
	m_transform.contrast += 0.1;
	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::DeContrast()
{
	m_transform.contrast -= 0.1;
	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::PanX(BOOL isRight)
{
	if (isRight)
	{
		m_transform.panX -= 50;
	}
	else {
		m_transform.panX += 50;
	}

	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::PanY(BOOL isUp)
{
	if (isUp)
	{
		m_transform.panY += 50;
	}
	else {
		m_transform.panY -= 50;
	}

	ImageProcessing();
	Invalidate(TRUE);
}

void FrameViewer::LoadImageFile(const CString& path)
{
	if (m_image && !m_image.IsNull()) 
	{
		m_image.Destroy();
		m_transform.reset();
	}

	HRESULT hr = m_image.Load(path);

	CPaintDC dc(this);
	CRect rect;
	GetClientRect(&rect);
	float pWidth = (float)rect.Width() / m_image.GetWidth();
	float pHeight = (float)rect.Height() / m_image.GetHeight();

	if (pWidth < pHeight) {
		m_transform.zoom = pWidth;
	}
	else {
		m_transform.zoom = pHeight;
	}

	if (FAILED(hr)) 
	{
		AfxMessageBox(_T("Failed to load image!"));
	}

	Invalidate();
}

void FrameViewer::ClearImage()
{
	if (m_image && !m_image.IsNull()) 
	{
		m_image.Destroy();
		m_transform.reset();
	}

	Invalidate();
}

void FrameViewer::ImageProcessing()
{
	CPaintDC dc(this);
	CRect rect;
	GetClientRect(&rect);
	Gdiplus::Graphics graphics(dc);

	//remove old img
	Gdiplus::Rect fillRect(rect.left, rect.top, rect.Width(), rect.Height());
	Gdiplus::SolidBrush brush(Gdiplus::Color(240, 240, 240));
	graphics.FillRectangle(&brush, fillRect);

	if (!m_image || m_image.IsNull())
	{
		return;
	}

	HBITMAP hBitmap = (HBITMAP)m_image;
	Gdiplus::Bitmap bitmap(hBitmap, NULL);

	// Apply Algorithm
	Gdiplus::ImageAttributes imageAttributes;
	Algorithm::ApplyFlipToBitmap(&bitmap, m_transform.flipX, m_transform.flipY);
	Algorithm::ApplyRotateToBitmap(&bitmap, m_transform.rotation);
	Algorithm::ApplyColorMatrixToBitmap(&imageAttributes, m_transform.brightness, m_transform.contrast);

	// Zoom
	int imgWidth = bitmap.GetWidth() * m_transform.zoom;
	int imgHeight = bitmap.GetHeight() * m_transform.zoom;
	Gdiplus::Bitmap previewBitMap(imgWidth, imgHeight, PixelFormat32bppARGB);
	Graphics previewGraphics(&previewBitMap);
	previewGraphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
	previewGraphics.DrawImage(&bitmap, 0, 0, imgWidth, imgHeight);

	// Draw image
	int imgX;
	int imgY;
	int recX;
	int recY;

	if (imgWidth < rect.Width())
	{
		imgX = 0;
		recX = (rect.Width() - imgWidth) / 2;
	}
	else
	{
		recX = 0;
		imgX = (imgWidth - rect.Width()) / 2;
	}

	if (imgHeight < rect.Height())
	{
		imgY = 0;
		recY = (rect.Height() - imgHeight) / 2;
	}
	else
	{
		recY = 0;
		imgY = (imgHeight - rect.Height()) / 2;
	}

	graphics.DrawImage(&previewBitMap, Rect(recX, recY, rect.Width(), rect.Height()), 
		imgX + m_transform.panX, imgY + m_transform.panY, rect.Width(), rect.Height(), Gdiplus::UnitPixel, &imageAttributes);
}

void FrameViewer::OnPaint()
{
	ImageProcessing();
}
