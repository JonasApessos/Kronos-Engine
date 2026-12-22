#include "Standard.h"

string GLFWErrorToString(uint32 IN_iErrCode)
{
	switch(static_cast<EGLFWError>(IN_iErrCode))
	{
		case EGLFWError::K_GLFW_ERR_NO_ERROR:
			return "No Error";
			break;

		case EGLFWError::K_GLFW_ERR_NOT_INITIALIZED:
			return "Not Initialized";
			break;

		case EGLFWError::K_GLFW_ERR_NO_CURRENT_CONTEXT:
			return "No Current Context";
			break;

		case EGLFWError::K_GLFW_ERR_INVALID_ENUM:
			return "Invalid Enum";
			break;

		case EGLFWError::K_GLFW_ERR_INVALID_VALUE:
			return "Invalid Value";
			break;

		case EGLFWError::K_GLFW_ERR_OUT_OF_MEMORY:
			return "Out Of Memory";
			break;

		case EGLFWError::K_GLFW_ERR_API_UNAVAILABLE:
			return "API Unavailable";
			break;

		case EGLFWError::K_GLFW_ERR_VERSION_UNAVAILABLE:
			return "Version Unavailable";
			break;

		case EGLFWError::K_GLFW_ERR_PLATFORM_ERROR:
			return "Platform Error";
			break;

		case EGLFWError::K_GLFW_ERR_FORMAT_UNAVAILABLE:
			return "Format Unavailable";
			break;

		case EGLFWError::K_GLFW_ERR_NO_WINDOW_CONTEXT:
			return "No Window Context";
			break;

		case EGLFWError::K_GLFW_ERR_CURSOR_UNAVAILABLE:
			return "Cursor Unavailable";
			break;

		case EGLFWError::K_GLFW_ERR_FEATURE_UNAVAILABLE:
			return "Feature Unavailable";
			break;

		case EGLFWError::K_GLFW_ERR_FEATURE_UNIMPLEMENTED:
			return "Feature Unimplemented";
			break;

		case EGLFWError::K_GLFW_ERR_PLATFORM_UNAVAILABLE:
			return "Platform Unavailable";
			break;

		default:
			return "Unknown";
			break;
	}
}

bool GLError(uint32 IN_iGLErr)
{
	Log rGLLog("LogOpenGL");

	switch (IN_iGLErr)
	{
	case static_cast<GLenum>(EGLError::K_GL_ERR_NO_ERROR):
		rGLLog.WriteAndDisplay("No errors detected", ELogSeverity::K_LOG_SEVERITY_INFO);
		return false;
	case static_cast<GLenum>(EGLError::K_GL_ERR_INVALID_ENUM):
		rGLLog.WriteAndDisplay("Unacceptable value has been parsed", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;
	case static_cast<GLenum>(EGLError::K_GL_ERR_INVALID_VALUE):
		rGLLog.WriteAndDisplay("Numeric argument is out of range", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;
	case static_cast<GLenum>(EGLError::K_GL_ERR_INVALID_OPERATION):
		rGLLog.WriteAndDisplay("Specific operation not allowed in current state", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;
	case static_cast<GLenum>(EGLError::K_GL_ERR_INVALID_FRAMEBUFFER_OPERATION):
		rGLLog.WriteAndDisplay("Framebuffer object not completed", ELogSeverity::K_LOG_SEVERITY_ERROR);
		break;
	case static_cast<GLenum>(EGLError::K_GL_ERR_OUT_OF_MEMORY):
		rGLLog.WriteAndDisplay("Not enought memory to execute command", ELogSeverity::K_LOG_SEVERITY_CRITICAL);
		break;
	case static_cast<GLenum>(EGLError::K_GL_ERR_STACK_UNDERFLOW):
		rGLLog.WriteAndDisplay("Attemped operation that could cause an underflow", ELogSeverity::K_LOG_SEVERITY_CRITICAL);
		break;
	case static_cast<GLenum>(EGLError::K_GL_ERR_STACK_OVERFLOW):
		rGLLog.WriteAndDisplay("Attemped operation that could cause an overflow", ELogSeverity::K_LOG_SEVERITY_CRITICAL);
		break;
	default:
		rGLLog.WriteAndDisplay("Multiple Errors Detected", ELogSeverity::K_LOG_SEVERITY_CRITICAL);
	}

	return true;
}


void DisplayAllGLError()
{
	GLenum ErrCode = glGetError();

	do
	{
		GLError(ErrCode);

	} while ((ErrCode = glGetError()));
}
