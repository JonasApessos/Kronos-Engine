#pragma once

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include "glm/glm.hpp"

#include "Standard.h"
#include "Primitives.h"
#include "Log.h"
#include "ManagerInput.h"
#include <string>

using std::to_string;
using glm::vec2;
using Kronos::Primitives::uint32;

/** @enum EHints
*   @brief GLFW window hint flags*/
enum class ECanvasHints : uint32
{
	K_CANVAS_HINTS_RED_BITS = GLFW_RED_BITS,
	K_CANVAS_HINTS_GREEN_BITS = GLFW_GREEN_BITS,
	K_CANVAS_HINTS_BLUE_BITS = GLFW_BLUE_BITS,
	K_CANVAS_HINTS_ALPHA_BITS = GLFW_ALPHA_BITS,
	K_CANVAS_HINTS_DEPTH_BITS = GLFW_DEPTH_BITS,
	K_CANVAS_HINTS_STENCIL_BITS = GLFW_STENCIL_BITS,
	K_CANVAS_HINTS_ACCUM_RED_BITS = GLFW_ACCUM_RED_BITS,
	K_CANVAS_HINTS_ACCUM_GREEN_BITS = GLFW_ACCUM_GREEN_BITS,
	K_CANVAS_HINTS_ACCUM_BLUE_BITS = GLFW_ACCUM_BLUE_BITS,
	K_CANVAS_HINTS_ACCUM_ALPHA_BITS = GLFW_ACCUM_ALPHA_BITS,
	K_CANVAS_HINTS_AUX_BUFFERS = GLFW_AUX_BUFFERS,
	K_CANVAS_HINTS_STEREO = GLFW_STEREO,
	K_CANVAS_HINTS_SAMPLES = GLFW_SAMPLES,
	K_CANVAS_HINTS_SRGB_CAPABLE = GLFW_SRGB_CAPABLE,
	K_CANVAS_HINTS_DOUBLE_BUFFER = GLFW_DOUBLEBUFFER,
	K_CANVAS_HINTS_REFRESH_RATE = GLFW_REFRESH_RATE,
	K_CANVAS_HINTS_CLIENT_API = GLFW_CLIENT_API,
	K_CANVAS_HINTS_CONTEXT_CREATION_API = GLFW_CONTEXT_CREATION_API,
	K_CANVAS_HINTS_CONTEXT_VERSION_MAJOR = GLFW_CONTEXT_VERSION_MAJOR,
	K_CANVAS_HINTS_CONTEXT_VERSION_MINOR = GLFW_CONTEXT_VERSION_MINOR,
	K_CANVAS_HINTS_VERSION_MAJOR = GLFW_VERSION_MAJOR,
	K_CANVAS_HINTS_VERSION_MINOR = GLFW_VERSION_MINOR,
	K_CANVAS_HINTS_OPENGL_FORWARD_COMPAT = GLFW_OPENGL_FORWARD_COMPAT,
	K_CANVAS_HINTS_OPENGL_DEBUG_CONTEXT = GLFW_OPENGL_DEBUG_CONTEXT,
	K_CANVAS_HINTS_OPENGL_PROFILE = GLFW_OPENGL_PROFILE,
	K_CANVAS_HINTS_CONTEXT_ROBUSTNESS = GLFW_CONTEXT_ROBUSTNESS,
	K_CANVAS_HINTS_CONTEXT_RELEASE_BEHAVIOR = GLFW_CONTEXT_RELEASE_BEHAVIOR,
	K_CANVAS_HINTS_CONTEXT_NO_ERROR = GLFW_CONTEXT_NO_ERROR,
	K_CANVAS_HINTS_COCOA_RETINA_FRAMEBUFFER = GLFW_COCOA_RETINA_FRAMEBUFFER,
	K_CANVAS_HINTS_COCOA_FRAME_NAME = GLFW_COCOA_FRAME_NAME,
	K_CANVAS_HINTS_COCOA_GRAPHICS_SWITCHING = GLFW_COCOA_GRAPHICS_SWITCHING,
	K_CANVAS_HINTS_X11_CLASS_NAME = GLFW_X11_CLASS_NAME,
	K_CANVAS_HINTS_X11_INSTANCE_NAME = GLFW_X11_INSTANCE_NAME

};

/** @enum EError
*   @brief GLFW error types*/
enum class ECanvasError : uint32
{
	K_CANVAS_ERROR_NO_ERROR = GLFW_NO_ERROR,
	K_CANVAS_ERROR_NOT_INIT = GLFW_NOT_INITIALIZED,
	K_CANVAS_ERROR_NO_CURRENT_CONTEXT = GLFW_NO_CURRENT_CONTEXT,
	K_CANVAS_ERROR_INVALID_ENUM = GLFW_INVALID_ENUM,
	K_CANVAS_ERROR_INVALID_VALUE = GLFW_INVALID_VALUE,
	K_CANVAS_ERROR_OUT_OF_MEMORY = GLFW_OUT_OF_MEMORY,
	K_CANVAS_ERROR_API_UNAVAILABLE = GLFW_API_UNAVAILABLE,
	K_CANVAS_ERROR_VERSION_UNAVAILABLE = GLFW_VERSION_UNAVAILABLE,
	K_CANVAS_ERROR_PLATFORM_ERROR = GLFW_PLATFORM_ERROR,
	K_CANVAS_ERROR_FORMAT_UNAVAILABLE = GLFW_FORMAT_UNAVAILABLE,
	K_CANVAS_ERROR_NO_WINDOW_CONTECT = GLFW_NO_WINDOW_CONTEXT
};

/** @class Canvas
*   @brief unified window system using glfw library*/
class Canvas
{
public:
	bool bIsAspectLocked = true;

	Canvas(int32 IN_iWidth, int32 IN_iHeight, string const& IN_sTitle);
	Canvas(Canvas&& IN_rCanvas) noexcept;
	Canvas(Canvas const& IN_rCanvas) noexcept;

	~Canvas();

	Canvas& operator=(Canvas const& IN_rCanvas) noexcept;
	Canvas& operator=(Canvas&& IN_rCanvas) noexcept;

	void Destroy();

	inline void SetIsAspectLocked(bool IN_bIsAspectLocked);

	void SetAspect(float IN_fAspectScalar);
	void SetAspect(float IN_iAspectX, float IN_iAspectY);

	inline void SetScreenSize(int32 IN_iWidth, int32 IN_iHeight);
	inline void SetWidth(int32 IN_iWidth);
	inline void SetHeight(int32 IN_iHeight);

	inline bool GetIsAspectLocked() const;

	inline float GetAspectRatioWidth() const;
	inline float GetAspectRatioHeight() const;

	inline int32 GetWidth();
	inline int32 GetHeight();

	inline GLFWwindow* GetWindow() const;

	void SetViewport(vec2 IN_rLocation, vec2 IN_rSize);

protected:
	float fRatioX = 16.0f, fRatioY = 9.0f;
	int32 iWidth = 1280, iHeight = iWidth * static_cast<int32>(fRatioY / fRatioX);
	float fScaleX = 1.f, fScaleY = 1.f;

	string sTitle = "";

	Log rLog = Log("LogWindow");

	GLFWwindow* pWindow = nullptr;
	GLFWmonitor* pMonitor = nullptr;
	GLFWvidmode rVidMode;

	inline GLFWwindow* CreateWindow();

	static void OnResize(GLFWwindow* IN_pWindow, int32 IN_iWidth, int32 IN_iHeight);

private:

	void Init();
};

inline GLFWwindow* Canvas::CreateWindow()
{
	// Open a window and create its OpenGL context
	return glfwCreateWindow(static_cast<int>(iWidth), static_cast<int>(iHeight), sTitle.c_str(), NULL, NULL);
}

inline void Canvas::SetIsAspectLocked(bool IN_bIsApsectLocked) { bIsAspectLocked = IN_bIsApsectLocked; }

inline void Canvas::SetScreenSize(int32 IN_iWidth, int32 IN_iHeight) { iWidth = IN_iWidth; iHeight = IN_iHeight; }
inline void Canvas::SetWidth(int32 IN_iWidth) { iWidth = (IN_iWidth * (IN_iWidth > 0)) + (iWidth * (IN_iWidth <= 0)); }
inline void Canvas::SetHeight(int32 IN_iHeight) { iHeight = (IN_iHeight * (IN_iHeight > 0)) + static_cast<int32>(iWidth * (fRatioY / fRatioX) * (IN_iHeight <= 0)); }


inline bool Canvas::GetIsAspectLocked() const { return bIsAspectLocked; }

inline float Canvas::GetAspectRatioWidth() const { return fRatioX / fRatioY; }
inline float Canvas::GetAspectRatioHeight() const { return fRatioY / fRatioX; }

inline int32 Canvas::GetWidth() { return iWidth; }
inline int32 Canvas::GetHeight() { return iHeight; }

inline GLFWwindow* Canvas::GetWindow() const { return pWindow; }
