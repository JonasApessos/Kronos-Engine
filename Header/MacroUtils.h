#define K_MAJOR_VERSION 0
#define K_MINOR_VERSION 21
#define K_PATCH 0

#define K_DEBUG

#ifndef K_DEBUG
#ifndef NDEBUG
#define NDEBUG
#endif
#endif


#ifndef K_FORCE_GRAPHICS_OPENGL
#define K_FORCE_GRAPHICS_OPENGL 1
#endif

#ifndef K_FORCE_GRAPHICS_OPENGLES
#define K_FORCE_GRAPHICS_OPENGLES 0
#endif

#ifndef K_FORCE_GRAPHICS_VULKAN
#define K_FORCE_GRAPHICS_VULKAN 0
#endif

#ifndef K_FORCE_GRAPHICS_DIRECTX
#define K_FORCE_GRAPHICS_DIRECTX 0
#endif

#ifdef _WIN32
	#define ERRORCODE errno_t
#elif defined __linux__
	#define ERRORCODE error_t
#endif
