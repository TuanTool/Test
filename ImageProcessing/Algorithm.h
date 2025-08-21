#pragma once
class Algorithm
{
public:
	static void GetEncoderClsid(const WCHAR* format, CLSID* pClsid);
	static void ApplyFlipToBitmap(Gdiplus::Bitmap* bitmap, BOOL bFlipX, BOOL bFlipY);
	static void ApplyRotateToBitmap(Gdiplus::Bitmap* bitmap, int rotation);
	static void ApplyColorMatrixToBitmap(Gdiplus::ImageAttributes* imageAttributes, float brightness, float contrast);
};

