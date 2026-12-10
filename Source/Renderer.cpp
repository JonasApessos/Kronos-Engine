#include "Renderer.h"


Renderer::Renderer()
{
	Init();
}

Renderer::~Renderer()
{

}

void Renderer::Init()
{
}

void Renderer::EnableMode(EEnableMode IN_eEnable, bool IN_bEnable)
{
	if (IN_bEnable && !IsModeEnabled(IN_eEnable))
	{
		glEnable(static_cast<GLenum>(IN_eEnable));

		rLog.WriteAndDisplay("Mode " + TransModeToStr(IN_eEnable)  + " is Enabled");
	}
	else if (!IN_bEnable && IsModeEnabled(IN_eEnable))
	{
		glDisable(static_cast<GLenum>(IN_eEnable));

		rLog.WriteAndDisplay("Mode " + TransModeToStr(IN_eEnable)  + " is Disabled");
	}
	else
	{
		string sTemp = (IsModeEnabled(IN_eEnable) ? "Enabled" : "Disabled");

		rLog.WriteAndDisplay("Mode " + TransModeToStr(IN_eEnable)  + " is already " + sTemp);
	}

	DisplayAllGLError();
}

string Renderer::TransModeToStr(EEnableMode IN_eEnable)
{
	switch(IN_eEnable)
	{
		case EEnableMode::K_ENABLE_MODE_BLEND:
			return "GL_BLEND";

		case EEnableMode::K_ENABLE_MODE_CLIP_DISTANCE:
			return "GL_CLIP_DISTANCE";

		case EEnableMode::K_ENABLE_MODE_COLOR_LOGIC_OP:
			return "GL_COLOR_LOGIC_OP";

		case EEnableMode::K_ENABLE_MODE_CULL_FACE:
			return "GL_CULL_FACE";

		case EEnableMode::K_ENABLE_MODE_DEBUG_OUTPUT:
			return "GL_DEBUG_OUTPUT";

		case EEnableMode::K_ENABLE_MODE_DEBUG_OUTPUT_SYNCHRONOUS:
			return "GL_DEBUG_OUTPUT_SYNCHRONOUS";

		case EEnableMode::K_ENABLE_MODE_DEPTH_CLAMP:
			return "GL_DEPTH_CLAMP";

		case EEnableMode::K_ENABLE_MODE_DEPTH_TEST:
			return "GL_DEPTH_TEST";

		case EEnableMode::K_ENABLE_MODE_DITHER:
			return "GL_DITHER";

		case EEnableMode::K_ENABLE_MODE_FRAMEBUFFER_SRGB:
			return "GL_FRAMEBUFFER_SRGB";

		case EEnableMode::K_ENABLE_MODE_LINE_SMOOTH:
			return "GL_LINE_SMOOTH";

		case EEnableMode::K_ENABLE_MODE_MULTISAMPLE:
			return "GL_MULTISAMPLE";

		case EEnableMode::K_ENABLE_MODE_POLYGON_OFFSET_FILL:
			return "GL_POLYGON_OFFSET_FILL";

		case EEnableMode::K_ENABLE_MODE_POLYGON_OFFSET_LINE:
			return "GL_POLYGON_OFFSET_LINE";

		case EEnableMode::K_ENABLE_MODE_POLYGON_OFFSET_POINT:
			return "GL_POLYGON_OFFSET_POINT";

		case EEnableMode::K_ENABLE_MODE_POLYGON_SMOOTH:
			return "GL_POLYGON_SMOOTH";

		case EEnableMode::K_ENABLE_MODE_PRIMITIVE_RESTART:
			return "GL_PRIMITIVE_RESTART";

		case EEnableMode::K_ENABLE_MODE_PRIMITIVE_RESTART_FIXED_INDEX:
			return "GL_PRIMITIVE_RESTART_FIXED_INDEX";

		case EEnableMode::K_ENABLE_MODE_PROGRAM_POINT_SIZE:
			return "GL_PROGRAM_POINT_SIZE";

		case EEnableMode::K_ENABLE_MODE_RASTERIZER_DISCARD:
			return "GL_RASTERIZER_DISCARD";

		case EEnableMode::K_ENABLE_MODE_SAMPLE_ALPHA_TO_COVERAGE:
			return "GL_SAMPLE_ALPHA_TO_COVERAGE";

		case EEnableMode::K_ENABLE_MODE_SAMPLE_ALPHA_TO_ONE:
			return "GL_SAMPLE_ALPHA_TO_ONE";

		case EEnableMode::K_ENABLE_MODE_SAMPLE_COVERAGE:
			return "GL_SAMPLE_COVERAGE";

		case EEnableMode::K_ENABLE_MODE_SAMPLE_MASK:
			return "GL_SAMPLE_MASK";

		case EEnableMode::K_ENABLE_MODE_SAMPLE_SHADING:
			return "GL_SAMPLE_SHADING";

		case EEnableMode::K_ENABLE_MODE_SCISSOR_TEST:
			return "GL_SCISSOR_TEST";

		case EEnableMode::K_ENABLE_MODE_STENCIL_TEST:
			return "GL_STENCIL_TEST";

		case EEnableMode::K_ENABLE_MODE_TEXTURE_CUBEMAP_SEAMLESS:
			return "GL_TEXTURE_CUBEMAP_SEAMPLESS";
	}

	return "Unknown GL Command";
}
