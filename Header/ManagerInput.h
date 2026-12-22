#pragma once

#include <thread>
#include <vector>
#include <map>

#include "Primitives.h"

#include "InputHandler.h"

using std::map, std::vector, std::to_string, std::thread;

using Kronos::Primitives::uint64, Kronos::Primitives::uint8;

/** @enum EInputKey
* 	@brief enum for glfw input key map
*/
enum class EInputKey : int32
{
	K_INPUT_KEY_UNKNOWN = GLFW_KEY_UNKNOWN,
	K_INPUT_KEY_SPACE = GLFW_KEY_SPACE,
	K_INPUT_KEY_APOSTROPHE = GLFW_KEY_APOSTROPHE,
	K_INPUT_KEY_COMMA = GLFW_KEY_COMMA,
	K_INPUT_KEY_MINUS = GLFW_KEY_MINUS,
	K_INPUT_KEY_PERIOD = GLFW_KEY_PERIOD,
	K_INPUT_KEY_SLASH = GLFW_KEY_SLASH,
	K_INPUT_KEY_0 = GLFW_KEY_0,
	K_INPUT_KEY_1 = GLFW_KEY_1,
	K_INPUT_KEY_2 = GLFW_KEY_2,
	K_INPUT_KEY_3 = GLFW_KEY_3,
	K_INPUT_KEY_4 = GLFW_KEY_4,
	K_INPUT_KEY_5 = GLFW_KEY_5,
	K_INPUT_KEY_6 = GLFW_KEY_6,
	K_INPUT_KEY_7 = GLFW_KEY_7,
	K_INPUT_KEY_8 = GLFW_KEY_8,
	K_INPUT_KEY_9 = GLFW_KEY_9,
	K_INPUT_KEY_SEMICOLON = GLFW_KEY_SEMICOLON,
	K_INPUT_KEY_EQUAL = GLFW_KEY_EQUAL,
	K_INPUT_KEY_A = GLFW_KEY_A,
	K_INPUT_KEY_B = GLFW_KEY_B,
	K_INPUT_KEY_C = GLFW_KEY_C,
	K_INPUT_KEY_D = GLFW_KEY_D,
	K_INPUT_KEY_E = GLFW_KEY_E,
	K_INPUT_KEY_F = GLFW_KEY_F,
	K_INPUT_KEY_G = GLFW_KEY_G,
	K_INPUT_KEY_H = GLFW_KEY_H,
	K_INPUT_KEY_I = GLFW_KEY_I,
	K_INPUT_KEY_J = GLFW_KEY_J,
	K_INPUT_KEY_K = GLFW_KEY_K,
	K_INPUT_KEY_L = GLFW_KEY_L,
	K_INPUT_KEY_M = GLFW_KEY_M,
	K_INPUT_KEY_N = GLFW_KEY_N,
	K_INPUT_KEY_O = GLFW_KEY_O,
	K_INPUT_KEY_P = GLFW_KEY_P,
	K_INPUT_KEY_Q = GLFW_KEY_Q,
	K_INPUT_KEY_R = GLFW_KEY_R,
	K_INPUT_KEY_S = GLFW_KEY_S,
	K_INPUT_KEY_T = GLFW_KEY_T,
	K_INPUT_KEY_U = GLFW_KEY_U,
	K_INPUT_KEY_V = GLFW_KEY_V,
	K_INPUT_KEY_W = GLFW_KEY_W,
	K_INPUT_KEY_X = GLFW_KEY_X,
	K_INPUT_KEY_Y = GLFW_KEY_Y,
	K_INPUT_KEY_Z = GLFW_KEY_Z,
	K_INPUT_KEY_LEFT_BRACKET = GLFW_KEY_LEFT_BRACKET,
	K_INPUT_KEY_BACKSLASH = GLFW_KEY_BACKSLASH,
	K_INPUT_KEY_RIGHT_BRACKET = GLFW_KEY_RIGHT_BRACKET,
	K_INPUT_KEY_GRAVEA_CCENT = GLFW_KEY_GRAVE_ACCENT,
	K_INPUT_KEY_WORLD_1 = GLFW_KEY_WORLD_1,
	K_INPUT_KEY_WORLD_2 = GLFW_KEY_WORLD_2,
	K_INPUT_KEY_ESCAPE = GLFW_KEY_ESCAPE,
	K_INPUT_KEY_ENTER = GLFW_KEY_ENTER,
	K_INPUT_KEY_TAB = GLFW_KEY_TAB,
	K_INPUT_KEY_BACKSPACE = GLFW_KEY_BACKSPACE,
	K_INPUT_KEY_INSERT = GLFW_KEY_INSERT,
	K_INPUT_KEY_DELETE = GLFW_KEY_DELETE,
	K_INPUT_KEY_RIGHT = GLFW_KEY_RIGHT,
	K_INPUT_KEY_LEFT = GLFW_KEY_LEFT,
	K_INPUT_KEY_DOWN = GLFW_KEY_DOWN,
	K_INPUT_KEY_UP = GLFW_KEY_UP,
	K_INPUT_KEY_PAGEUP = GLFW_KEY_PAGE_UP,
	K_INPUT_KEY_PAGEDOWN = GLFW_KEY_PAGE_DOWN,
	K_INPUT_KEY_HOME = GLFW_KEY_HOME,
	K_INPUT_KEY_END = GLFW_KEY_END,
	K_INPUT_KEY_CAPS_LOCK = GLFW_KEY_CAPS_LOCK,
	K_INPUT_KEY_SCROLL_LOCK = GLFW_KEY_SCROLL_LOCK,
	K_INPUT_KEY_NUM_LOCK = GLFW_KEY_NUM_LOCK,
	K_INPUT_KEY_PRINT_SCREEN = GLFW_KEY_PRINT_SCREEN,
	K_INPUT_KEY_PAUSE = GLFW_KEY_PAUSE,
	K_INPUT_KEY_F1 = GLFW_KEY_F1,
	K_INPUT_KEY_F2 = GLFW_KEY_F2,
	K_INPUT_KEY_F3 = GLFW_KEY_F3,
	K_INPUT_KEY_F4 = GLFW_KEY_F4,
	K_INPUT_KEY_F5 = GLFW_KEY_F5,
	K_INPUT_KEY_F6 = GLFW_KEY_F6,
	K_INPUT_KEY_F7 = GLFW_KEY_F7,
	K_INPUT_KEY_F8 = GLFW_KEY_F8,
	K_INPUT_KEY_F9 = GLFW_KEY_F9,
	K_INPUT_KEY_F10 = GLFW_KEY_F10,
	K_INPUT_KEY_F11 = GLFW_KEY_F11,
	K_INPUT_KEY_F12 = GLFW_KEY_F12,
	K_INPUT_KEY_F13 = GLFW_KEY_F13,
	K_INPUT_KEY_F14 = GLFW_KEY_F14,
	K_INPUT_KEY_F15 = GLFW_KEY_F15,
	K_INPUT_KEY_F16 = GLFW_KEY_F16,
	K_INPUT_KEY_F17 = GLFW_KEY_F17,
	K_INPUT_KEY_F18 = GLFW_KEY_F18,
	K_INPUT_KEY_F19 = GLFW_KEY_F19,
	K_INPUT_KEY_F20 = GLFW_KEY_F20,
	K_INPUT_KEY_F21 = GLFW_KEY_F21,
	K_INPUT_KEY_F22 = GLFW_KEY_F22,
	K_INPUT_KEY_F23 = GLFW_KEY_F23,
	K_INPUT_KEY_F24 = GLFW_KEY_F24,
	K_INPUT_KEY_F25 = GLFW_KEY_F25,
	K_INPUT_KEY_KP0 = GLFW_KEY_KP_0,
	K_INPUT_KEY_KP1 = GLFW_KEY_KP_1,
	K_INPUT_KEY_KP2 = GLFW_KEY_KP_2,
	K_INPUT_KEY_KP3 = GLFW_KEY_KP_3,
	K_INPUT_KEY_KP4 = GLFW_KEY_KP_4,
	K_INPUT_KEY_KP5 = GLFW_KEY_KP_5,
	K_INPUT_KEY_KP6 = GLFW_KEY_KP_6,
	K_INPUT_KEY_KP7 = GLFW_KEY_KP_7,
	K_INPUT_KEY_KP8 = GLFW_KEY_KP_8,
	K_INPUT_KEY_KP9 = GLFW_KEY_KP_9,
	K_INPUT_KEY_KP_DECIMAL = GLFW_KEY_KP_DECIMAL,
	K_INPUT_KEY_KP_DIVIDE = GLFW_KEY_KP_DIVIDE,
	K_INPUT_KEY_KP_MULTIPLY = GLFW_KEY_KP_MULTIPLY,
	K_INPUT_KEY_KP_SUBTRACT = GLFW_KEY_KP_SUBTRACT,
	K_INPUT_KEY_KP_ADD = GLFW_KEY_KP_ADD,
	K_INPUT_KEY_KP_ENTER = GLFW_KEY_KP_ENTER,
	K_INPUT_KEY_KP_EQUAL = GLFW_KEY_KP_EQUAL,
	K_INPUT_KEY_LEFT_SHIFT = GLFW_KEY_LEFT_SHIFT,
	K_INPUT_KEY_LEFT_CONTROL = GLFW_KEY_LEFT_CONTROL,
	K_INPUT_KEY_LEFT_ALT = GLFW_KEY_LEFT_ALT,
	K_INPUT_KEY_LEFT_SUPER = GLFW_KEY_LEFT_SUPER,
	K_INPUT_KEY_RIGHT_SHIFT = GLFW_KEY_RIGHT_SHIFT,
	K_INPUT_KEY_RIGHT_CONTROL = GLFW_KEY_RIGHT_CONTROL,
	K_INPUT_KEY_RIGHT_ALT = GLFW_KEY_RIGHT_ALT,
	K_INPUT_KEY_RIGHT_SUPER = GLFW_KEY_RIGHT_SUPER,
	K_INPUT_KEY_MENU = GLFW_KEY_MENU,
	K_INPUT_KEY_LAST = GLFW_KEY_LAST
};

/** @enum EMouseKey
* 	@brief enum for glfw input Mouse map*/
enum class EMouseKey : int32
{
	K_MOUSE_BT_1 = GLFW_MOUSE_BUTTON_1,
	K_MOUSE_BT_2 = GLFW_MOUSE_BUTTON_2,
	K_MOUSE_BT_3 = GLFW_MOUSE_BUTTON_3,
	K_MOUSE_BT_4 = GLFW_MOUSE_BUTTON_4,
	K_MOUSE_BT_5 = GLFW_MOUSE_BUTTON_5,
	K_MOUSE_BT_6 = GLFW_MOUSE_BUTTON_6,
	K_MOUSE_BT_7 = GLFW_MOUSE_BUTTON_7,
	K_MOUSE_BT_8 = GLFW_MOUSE_BUTTON_8,
	K_MOUSE_BT_LEFT = GLFW_MOUSE_BUTTON_LEFT,
	K_MOUSE_BT_MIDDLE = GLFW_MOUSE_BUTTON_MIDDLE,
	K_MOUSE_BT_RIGHT = GLFW_MOUSE_BUTTON_RIGHT,
	K_MOUSE_BT_LAST = GLFW_MOUSE_BUTTON_LAST
};

/** @enum EGamepadKey
* 	@brief enum for glfw input Gamepad map*/
enum class EGamepadKey : int32
{
	K_GAMEPAD_BT_A = GLFW_GAMEPAD_BUTTON_A,
	K_GAMEPAD_BT_B = GLFW_GAMEPAD_BUTTON_B,
	K_GAMEPAD_BT_BACK = GLFW_GAMEPAD_BUTTON_BACK,
	K_GAMEPAD_BT_CIRCLE = GLFW_GAMEPAD_BUTTON_CIRCLE,
	K_GAMEPAD_BT_CROSS = GLFW_GAMEPAD_BUTTON_CROSS,
	K_GAMEPAD_BT_SQUARE = GLFW_GAMEPAD_BUTTON_SQUARE,
	K_GAMEPAD_BT_TRIANGLE = GLFW_GAMEPAD_BUTTON_TRIANGLE,
	K_GAMEPAD_BT_DPADDOWN = GLFW_GAMEPAD_BUTTON_DPAD_DOWN,
	K_GAMEPAD_BT_DPADLEFT = GLFW_GAMEPAD_BUTTON_DPAD_LEFT,
	K_GAMEPAD_BT_DPADRIGHT = GLFW_GAMEPAD_BUTTON_DPAD_RIGHT,
	K_GAMEPAD_BT_DPADUP = GLFW_GAMEPAD_BUTTON_DPAD_UP,
	K_GAMEPAD_BT_GUIDE = GLFW_GAMEPAD_BUTTON_GUIDE,
	K_GAMEPAD_BT_LEFTBUMPER = GLFW_GAMEPAD_BUTTON_LEFT_BUMPER,
	K_GAMEPAD_BT_RIGHTBUMPER = GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER,
	K_GAMEPAD_BT_LEFTTHUMP = GLFW_GAMEPAD_BUTTON_LEFT_THUMB,
	K_GAMEPAD_BT_RIGHTTHUMP = GLFW_GAMEPAD_BUTTON_RIGHT_THUMB,
	K_GAMEPAD_BT_START = GLFW_GAMEPAD_BUTTON_START,
	K_GAMEPAD_BT_LAST = GLFW_GAMEPAD_BUTTON_LAST
};

/** @enum EJoysticKey
* 	@brief enum for glfw input Joystic map*/
enum class EJoysticKey : int32
{
	K_JOYSTIC_1 = GLFW_JOYSTICK_1,
	K_JOYSTIC_2 = GLFW_JOYSTICK_2,
	K_JOYSTIC_3 = GLFW_JOYSTICK_3,
	K_JOYSTIC_4 = GLFW_JOYSTICK_4,
	K_JOYSTIC_5 = GLFW_JOYSTICK_5,
	K_JOYSTIC_6 = GLFW_JOYSTICK_6,
	K_JOYSTIC_7 = GLFW_JOYSTICK_7,
	K_JOYSTIC_8 = GLFW_JOYSTICK_8,
	K_JOYSTIC_9 = GLFW_JOYSTICK_9,
	K_JOYSTIC_10 = GLFW_JOYSTICK_10,
	K_JOYSTIC_11 = GLFW_JOYSTICK_11,
	K_JOYSTIC_12 = GLFW_JOYSTICK_12,
	K_JOYSTIC_13 = GLFW_JOYSTICK_13,
	K_JOYSTIC_14 = GLFW_JOYSTICK_14,
	K_JOYSTIC_15 = GLFW_JOYSTICK_15,
	K_JOYSTIC_16 = GLFW_JOYSTICK_16,
	K_JOYSTIC_LAST = GLFW_JOYSTICK_LAST,
};

/** @enum EModKey
* 	@brief enum for glfw input Mod map*/
enum class EMod : int32
{
	K_MOD_SHIFT = GLFW_MOD_SHIFT,
	K_MOD_CONTROL = GLFW_MOD_CONTROL,
	K_MOD_ALT = GLFW_MOD_ALT,
	K_MOD_SUPER = GLFW_MOD_SUPER,
	K_MOD_CAPSLOCK = GLFW_MOD_CAPS_LOCK,
	K_MOD_NUMLOCK = GLFW_MOD_NUM_LOCK
};

/** @enum EInputState
* 	@brief enum for glfw key state*/
enum class EInputState : int32
{
	K_INPUT_STATE_RELEASE = GLFW_RELEASE,
	K_INPUT_STATE_PRESS = GLFW_PRESS,
	K_INPUT_STATE_REPEAT = GLFW_REPEAT,
	K_INPUT_STATE_HOLD = 3
};

/** @enum EDeviceType
* 	@brief enum for input Device type*/
enum class EDeviceType : uint8
{
	K_DEVICE_TYPE_KEYBOARD = 0,
	K_DEVICE_TYPE_MOUSE = 1,
	K_DEVICE_TYPE_JOYSTIC = 2,
	K_DEVICE_TYPE_GAMEPAD = 3,
	K_DEVICE_TYPE_UNKNOWN = 4
};

/** @struct SMouseMotionInputFrame
* 	@brief structure for Mouse motion input frame
*	capture input event per frame
*/
struct SMouseMotionInputFrame
{
	bool bIsInputConsumed = true;
	double dXPos, dYPos;
};

/** @struct SMouseScrollInputFrame
* 	@brief structure for Mouse scroll input frame
*	capture input event per frame
*/
struct SMouseScrollInputFrame
{
	bool bIsInputConsumed = true;
	double dScrollX, dScrollY;
};

/** @struct SMouseKeyInputFrame
* 	@brief structure for Mouse key input frame
*	capture input event per frame
*/
struct SMouseKeyInputFrame
{
	bool bIsInputConsumed = true;
	EMouseKey eMouseKey;
	EInputState eInputState;
	EMod iMods;
};

/** @struct SInputInfo
* 	@brief structure for input info bridge.
*	This structure serves as a bridge between
*	Input Frames and callback functions
*/
struct SInputInfo
{
	bool bIsInputConsumed = true;
	string sName;
	int32 iInputKey;
	int32 iInputState;
	int32 iInputMod;
	int32 iCurrentInputState = static_cast<int32>(EInputState::K_INPUT_STATE_RELEASE);
	void (*pCallback)();

	SInputInfo(string IN_sName,
	int32 IN_iInputKey,
	int32 IN_iInputState,
	int32 IN_iInputMod,
	void (*IN_pCallback)()) :
	sName(IN_sName),
	iInputKey(IN_iInputKey),
	iInputState(IN_iInputState),
	iInputMod(IN_iInputMod),
	pCallback(*IN_pCallback) {}
};

/** @class ManagerInput
*   @brief Singleton class that manages keyboard input
*	@todo Improve Input Manager to correctly support input states
*	@todo Seperate Devices from Input Manager
*   @todo Map key callback by device type*/
class ManagerInput
{
public:

	ManagerInput(ManagerInput const&) = delete;
	ManagerInput(ManagerInput&&) = delete;

	ManagerInput& operator=(ManagerInput const&) = delete;
	ManagerInput& operator=(ManagerInput&&) = delete;

	static ManagerInput* GetInstance();

	static inline void SetCurrentWindow(GLFWwindow* IN_pWindow);

	static inline GLFWwindow* GetCurrentWindow();
	static inline SMouseKeyInputFrame GetMouseKeyInputFrame();
	static inline SMouseMotionInputFrame GetMouseMotionInputFrame();
	static inline SMouseScrollInputFrame GetMouseScrollInputFrame();

	static void BindInput(string const& IN_sName, EInputKey IN_eInputKey, EInputState IN_eInputState, void (*IN_pCallback)());
	static void BindInput(string const& IN_sName, EMouseKey IN_eInputMouseKey, EInputState IN_eInputState, void (*IN_pCallback)());
	static void BindInput(string const& IN_sName, EDeviceType IN_eDeviceType, void (*IN_pCallback)());

	static void ProcessInput();

protected:
	static SMouseKeyInputFrame rMouseInputFrame;
	static SMouseMotionInputFrame rMouseMotionInputFrame;
	static SMouseScrollInputFrame rMouseScrollInputFrame;

	static void CallKeyInputList(vector<SInputInfo> & IN_sInputInfo);
	static void CallMousePosList(vector<SInputInfo> const& IN_sInputInfo);
	static void CallMouseButtonInputList(vector<SInputInfo> const& IN_sInputInfo);
	static void CallScrollInputList(vector<SInputInfo> const& IN_sInputInfo);
	//static void CallCursorEnterList(vector<SInputInfo> const& IN_sInputInfo);

	static void OnKey(GLFWwindow* IN_pWindow, int IN_iKeyCode, int IN_iScanCode, int IN_iAction, int IN_iMods);
	static void OnMousePos(GLFWwindow* IN_pWindow, double IN_dPosX, double IN_dPosY);
	static void OnMouseButton(GLFWwindow* IN_pWindow, int IN_iButton, int IN_iAction, int IN_iMods);
	static void OnScroll(GLFWwindow* IN_pWindow, double IN_dOffsetX, double IN_dOffsetY);
	//static void OnCursorEnter(GLFWwindow* IN_pWindow, int IN_iEntered);
private:
	//incremental id, there is no recycling.
	static uint64 iInputHandlerID;

	static map<EDeviceType, vector<SInputInfo>> rKeyboardKeyList;

	static GLFWwindow* pCurrentWindowInput;

	static ManagerInput* pInputManager;

	static Log rLog;

	ManagerInput();
};

inline void ManagerInput::SetCurrentWindow(GLFWwindow* IN_pWindow)
{
	pCurrentWindowInput = IN_pWindow;

	if(pCurrentWindowInput != nullptr)
	{
		glfwSetKeyCallback(pCurrentWindowInput, ManagerInput::OnKey);
		glfwSetCursorPosCallback(pCurrentWindowInput, ManagerInput::OnMousePos);
		//glfwSetCursorEnterCallback(pCurrentWindowInput, ManagerInput::OnCursorEnter);
		glfwSetMouseButtonCallback(pCurrentWindowInput, ManagerInput::OnMouseButton);
		glfwSetScrollCallback(pCurrentWindowInput, ManagerInput::OnScroll);
	}

}

inline GLFWwindow* ManagerInput::GetCurrentWindow() { return pCurrentWindowInput; }

inline SMouseKeyInputFrame ManagerInput::GetMouseKeyInputFrame() { return rMouseInputFrame; }
inline SMouseMotionInputFrame ManagerInput::GetMouseMotionInputFrame() { return rMouseMotionInputFrame; }
inline SMouseScrollInputFrame ManagerInput::GetMouseScrollInputFrame() { return rMouseScrollInputFrame; }
