#include "pch.h"
#include "Algorithm.h"
#include <gdiplus.h>
using namespace Gdiplus;

void Algorithm::GetEncoderClsid(const WCHAR* format, CLSID* pClsid)
{
	UINT  num = 0;          // number of image encoders
	UINT  size = 0;         // size of the image encoder array in bytes

	ImageCodecInfo* pImageCodecInfo = NULL;

	GetImageEncodersSize(&num, &size);
	if (size == 0) {
		return;
	}

	pImageCodecInfo = (ImageCodecInfo*)(malloc(size));
	if (pImageCodecInfo == NULL) {
		return;
	}

	GetImageEncoders(num, size, pImageCodecInfo);

	for (UINT j = 0; j < num; ++j)
	{
		*pClsid = pImageCodecInfo[j].Clsid;
		free(pImageCodecInfo);
		return;
	}

	free(pImageCodecInfo);
}

void Algorithm::ApplyFlipToBitmap(Gdiplus::Bitmap* bitmap, BOOL bFlipX, BOOL bFlipY)
{
	if (!bitmap) return;

	if (bFlipX) {
		bitmap->RotateFlip(Gdiplus::RotateNoneFlipX);
	}

	if (bFlipY) {
		bitmap->RotateFlip(Gdiplus::RotateNoneFlipY);
	}
}

void Algorithm::ApplyRotateToBitmap(Gdiplus::Bitmap* bitmap, int rotation)
{
	if (!bitmap) return;

	if (rotation == 90) 
	{
		bitmap->RotateFlip(Gdiplus::Rotate90FlipNone);
	}
	else if (rotation == 180) 
	{
		bitmap->RotateFlip(Gdiplus::Rotate180FlipNone);
	}
	else if (rotation == 270) {
		bitmap->RotateFlip(Gdiplus::Rotate270FlipNone);
	}
}

void Algorithm::ApplyColorMatrixToBitmap(Gdiplus::ImageAttributes* imageAttributes, float brightness, float contrast)
{
	if (!imageAttributes) return;

	Gdiplus::ColorMatrix colorMatrix = {
		contrast, 0.0f, 0.0f, 0.0f, 0.0f,
		0.0f, contrast, 0.0f, 0.0f, 0.0f,
		0.0f, 0.0f, contrast, 0.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
		brightness, brightness, brightness, 0.0f, 1.0f
	};

	imageAttributes->SetColorMatrix(&colorMatrix, Gdiplus::ColorMatrixFlagsDefault, Gdiplus::ColorAdjustTypeBitmap);
}