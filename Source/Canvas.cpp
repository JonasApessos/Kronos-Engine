#include "Canvas.h"

Canvas::Canvas(
	int32 IN_iWidth,
	int32 IN_iHeight,
	string const& IN_sTitle) :
	iWidth(IN_iWidth),
	iHeight(IN_iHeight),
	sTitle(IN_sTitle)
{
	Init();
}

Canvas::Canvas(Canvas&& IN_rCanvas) noexcept :
	fRatioX(IN_rCanvas.fRatioX),
	fRatioY(IN_rCanvas.fRatioY),
	iWidth(IN_rCanvas.iWidth),
	iHeight(IN_rCanvas.iHeight),
	sTitle(IN_rCanvas.sTitle),
	pWindow(IN_rCanvas.pWindow),
	pMonitor(IN_rCanvas.pMonitor),
	rVidMode(IN_rCanvas.rVidMode)
{
	IN_rCanvas.pWindow = nullptr;
	IN_rCanvas.pMonitor = nullptr;
}

Canvas::Canvas(Canvas const& IN_rCanvas) noexcept :
	fRatioX(IN_rCanvas.fRatioX),
	fRatioY(IN_rCanvas.fRatioY),
	iWidth(IN_rCanvas.iWidth),
	iHeight(IN_rCanvas.iHeight),
	sTitle(IN_rCanvas.sTitle),
	pWindow(IN_rCanvas.pWindow),
	pMonitor(IN_rCanvas.pMonitor),
	rVidMode(IN_rCanvas.rVidMode) {}

Canvas::~Canvas()
{
	Destroy();
}

Canvas& Canvas::operator=(Canvas const& IN_rCanvas) noexcept
{
	if (this != &IN_rCanvas)
	{
		iWidth = IN_rCanvas.iWidth;
		iHeight = IN_rCanvas.iHeight;
		fRatioX = IN_rCanvas.fRatioX;
		fRatioY = IN_rCanvas.fRatioY;
		sTitle = IN_rCanvas.sTitle;
		pWindow = IN_rCanvas.pWindow;
		pMonitor = IN_rCanvas.pMonitor;
		rVidMode = IN_rCanvas.rVidMode;
	}

	return *this;
}

Canvas& Canvas::operator=(Canvas&& IN_rCanvas) noexcept
{
	if (this != &IN_rCanvas)
	{
		iWidth = IN_rCanvas.iWidth;
		iHeight = IN_rCanvas.iHeight;
		fRatioX = IN_rCanvas.fRatioX;
		fRatioY = IN_rCanvas.fRatioY;
		sTitle = IN_rCanvas.sTitle;
		pWindow = IN_rCanvas.pWindow;
		pMonitor = IN_rCanvas.pMonitor;
		rVidMode = IN_rCanvas.rVidMode;

		IN_rCanvas.pWindow = nullptr;
		IN_rCanvas.pMonitor = nullptr;
	}

	return *this;
}

void Canvas::Destroy()
{
	if (pWindow != nullptr)
	{
		glfwDestroyWindow(pWindow);

		pWindow = nullptr;
	}

	if (pMonitor != nullptr)
	{
		delete pMonitor;

		pMonitor = nullptr;
	}
}

void Canvas::SetAspect(float IN_fAspectScalar)
{
	fRatioY = fRatioX = (IN_fAspectScalar > 1.0f) ? IN_fAspectScalar : fRatioX;

	SetHeight(GetWidth());
}

void Canvas::SetAspect(float IN_fAspectX, float IN_fAspectY)
{
	fRatioX = (IN_fAspectX * IN_fAspectX > 1.0f) + (1.0f * IN_fAspectX <= 1.0f);
	fRatioY = (IN_fAspectY * IN_fAspectY > 1.0f) + (1.0f * IN_fAspectY <= 1.0f);

	iHeight = GetAspectRatioHeight() * GetWidth();
}

void Canvas::OnResize(GLFWwindow* IN_rWindow, int32 IN_iWidth, int32 IN_iHeight)
{
	glViewport(
		static_cast<GLint>(IN_iWidth * 0.166f * 1.0f),
		static_cast<GLint>(IN_iHeight * 0.333f * 1.0f),
		static_cast<GLsizei>((IN_iWidth - IN_iWidth * 0.333f) * 1.0f),
		static_cast<GLsizei>((IN_iHeight * 0.667f) * 1.0f));
}

void Canvas::Init()
{
	glfwWindowHint(GLFW_SAMPLES, 4); // 2x antialiasing
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); // We want OpenGL 4.6
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	//glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // To make MacOS happy; should not be needed
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // We don't want the old OpenGL

	pWindow = CreateWindow();

	if (pWindow == nullptr)
		rLog.WriteAndDisplay("Failed to open GLFW Canvas. If you have an Intel GPU, they are not 3.3 compatible.\n");

	glfwMakeContextCurrent(pWindow);

	glfwSetWindowSizeCallback(pWindow, Canvas::OnResize);

	glfwGetWindowContentScale(pWindow, &fScaleX, &fScaleY);
}

void Canvas::SetViewport(vec2 IN_rCoord, vec2 IN_rSize)
{
	SetWidth(IN_rSize.x);
	SetHeight(IN_rSize.y);
	glViewport(
		static_cast<GLint>(IN_rCoord.x),
		static_cast<GLint>(IN_rCoord.y),
		static_cast<GLsizei>(IN_rSize.x),
		static_cast<GLsizei>(IN_rSize.y));

	rLog.WriteAndDisplay("vieport: " + to_string(iWidth) + " " + to_string(GetHeight()));
}
