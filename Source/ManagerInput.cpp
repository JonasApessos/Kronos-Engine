#include "ManagerInput.h"

Log ManagerInput::rLog("LogInputManager");

map<EDeviceType, vector<SInputInfo>> ManagerInput::rKeyboardKeyList;

SMouseKeyInputFrame ManagerInput::rMouseInputFrame = SMouseKeyInputFrame();
SMouseMotionInputFrame ManagerInput::rMouseMotionInputFrame = SMouseMotionInputFrame();
SMouseScrollInputFrame ManagerInput::rMouseScrollInputFrame = SMouseScrollInputFrame();

uint64 ManagerInput::iInputHandlerID = 0;

GLFWwindow* ManagerInput::pCurrentWindowInput = nullptr;

ManagerInput* ManagerInput::pInputManager = nullptr;

ManagerInput* ManagerInput::GetInstance()
{
	if(pInputManager == nullptr)
		pInputManager = new ManagerInput();

	return pInputManager;
}

void ManagerInput::BindInput(string const& IN_sName,
EInputKey IN_eInputKey,
EInputState IN_eInputState,
void (*IN_pCallback)())
{
	rKeyboardKeyList[EDeviceType::K_DEVICE_TYPE_KEYBOARD].push_back(
		SInputInfo(
			IN_sName,
			static_cast<int32>(IN_eInputKey),
			static_cast<int32>(IN_eInputState),
			0,
			*IN_pCallback));
}

void ManagerInput::BindInput(string const& IN_sName,
EMouseKey IN_eInputMouseKey,
EInputState IN_eInputState,
void (*IN_pCallback)())
{
	rKeyboardKeyList[EDeviceType::K_DEVICE_TYPE_MOUSE].push_back(
		SInputInfo(
			IN_sName,
			static_cast<int32>(IN_eInputMouseKey),
			static_cast<int32>(IN_eInputState),
			0,
			*IN_pCallback));
}

void ManagerInput::BindInput(string const& IN_sName, EDeviceType IN_eDeviceType, void (*IN_pCallback)())
{
	rKeyboardKeyList[IN_eDeviceType].push_back(SInputInfo(IN_sName, 0, 0, 0, *IN_pCallback));
}

//TODO: Organize and improve key detection and execution!
void ManagerInput::OnKey(GLFWwindow* IN_rWindow, int IN_iKeyCode, int IN_iScanCode, int IN_iAction, int IN_iMods)
{
	for (map<EDeviceType, vector<SInputInfo>>::iterator::value_type &rIt : rKeyboardKeyList)
	{
		for(size_t i = 0; i < rIt.second.size(); i++)
		{
		    if (IN_iKeyCode == rIt.second[i].iInputKey)
            {
    			rIt.second[i].iCurrentInputState = glfwGetKey(IN_rWindow, rIt.second[i].iInputKey);
    			rIt.second[i].bIsInputConsumed = !(static_cast<EInputState>(rIt.second[i].iCurrentInputState) == EInputState::K_INPUT_STATE_PRESS);
			}
		}
	}
}

void ManagerInput::OnMousePos(GLFWwindow* IN_rWindow, double IN_dPosX, double IN_dPosY)
{
	rMouseMotionInputFrame.dXPos = IN_dPosX;
	rMouseMotionInputFrame.dYPos = IN_dPosY;

	rMouseMotionInputFrame.bIsInputConsumed = false;
}

void ManagerInput::OnMouseButton(GLFWwindow* IN_rWindow, int IN_iButton, int IN_iAction, int IN_iMods)
{
	rMouseInputFrame.eMouseKey = static_cast<EMouseKey>(IN_iButton);
	rMouseInputFrame.eInputState = static_cast<EInputState>(IN_iAction);
	rMouseInputFrame.iMods = static_cast<EMod>(IN_iMods);

	rMouseInputFrame.bIsInputConsumed = false;
}

void ManagerInput::OnScroll(GLFWwindow* IN_rWindow, double IN_dOffsetX, double IN_dOffsetY)
{
	rMouseScrollInputFrame.dScrollX = IN_dOffsetX;
	rMouseScrollInputFrame.dScrollY = IN_dOffsetY;

	rMouseScrollInputFrame.bIsInputConsumed = false;
}

void ManagerInput::ProcessInput()
{
	for(map<EDeviceType, vector<SInputInfo>>::iterator::value_type &rIt : rKeyboardKeyList)
	{
		switch(rIt.first)
		{
			case EDeviceType::K_DEVICE_TYPE_KEYBOARD:
				CallKeyInputList(rIt.second);
				break;

			case EDeviceType::K_DEVICE_TYPE_MOUSE:
				CallMousePosList(rIt.second);
				CallMouseButtonInputList(rIt.second);
				CallScrollInputList(rIt.second);
				break;

			//TODO: Handle gamepad input
			case EDeviceType::K_DEVICE_TYPE_GAMEPAD:
				break;

			//TODO: Handle Joystic input
			case EDeviceType::K_DEVICE_TYPE_JOYSTIC:
				break;

			//TODO: Error binding input device, Unknown device
			case EDeviceType::K_DEVICE_TYPE_UNKNOWN:
				rLog.WriteAndDisplay("failed to bind device input, unknown device detected. Aborting.");
				break;
		}
	}
}

void ManagerInput::CallKeyInputList(vector<SInputInfo> & IN_sInputInfo)
{
	uint32 iLoop = 0;

	while(iLoop < IN_sInputInfo.size())
	{
		if(!IN_sInputInfo[iLoop].bIsInputConsumed)
		{
			switch(static_cast<EInputState>(IN_sInputInfo[iLoop].iInputState))
			{
				case EInputState::K_INPUT_STATE_PRESS:
				case EInputState::K_INPUT_STATE_RELEASE:
				{
					if(static_cast<EInputState>(IN_sInputInfo[iLoop].iCurrentInputState) == static_cast<EInputState>(IN_sInputInfo[iLoop].iInputState))
					{
						IN_sInputInfo[iLoop].pCallback();
						IN_sInputInfo[iLoop].bIsInputConsumed = true;
					}
					break;
				}

				case EInputState::K_INPUT_STATE_HOLD:
				{
					if(static_cast<EInputState>(IN_sInputInfo[iLoop].iCurrentInputState) == EInputState::K_INPUT_STATE_PRESS)
						IN_sInputInfo[iLoop].pCallback();
					else if(static_cast<EInputState>(IN_sInputInfo[iLoop].iCurrentInputState) == EInputState::K_INPUT_STATE_RELEASE)
						IN_sInputInfo[iLoop].bIsInputConsumed = true;

					break;
				}

				default:
				{

					break;
				}
			}

		}

		++iLoop;
	}
}

void ManagerInput::CallMousePosList(vector<SInputInfo> const& IN_sInputInfo)
{
	if(!rMouseMotionInputFrame.bIsInputConsumed)
	{
		uint32 iLoop = 0;

		while(iLoop < IN_sInputInfo.size())
		{
			if(IN_sInputInfo[iLoop].pCallback != nullptr)
				IN_sInputInfo[iLoop].pCallback();

			++iLoop;
		}

		rMouseMotionInputFrame.bIsInputConsumed = true;
	}
}

void ManagerInput::CallMouseButtonInputList(vector<SInputInfo> const& IN_sInputInfo)
{
	if(!rMouseInputFrame.bIsInputConsumed)
	{
		uint32 iLoop = 0;

		while(iLoop < IN_sInputInfo.size())
		{
			if(static_cast<EMouseKey>(IN_sInputInfo[iLoop].iInputKey) == rMouseInputFrame.eMouseKey &&
			static_cast<EInputState>(IN_sInputInfo[iLoop].iInputState) == rMouseInputFrame.eInputState &&
			IN_sInputInfo[iLoop].iInputMod == static_cast<int32>(rMouseInputFrame.iMods) &&
			IN_sInputInfo[iLoop].pCallback != nullptr)
			{
				IN_sInputInfo[iLoop].pCallback();
			}

			++iLoop;
		}

		rMouseInputFrame.bIsInputConsumed = true;
	}
}

void ManagerInput::CallScrollInputList(vector<SInputInfo> const& IN_sInputInfo)
{
	if(!rMouseScrollInputFrame.bIsInputConsumed)
	{
		uint32 iLoop = 0;

		while(iLoop < IN_sInputInfo.size())
		{
			if(IN_sInputInfo[iLoop].pCallback != nullptr)
				IN_sInputInfo[iLoop].pCallback();

			++iLoop;
		}

		rMouseScrollInputFrame.bIsInputConsumed = true;
	}
}

ManagerInput::ManagerInput()
{
	rKeyboardKeyList.emplace(EDeviceType::K_DEVICE_TYPE_KEYBOARD, vector<SInputInfo>());
	rKeyboardKeyList.emplace(EDeviceType::K_DEVICE_TYPE_JOYSTIC, vector<SInputInfo>());
	rKeyboardKeyList.emplace(EDeviceType::K_DEVICE_TYPE_MOUSE, vector<SInputInfo>());
	rKeyboardKeyList.emplace(EDeviceType::K_DEVICE_TYPE_GAMEPAD, vector<SInputInfo>());

	if(pCurrentWindowInput != nullptr)
	{
		glfwSetKeyCallback(pCurrentWindowInput, ManagerInput::OnKey);
		glfwSetCursorPosCallback(pCurrentWindowInput, ManagerInput::OnMousePos);
		//glfwSetCursorEnterCallback(pCurrentWindowInput, ManagerInput::OnCursorEnter);
		glfwSetMouseButtonCallback(pCurrentWindowInput, ManagerInput::OnMouseButton);
		glfwSetScrollCallback(pCurrentWindowInput, ManagerInput::OnScroll);
	}
}
