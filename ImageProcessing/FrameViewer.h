#pragma once


struct ImageTransform
{
	float zoom;
	float brightness;
	float contrast;
	bool flipX;
	bool flipY;
	float rotation;
	int panX;
	int panY;

	ImageTransform() 
	{
		reset();
	};

	void reset()
	{
		zoom = 1.0f;
		brightness = 0.0f;
		contrast = 1.0f;
		flipX = false;
		flipY = false;
		rotation = 0.0f;
		panX = 0;
		panY = 0;
	}
};


class FrameViewer : public CStatic
{
public:
	FrameViewer();
	virtual ~FrameViewer();

	void OpenImageFile();
	void CloseImageFile();
	void SaveImageFile();
	void ZoomIn();
	void ZoomOut();
	void FlipX();
	void FlipY();
	void RotateLeft();
	void RotateRight();
	void InBrightness();
	void DeBrightness();
	void InContrast();
	void DeContrast();
	void PanX(BOOL isRight);
	void PanY(BOOL isUp);

	void LoadImageFile(const CString& path);
	void ClearImage();

protected:
	void ImageProcessing();
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()

private:
	CImage m_image;
	ImageTransform m_transform;
};
