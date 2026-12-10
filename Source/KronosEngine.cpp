#include "KronosEngine.h"
#include "GLFW/glfw3.h"
#include <string>

constexpr int32 I_CANVAS_WIDTH = 1024;
constexpr int32 I_CANVAS_HEIGHT = static_cast<int32>(static_cast<float>(I_CANVAS_WIDTH) * 9.f / 16.f);

float fMouseLastX = I_CANVAS_WIDTH * 0.5f, fMouseLastY = I_CANVAS_HEIGHT * 0.5f;

Camera rMainCamera(
	vec3(0.f, 0.f, 10.f),
	vec3(0.f, 0.f, 1.f),
	vec3(0.f, 1.f, 0.f),
	45.f,
	(16.f / 9.f),
	10.f,
	0.1f,
	100.f);

float fDeltaTime = 0.f, fLastFrame = 0.f;

Log rGlobalLog("Log");

static int iIndex = 0;

const char* ctest[] = {
	"test1",
	"test2",
	"Test3",
	"Test4",
	"Test5",
	"Test6",
	"Test7",
	"Test8",
	"Test9"};

bool bIsFirstMouse = true;

void GLFWErrorHandler(int IN_iErr, char const* IN_cDescription)
{
    rGlobalLog.WriteAndDisplay("GLFW Internal Error["+ std::to_string(IN_iErr) + "]: " + string(IN_cDescription));
}

GLvoid DepthView() noexcept
{
	glEnable(GL_DEPTH_TEST);

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

GLvoid SolidView()
{
	glEnable(GL_DEPTH_TEST);

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	Shader rSolidColor("Resource/Shader/Solid.vs", "Resource/Shader/Solid.fs");
}

GLvoid MaterialView() noexcept
{
	glEnable(GL_DEPTH_TEST);

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

GLvoid CanvasRenderLoop()
{
    const float fCurrentFrame = static_cast<float>(glfwGetTime());

    if (fCurrentFrame == 0)
        rGlobalLog.WriteAndDisplay("Failed to get program lifetime clock, is GLFW initialized correctly?");
    else
    {

        fDeltaTime = fCurrentFrame - fLastFrame;
	    fLastFrame = fCurrentFrame;

        rMainCamera.Update();
    }
}

void GUIMainMenu(Canvas* IN_pCanvas)
{

	if(ImGui::BeginMainMenuBar())
	{
		if(ImGui::BeginMenu("File"))
		{
			ImGui::MenuItem("Save");
			ImGui::Separator();
			ImGui::MenuItem("Save As");

			ImGui::EndMenu();
		}

		if(ImGui::BeginMenu("Edit"))
		{
			ImGui::MenuItem("Preferences");
			ImGui::Separator();
			ImGui::MenuItem("Settings");

			ImGui::EndMenu();
		}

		if(ImGui::BeginMenu("Help"))
		{
			ImGui::MenuItem("About");
			ImGui::Separator();
			ImGui::MenuItem("Docs");

			ImGui::EndMenu();
		}

		ImGui::EndMainMenuBar();
	}
}

void GUICreatorTab(Canvas* IN_pCanvas)
{
	bool bIsMainCanvasVisible = true;

	//Creator Tab
	if(ImGui::Begin("Creator Tab",
	&bIsMainCanvasVisible,
	ImGuiWindowFlags_NoCollapse |
	ImGuiWindowFlags_NoResize |
	ImGuiWindowFlags_NoDecoration |
	ImGuiWindowFlags_NoMove |
	ImGuiWindowFlags_NoBringToFrontOnFocus))
	{

		ImGui::SetWindowPos(
			ImVec2(
				0.f,
				0.f));

		ImGui::SetWindowSize(
			ImVec2(
				static_cast<float>(IN_pCanvas->GetWidth()) * 0.166f,
				static_cast<float>(IN_pCanvas->GetHeight()) * 0.667f));

		ImGui::Text("Creator TAB");

		ImGui::End();
	}
}

void GUIOutlineTab(Canvas* IN_pCanvas)
{

	bool bIsMainCanvasVisible = true;

	//Outliner Tab
	if(ImGui::Begin("Outliner",
	&bIsMainCanvasVisible,
	ImGuiWindowFlags_NoCollapse |
	ImGuiWindowFlags_NoResize |
	ImGuiWindowFlags_NoDecoration |
	ImGuiWindowFlags_NoMove |
	ImGuiWindowFlags_NoBringToFrontOnFocus))
	{
		ImGui::SetWindowPos(
			ImVec2(
				static_cast<float>(IN_pCanvas->GetWidth()) - static_cast<float>(IN_pCanvas->GetWidth()) * 0.166f,
				0.f));

		ImGui::SetWindowSize(
			ImVec2(
			static_cast<float>(IN_pCanvas->GetWidth()) * 0.166f,
			static_cast<float>(IN_pCanvas->GetHeight()) * 0.667f));

		if(ImGui::BeginTabBar("OutlineTab"))
		{
			if(ImGui::TabItemButton("Outline")){}
			if(ImGui::TabItemButton("Propertys")){}

			ImGui::EndTabBar();
		}


		if(ImGui::BeginListBox(
			"OutlineList",
			ImVec2(
				static_cast<float>(IN_pCanvas->GetWidth()) * 0.166f,
				static_cast<float>(IN_pCanvas->GetHeight()) * 0.667f)))
		{

			bool bIsSelected = false;

			for (int n = 0; n < IM_ARRAYSIZE(ctest); n++)
			{
				bIsSelected = (iIndex == n);

				if (ImGui::Selectable(ctest[n], bIsSelected))
					iIndex = n;

				// Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
				if (bIsSelected)
					ImGui::SetItemDefaultFocus();
			}
			ImGui::EndListBox();
		}

		ImGui::End();
	}
}

void GUIAssetTab(Canvas* IN_pCanvas)
{

	bool bIsMainCanvasVisible = true;

	//Asset Browser Tab
	if(ImGui::Begin("Asset Browser Tab",
	&bIsMainCanvasVisible,
	ImGuiWindowFlags_NoCollapse |
	ImGuiWindowFlags_NoResize |
	ImGuiWindowFlags_NoDecoration |
	ImGuiWindowFlags_NoMove |
	ImGuiWindowFlags_NoBringToFrontOnFocus))
	{
		ImGui::SetWindowPos(
			ImVec2(
				0.f,
				static_cast<float>(IN_pCanvas->GetHeight()) * 0.667f));

		ImGui::SetWindowSize(
			ImVec2(
			static_cast<float>(IN_pCanvas->GetWidth()),
			static_cast<float>(IN_pCanvas->GetHeight()) * 0.333f));

		ImGui::Text("Asset TAB");

		ImGui::End();
	}
}

bool GUISetupStyle(Canvas* IN_pCanvas)
{
	ImGuiStyle& rStyle = ImGui::GetStyle();

	rStyle.WindowPadding = ImVec2(0.f,0.f);
	rStyle.DisplayWindowPadding = ImVec2(0.f,0.f);
	rStyle.WindowBorderSize = 1.f;

	rStyle.Colors[ImGuiCol_WindowBg] = ImVec4(0.1f,0.1f,0.1f,1.f);
	rStyle.Colors[ImGuiCol_ChildBg] = ImVec4(0.1f,0.1f,0.1f,1.f);
	rStyle.Colors[ImGuiCol_Button] = ImVec4(0.3f,0.15f,0.f,1.f);
	rStyle.Colors[ImGuiCol_FrameBg] = ImVec4(0.15f,0.15f,0.15f,1.f);
	rStyle.Colors[ImGuiCol_Tab] = ImVec4(0.6f,0.3f,0.f,1.f);
	rStyle.Colors[ImGuiCol_TabHovered] = ImVec4(0.8f,0.4f,0.f,1.f);
	rStyle.Colors[ImGuiCol_TabActive] = ImVec4(0.8f,0.4f,0.f,1.f);

	return true;
}


void SetupRenderer(Renderer* IN_pRenderer)
{
	IN_pRenderer->EnableMode(EEnableMode::K_ENABLE_MODE_DEPTH_TEST, true);
	IN_pRenderer->EnableMode(EEnableMode::K_ENABLE_MODE_STENCIL_TEST, true);
	IN_pRenderer->EnableMode(EEnableMode::K_ENABLE_MODE_CULL_FACE, true);
	IN_pRenderer->EnableMode(EEnableMode::K_ENABLE_MODE_PROGRAM_POINT_SIZE, true);

	glPointSize(10);

	IN_pRenderer->SetCullFace(ECullFace::K_CULL_BACK);

	IN_pRenderer->EnableDepthMask(true);
	IN_pRenderer->SetDepthFunc(EFunc::K_FUNC_LESS);

	IN_pRenderer->SetStencilMask(0xFF);
	IN_pRenderer->SetStencilFunc(EFunc::K_FUNC_GEQUAL, 1, 0xFF);

	IN_pRenderer->SetStencilOp(EStencilOp::K_STENCIL_KEEP);

	IN_pRenderer->SetPolygonMode(ECullFace::K_CULL_FRONT_AND_BACK, EPolygonMode::K_POLY_MODE_FILL);

	IN_pRenderer->SetClearColor(.2f * 0.3f, .4f * 0.3f, .3f * 0.3f, 1.f);

	IN_pRenderer->SetClearBuffer(
		EClearBuffer::K_CLEAR_BUFFER_COLOR_BIT |
		EClearBuffer::K_CLEAR_BUFFER_DEPTH_BIT |
		EClearBuffer::K_CLEAR_BUFFER_STENCIL_BIT);

}

void OnMouseScroll()
{
	SMouseScrollInputFrame rMouseScrollInput = ManagerInput::GetInstance()->GetMouseScrollInputFrame();

	ImGui_ImplGlfw_ScrollCallback(
		ManagerInput::GetCurrentWindow(),
		rMouseScrollInput.dScrollX,
		rMouseScrollInput.dScrollY);

	rMainCamera.SetFOV(rMainCamera.GetFOV() - static_cast<float>(rMouseScrollInput.dScrollY) * fDeltaTime);

	if (rMainCamera.GetFOV() < 1.0f)
		rMainCamera.SetFOV(1.0f);
	else if (rMainCamera.GetFOV() > 45.0f)
		rMainCamera.SetFOV(45.0f);
}

void OnMouseMove()
{
	SMouseMotionInputFrame rMouseMotion = ManagerInput::GetInstance()->GetMouseMotionInputFrame();

	ImGui_ImplGlfw_CursorPosCallback(
		ManagerInput::GetCurrentWindow(),
		rMouseMotion.dXPos,
		rMouseMotion.dYPos);

	const float XPos = static_cast<float>(rMouseMotion.dXPos);
	const float YPos = static_cast<float>(rMouseMotion.dYPos);

	if (bIsFirstMouse)
	{
		fMouseLastX = XPos;
		fMouseLastY = YPos;
		bIsFirstMouse = false;
	}

	const float XOffset = (XPos - fMouseLastX) * 4.0f * fDeltaTime;
	const float YOffset = (fMouseLastY - YPos) * 4.0f * fDeltaTime;

	fMouseLastX = XPos;
	fMouseLastY = YPos;

	rMainCamera.AddYaw(XOffset);
	rMainCamera.AddPitch(YOffset);
}

void MoveCameraForwards() {	rMainCamera.TravelForwards(1.0f * fDeltaTime); }
void MoveCameraBackwards() { rMainCamera.TravelForwards(-1.0f * fDeltaTime); }
void MoveCameraLeftwards() { rMainCamera.TravelSideways(-1.0f * fDeltaTime); }
void MoveCameraRightwards() { rMainCamera.TravelSideways(1.0f * fDeltaTime); }

int main(int argc, char **argv)
{

	try
	{

	    glfwSetErrorCallback(GLFWErrorHandler);

		App *rKronosApp = new App(argc, argv);


		Canvas* rMainCanvas = new Canvas(I_CANVAS_WIDTH, I_CANVAS_HEIGHT, "Kronos Engine");

		if (rKronosApp->Init(rMainCanvas))
		{
			rGlobalLog.WriteAndDisplay("OpenGL Driver version: " + rKronosApp->GetOpenglVersion());
			rGlobalLog.WriteAndDisplay("OpenGL Loaded version: " + rKronosApp->GetGladVersion());
			rGlobalLog.WriteAndDisplay("GLFW version: " + rKronosApp->GetGLFWVersion());
			rGlobalLog.WriteAndDisplay("Assimp version: " + rKronosApp->GetAssimpVersion());
			rGlobalLog.WriteAndDisplay("GLM Version: " + rKronosApp->GetGLMVersion());
			rGlobalLog.WriteAndDisplay("Imgui version: " + rKronosApp->GetImguiVersion());

			rMainCamera.SetMinRotation(vec3(-360.0f, -89.0f, -360.0f));
			rMainCamera.SetMaxRotation(vec3(360.0f, 89.0f, 360.0f));

			GUISetupStyle(rMainCanvas);

			GLint iNRAttributes;
			glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &iNRAttributes);

			rGlobalLog.WriteAndDisplay("Maximum nr if vertex attributes supported: " + to_string(iNRAttributes));


			Renderer* pViewportRenderer = new Renderer();

			Shader rShaderLight("Resource/Shader/Light.vs", "Resource/Shader/Light.fs");
			Shader rShaderCubeLight("Resource/Shader/LightColorCube.vs", "Resource/Shader/LightColorCube.fs");
			Shader rShaderStencil("Resource/Shader/Stencil.vs", "Resource/Shader/Stencil.fs");
			Shader rSolid("Resource/Shader/Solid.vs", "Resource/Shader/Solid.fs");


			SetupRenderer(pViewportRenderer);

			glfwSwapInterval(1);

			rMainCamera.SetYaw(-89.0f);

			mat4 View = rMainCamera.GetView();
			mat4 Projection = rMainCamera.GetProjection();
			vec3 CameraPosition = -rMainCamera.GetLocation();

			glReleaseShaderCompiler();

			GizmoTransform Gizmo = GizmoTransform();

			Gizmo.GenGizmo();

			ManagerInput::GetInstance()->SetCurrentWindow(rMainCanvas->GetWindow());

			ManagerInput::GetInstance()->BindInput(
				"MoveForwards",
				EInputKey::K_INPUT_KEY_W,
				EInputState::K_INPUT_STATE_HOLD,
				&MoveCameraForwards);

			ManagerInput::GetInstance()->BindInput(
				"MoveBackwords",
				EInputKey::K_INPUT_KEY_S,
				EInputState::K_INPUT_STATE_HOLD,
				&MoveCameraBackwards);

			ManagerInput::GetInstance()->BindInput(
				"MoveLeftwards",
				EInputKey::K_INPUT_KEY_A,
				EInputState::K_INPUT_STATE_HOLD,
				&MoveCameraLeftwards);

			ManagerInput::GetInstance()->BindInput(
				"MoveRightwords",
				EInputKey::K_INPUT_KEY_D,
				EInputState::K_INPUT_STATE_HOLD,
				&MoveCameraRightwards);

			ManagerInput::GetInstance()->BindInput(
				"MouseMovement",
				EDeviceType::K_DEVICE_TYPE_MOUSE,
				&OnMouseMove);

			ManagerInput::GetInstance()->BindInput(
				"MouseScroll",
				EDeviceType::K_DEVICE_TYPE_MOUSE,
				&OnMouseScroll);

			//Main loop
			while (!glfwWindowShouldClose(rMainCanvas->GetWindow()))
			{
				CanvasRenderLoop();

				ImGui_ImplOpenGL3_NewFrame();
				ImGui_ImplGlfw_NewFrame();
				ImGui::NewFrame();

				GUIMainMenu(rMainCanvas);
				GUICreatorTab(rMainCanvas);
				GUIOutlineTab(rMainCanvas);
				GUIAssetTab(rMainCanvas);

				View = rMainCamera.GetView();
				Projection = rMainCamera.GetProjection();

				CameraPosition = -rMainCamera.GetLocation();

				rShaderCubeLight.Use();
				rShaderCubeLight.SetVec3("ObjectColor", 1.0f, 0.5f, 0.31f);
				rShaderCubeLight.SetVec3("LightColor", 1.0f, 1.0f, 1.0f);
				rShaderCubeLight.SetVec3("LightPos", 1.f, -2.0f, 1.f);
				rShaderCubeLight.SetVec3("ViewPos", CameraPosition);
				rShaderCubeLight.SetVec3("ObjectPos", 0.f, 0.f, 0.f);

				rShaderCubeLight.SetMat4("View", View);
				rShaderCubeLight.SetMat4("Projection", Projection);
				rShaderCubeLight.SetMat4("Model", Gizmo.GetTransformMatrix());

				rSolid.Use();
				rSolid.SetMat4("View", View);
				rSolid.SetMat4("Projection", Projection);
				rSolid.SetMat4("Model", Gizmo.GetTransformMatrix());

				Gizmo.Draw(rSolid);

				ImGui::Render();
				ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

				glfwSwapBuffers(rMainCanvas->GetWindow());
				pViewportRenderer->Clear();
				ManagerInput::GetInstance()->ProcessInput();
				glfwPollEvents();
			}

			delete pViewportRenderer;
		}
		else
			return -1;

		delete rMainCanvas;
		delete rKronosApp;

	} catch (exception &e)
	{
		cerr << e.what() << "\n";
	}

	return 0;
}
