// Copyright � 2008-2012 Pioneer Developers. See AUTHORS.txt for details
// Licensed under the terms of the GPL v3. See licenses/GPL-3.txt

// Include standard headers
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <string>
#include <cassert>

// GLew
#ifdef WIN32
#include "glew.h"
#else
#include "GL/glew.h"
#endif //WIN32

// Include GLFW
#include "GLFW/glfw3.h"

// Include GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/quaternion.hpp>

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "GLvbo.h"
#include "utils.h"
#include "shaderHelper.h"
#include "TerrainMesh.h"

#include "textfile.h"
#ifdef WIN32
#include <direct.h>
#endif //WIN32
#include <sstream>
#include <sys/stat.h>
#ifndef WIN32
#include <unistd.h>
#endif //WIN32

// Making this run in nVidia fixes everything, it's fucked on Intel UHD... suspect there's something wrong with the shaders in that case
#if MSVC
typedef unsigned long       DWORD;
extern "C" {
	// This is the quickest and easiest way to enable using the nVidia GPU on a Windows laptop with a dedicated nVidia GPU and Optimus tech.
	// enable optimus!
	// https://docs.nvidia.com/gameworks/content/technologies/desktop/optimus.htm
	__declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;

	// AMD have one too!!!
	// https://gpuopen.com/amdpowerxpressrequesthighperformance/
	__declspec(dllexport) DWORD AmdPowerXpressRequestHighPerformance = 0x00000001;
}
#endif

#define USE_POLAR_COORDS 0

#ifndef M_PI
#define M_PI   3.14159265358979323846264338327950288f
#endif //M_PI
#define DEGTORAD(angleInDegrees) ((angleInDegrees) * M_PI / 180.0f)
#define RADTODEG(angleInRadians) ((angleInRadians) * 180.0f / M_PI)

namespace NKeyboard {
	enum EKeyStates {
		eKeyUnset=0,
		eKeyPressed,
		eKeyHeld,
		eKeyReleased
	};
	#define NUM_KEYS 256
	EKeyStates g_keys[NUM_KEYS] = {eKeyUnset};
	EKeyStates g_keysPrev[NUM_KEYS] = {eKeyUnset};
	void UpdateKeyStates(GLFWwindow *window) {
		for( int k=0; k<NUM_KEYS; k++ ) 
		{
			g_keysPrev[k] = g_keys[k];
			g_keys[k] = (glfwGetKey(window, k)==GLFW_PRESS) ? eKeyPressed : eKeyReleased;
		}
	}
	EKeyStates GetKeyState( const uint8_t c )
	{
		switch(g_keys[c]) {
		case eKeyUnset:		return eKeyUnset;
		case eKeyPressed:	return g_keysPrev[c]==eKeyPressed ? eKeyHeld : eKeyPressed;
		case eKeyReleased:	return g_keysPrev[c]==eKeyReleased ? eKeyUnset : eKeyReleased;
		default: assert(false && "this shouldn't happen!"); break;
		}
		return eKeyUnset;
	}
};

static bool s_bShouldClose = false;
void WindowCloseFunc(GLFWwindow*)
{
	s_bShouldClose = true;
}

static int mouseW = 0;
void ScrollFunc(GLFWwindow *pWnd, double x, double y)
{
	mouseW = int(y) * 10;
}

struct TFPSCamera
{
	glm::vec3 pos;
	glm::quat qrot;
} fpsCamera;

glm::vec3 samplingPos;

void ShowImguiWindow()
{
	// Exceptionally add an extra assert here for people confused about initial Dear ImGui setup
	// Most functions would normally just assert/crash if the context is missing.
	IM_ASSERT(ImGui::GetCurrentContext() != NULL && "Missing Dear ImGui context. Refer to examples app!");
	
	bool* p_open = nullptr;
	ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar;
	//if (no_titlebar)        window_flags |= ImGuiWindowFlags_NoTitleBar;
	//if (no_scrollbar)       window_flags |= ImGuiWindowFlags_NoScrollbar;
	//if (!no_menu)           window_flags |= ImGuiWindowFlags_MenuBar;
	//if (no_move)            window_flags |= ImGuiWindowFlags_NoMove;
	//if (no_resize)          window_flags |= ImGuiWindowFlags_NoResize;
	//if (no_collapse)        window_flags |= ImGuiWindowFlags_NoCollapse;
	//if (no_nav)             window_flags |= ImGuiWindowFlags_NoNav;
	//if (no_background)      window_flags |= ImGuiWindowFlags_NoBackground;
	//if (no_bring_to_front)  window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;
	//if (unsaved_document)   window_flags |= ImGuiWindowFlags_UnsavedDocument;
	//if (no_close)           p_open = NULL; // Don't pass our bool* to Begin

	// Main body of the Demo window starts here.
	if (!ImGui::Begin("Menu", p_open, window_flags))
	{
		// Early out if the window is collapsed, as an optimization.
		ImGui::End();
		return;
	}

	// Basic info
	ImGuiContext& g = *ImGui::GetCurrentContext();
	ImGuiIO& io = g.IO;
	ImGui::Text("Dear ImGui %s", ImGui::GetVersion());
	ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
	//ImGui::Text("%d vertices, %d indices (%d triangles)", io.MetricsRenderVertices, io.MetricsRenderIndices, io.MetricsRenderIndices / 3);
	//ImGui::Text("%d visible windows, %d current allocations", io.MetricsRenderWindows, g.DebugAllocInfo.TotalAllocCount - g.DebugAllocInfo.TotalFreeCount);
	//SameLine(); if (SmallButton("GC")) { g.GcCompactAll = true; }

	ImGui::Separator();

	// Always end
	ImGui::End();
}

void HackyImguiWindow(TerrainMesh* _pSphere)
{
	// Exceptionally add an extra assert here for people confused about initial Dear ImGui setup
	// Most functions would normally just assert/crash if the context is missing.
	IM_ASSERT(ImGui::GetCurrentContext() != NULL && "Missing Dear ImGui context. Refer to examples app!");

	bool* p_open = nullptr;
	ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar;
	window_flags |= ImGuiWindowFlags_NoTitleBar;
	window_flags |= ImGuiWindowFlags_NoScrollbar;
	//window_flags |= ImGuiWindowFlags_MenuBar;
	window_flags |= ImGuiWindowFlags_NoMove;
	window_flags |= ImGuiWindowFlags_NoResize;
	window_flags |= ImGuiWindowFlags_NoCollapse;
	window_flags |= ImGuiWindowFlags_NoNav;
	window_flags |= ImGuiWindowFlags_NoBackground;
	window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;
	window_flags |= ImGuiWindowFlags_NoDecoration;
	window_flags |= ImGuiWindowFlags_NoInputs;
	window_flags |= ImGuiWindowFlags_NoSavedSettings;
	//if (unsaved_document)   window_flags |= ImGuiWindowFlags_UnsavedDocument;
	//if (no_close)           p_open = NULL; // Don't pass our bool* to Begin

	// Main body of the Demo window starts here.
	if (!ImGui::Begin("Menu", p_open, window_flags))
	{
		// Early out if the window is collapsed, as an optimization.
		ImGui::End();
		return;
	}

	// Basic info
	ImGuiContext& g = *ImGui::GetCurrentContext();
	ImGuiIO& io = g.IO;
	ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
	//SameLine(); if (SmallButton("GC")) { g.GcCompactAll = true; }

	ImGui::Text("fpsCamera pos (%.2f | %.2f | %.2f)", fpsCamera.pos.x, fpsCamera.pos.y, fpsCamera.pos.z);
	ImGui::Text("samplingPos   (%.2f | %.2f | %.2f)", samplingPos.x, samplingPos.y, samplingPos.z);

	ImGui::Text("Terrain Split Requests - %ld, Results - %ld", _pSphere->GetNumSplitRequestsPending(), _pSphere->GetNumSplitResultsPending());

	ImGui::Separator();

	ImGui::Text("Heightmap Program Index - %ld, \nName - %s", _pSphere->GetCurrentHeightmapProgIndex(), _pSphere->GetCurrentHeightmapGenName().c_str());

	// Always end
	ImGui::End();
}

void QuaternionRotate(glm::quat &toRot, const glm::vec3& axis, float angle)
{
	float angleRad = glm::radians(angle);
	auto axisNorm = glm::normalize(axis);

	float w = glm::cos(angleRad / 2.0f);
	float v = glm::sin(angleRad / 2.0f);
	glm::vec3 qv = axisNorm * v;

	glm::quat quaternion(w, qv);
	toRot = toRot * quaternion;
}

int main()
{
	// Initialise GLFW
	if( !glfwInit() )
	{
		fprintf( stderr, "Failed to initialize GLFW\n" );
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);
	
	GLFWmonitor *PrimaryMonitor = glfwGetPrimaryMonitor();

	const GLFWvidmode* mode = glfwGetVideoMode(PrimaryMonitor);
	const int screen_height = mode->height - (mode->height >> 2);
	const int screen_width = Clamp((double)(mode->width - (mode->width >> 2)), (double)screen_height, screen_height * 1.7777778);
	const int screen_x_offset = (mode->width - screen_width) >> 1;
	const int screen_y_offset = (mode->height - screen_height) >> 1;

	GLFWwindow *PrimaryWindow = glfwCreateWindow( screen_width, screen_height, "GLSLPlanet", NULL, NULL);

	// Open a window and create its OpenGL context
	if( !PrimaryWindow )
	{
		fprintf( stderr, "Failed to open GLFW window.\n" );
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(PrimaryWindow);
	glfwSwapInterval(1);
	glfwSetWindowCloseCallback(PrimaryWindow, WindowCloseFunc);

	int major, minor, rev;
	glfwGetVersion(&major, &minor, &rev);

	const char* pVerStr = (char*)glGetString(GL_VERSION);
	const char* pVenStr = (char*)glGetString(GL_VENDOR);
	const char* pRenStr = (char*)glGetString(GL_RENDERER);
	const char* pSLVStr = (char*)glGetString(GL_SHADING_LANGUAGE_VERSION);

	std::stringstream log;
	log << "--------------------------\n" << 
		"OpenGL details: \n -- VERSION: \"" << pVerStr << "\"\n -- VENDOR: \"" << pVenStr << "\"\n" <<
		" -- RENDERER: " << pRenStr << "\"\n -- SHADING LANGUAGE VERSION: " << pSLVStr << std::endl;
	log << "--------------------------\n" << 
		"GLFW details: \n -- VERSION: \"" << major << ", " << minor << ", " << rev << std::endl;

	//const GLboolean bInitOk = GLeeInit();
	//assert(bInitOk == GL_TRUE);

#ifdef WIN32
	_mkdir("./logs");
#else
	mkdir("./logs", S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
#endif

	glewExperimental = true;
	GLenum glew_err = glewInit();
#ifdef GLEW_ERROR_NO_GLX_DISPLAY
	if (glew_err == GLEW_ERROR_NO_GLX_DISPLAY && glfwGetPlatform() == GLFW_PLATFORM_WAYLAND) {
		log << "Ignoring GLEW_ERROR_NO_GLX_DISPLAY as the video backend does not support GLX." << std::endl;
		glew_err = GLEW_OK;
	}
#endif
	if (glew_err != GLEW_OK) {
		log << "GLEW initialisation failed: " << glewGetErrorString(glew_err) << std::endl;
		textFileWrite("./logs/opengl.log", log.str().c_str());
		assert(false);
	}
	textFileWrite("./logs/opengl.log", log.str().c_str());

	int MaxVertexTextureImageUnits;
	glGetIntegerv(GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS, &MaxVertexTextureImageUnits);
	int MaxCombinedTextureImageUnits;
	glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &MaxCombinedTextureImageUnits);

	glfwSetWindowTitle( PrimaryWindow, "Sphere" );

	glfwSetWindowPos( PrimaryWindow, screen_x_offset, screen_y_offset );

	// Ensure we can capture the escape key being pressed below
	glfwSetInputMode( PrimaryWindow, GLFW_STICKY_KEYS, GL_TRUE );
	glfwSetCursorPos( PrimaryWindow, screen_width/2, screen_height/2);
	

	// Set color and depth clear value
    glClearDepth(1.0f);
	// Dark blue background
	//glClearColor(0.0f, 0.05f, 0.1f, 0.0f);
	glClearColor(0.0f, 0.005f, 0.01f, 0.0f);
	//glClearColor(100/255.f, 149/255.f, 237/255.f, 0.0f);
	checkGLError();

	// Enable depth test
	glEnable(GL_DEPTH_TEST);
	// Accept fragment if it closer to the camera than the former one
	glDepthFunc(GL_LESS); 
	checkGLError();

	// Cull triangles which normal is not towards the camera
	glEnable(GL_CULL_FACE);
	//glCullFace(GL_FRONT);
	checkGLError();

	// a little aside, this calculates the radius(R) of a torus
	// the generates 1g for a given rpm.
	// the numbers get very big very quickly :(
	/*double rpm = 1.0;
	double cal = ((PI*rpm)/30.0);
	double g = 9.81;
	double R = g / (cal*cal);*/

	TerrainMesh *pSphere = new TerrainMesh();
	checkGLError();

	////////////////////////////////////////////////////////////////

	fpsCamera.pos = glm::vec3(0.f, 0.f, -37.5f); // Camera is here

	////////////////////////////////////////////////////////////////

    int		screenWide = screen_width;
	int		screenHigh = screen_height;
	float	screenWidef = float(screen_width);
	float	screenHighf = float(screen_height);
	float	aspect = screenWidef / screenHighf;

	double xprev=0, yprev=0;
	float theta=0.0f, phi=0.0f;
#ifdef _DEBUG
	float cube_theta=0.0f, cube_phi=0.0f;
#endif
	float sample_pt_theta=0.0f, sample_pt_phi=0.0f;

	float zoomDist = -15.0f;
	const float geoSphereRadius = 25.0f;

	bool bUseWireframe = false;
	bool bShowDemo = false;
	bool bShowMenu = false;
	bool bUseSamplerPos = false;

	glfwSetScrollCallback(PrimaryWindow, ScrollFunc);

	// Setup Dear ImGui context
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

	// Setup Platform/Renderer backends
	ImGui_ImplGlfw_InitForOpenGL(PrimaryWindow, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
	ImGui_ImplOpenGL3_Init();

	float movementSpeed = 0.1;
	float rotationSpeed = 0.1;
	float rollSpeed = 1.f;

	double prevTime = glfwGetTime();
	char windowTitle[256] = { 0 };
	constexpr size_t NUM_SMOOTH_DT_SAMPLES = 128;
	double smoothDeltaTimeBuffer[NUM_SMOOTH_DT_SAMPLES] = { 0.0 };
	size_t smoothDTIter = 0;
	do {
		double currTime = glfwGetTime();
		double deltaTime = (currTime - prevTime);
		prevTime = currTime;
		if (deltaTime <= 0.0004) {
			#ifdef WIN32
			_sleep(0);
			#else
			sleep(0);
			#endif
		}

		////////////////////////////////////////////////////////////////
		// sanity check
		if (!pSphere)
			continue;
		
		smoothDeltaTimeBuffer[smoothDTIter] = deltaTime;
		++smoothDTIter;
		smoothDTIter = smoothDTIter % NUM_SMOOTH_DT_SAMPLES;
		double smoothedDeltaTime = 0.0;
		for (size_t i = 0; i < NUM_SMOOTH_DT_SAMPLES; i++)
		{
			smoothedDeltaTime += smoothDeltaTimeBuffer[i];
		}
		smoothedDeltaTime /= (double)NUM_SMOOTH_DT_SAMPLES;
		snprintf(windowTitle, 256, "Sphere - %.2lf(ms), fps - ~%.2lf", smoothedDeltaTime * 1000.0, 1000.0 / (smoothedDeltaTime * 1000.0));
		glfwSetWindowTitle(PrimaryWindow, windowTitle);

		////////////////////////////////////////////////////////////////
		// handle resizing the screen/window
		glfwGetWindowSize(PrimaryWindow, &screenWide, &screenHigh);
		screenWidef = float(screenWide);
		screenHighf = float(screenHigh);
		aspect = screenWidef / screenHighf;

		// Start the Dear ImGui frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		if (bShowDemo) ImGui::ShowDemoWindow(); // Show demo window! :)
		if (bShowMenu) ShowImguiWindow();
		HackyImguiWindow(pSphere);

		////////////////////////////////////////////////////////////////
		// update the key input
		if (NKeyboard::GetKeyState(GLFW_KEY_T) == NKeyboard::eKeyPressed) {
			bUseWireframe = !bUseWireframe;
		}

		//if (NKeyboard::GetKeyState(GLFW_KEY_R) == NKeyboard::eKeyPressed) {
		//	bShowDemo = !bShowDemo;
		//}
		if (NKeyboard::GetKeyState(GLFW_KEY_I) == NKeyboard::eKeyPressed) {
			bShowMenu = !bShowMenu;
		}

		if (NKeyboard::GetKeyState(GLFW_KEY_C) == NKeyboard::eKeyPressed) {
			bUseSamplerPos = !bUseSamplerPos;
		}

		if (NKeyboard::GetKeyState(GLFW_KEY_X) == NKeyboard::eKeyPressed) {
			size_t currIdx = pSphere->GetCurrentHeightmapProgIndex();
			++currIdx;
			currIdx = currIdx % (pSphere->GetNumberOfHeightmapGenerators()-1);
			pSphere->Reset(currIdx);
		}
		

		////////////////////////////////////////////////////////////////
		// update the user mouse input
		if (!bShowDemo && !bShowMenu)
		{
			{
				zoomDist += float(mouseW) * 0.1f;
				zoomDist = Clamp<float>(zoomDist, -100.0f, 0.0f);
				mouseW = 0;
			}
			
			{
				double x, y;
				glfwGetCursorPos(PrimaryWindow, &x, &y);
				const double xDiff = (x - xprev);
				const double yDiff = (y - yprev);
				xprev = x;
				yprev = y;
				static const float phi_limit = 80.0f;
				if (GLFW_PRESS == glfwGetMouseButton(PrimaryWindow, GLFW_MOUSE_BUTTON_LEFT)) {
					theta = float(xDiff) * rotationSpeed;
					phi = float(yDiff) * rotationSpeed;

					glm::vec3 left = glm::vec3(1.f, 0.f, 0.f) * fpsCamera.qrot;
					glm::vec3 up = glm::vec3(0.f, 1.f, 0.f) * fpsCamera.qrot;
					QuaternionRotate(fpsCamera.qrot, glm::normalize(up), theta);
					QuaternionRotate(fpsCamera.qrot, glm::normalize(left), phi);
					glfwSetInputMode(PrimaryWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
				}
				else if (GLFW_PRESS == glfwGetMouseButton(PrimaryWindow, GLFW_MOUSE_BUTTON_RIGHT)) {
					// rotate/move the samplingPos
					sample_pt_theta -= float(xDiff) * 0.2f;
					sample_pt_phi += float(yDiff) * 0.2f;
					sample_pt_phi = Clamp<float>(sample_pt_phi, -phi_limit, phi_limit);
					glfwSetInputMode(PrimaryWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
				}
				else if (GLFW_PRESS == glfwGetMouseButton(PrimaryWindow, GLFW_MOUSE_BUTTON_MIDDLE)) {
					// rotate/move the samplingPos
					sample_pt_theta -= float(xDiff) * 0.2f;
					sample_pt_phi += float(yDiff) * 0.2f;
					sample_pt_phi = Clamp<float>(sample_pt_phi, -phi_limit, phi_limit);
					glfwSetInputMode(PrimaryWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
				}
				else
				{
					glfwSetInputMode(PrimaryWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
				}
			}
		}

		////////////////////////////////////////////////////////////////
		// Compute the MVP matrix from keyboard and mouse input
		// Projection matrix : 45� Field of View, 4:3 ratio, display range : 0.1 unit <-> 1000 units
		glm::mat4 ProjectionMatrix = glm::perspective(45.0f, aspect, 0.1f, 1000.f);
		
#if USE_POLAR_COORDS
		// Polar Camera matrix
		glm::mat4 ViewMatrix;
		ViewMatrix = glm::translate(ViewMatrix, glm::vec3(0.f, 0.f, (-geoSphereRadius) + zoomDist));
		ViewMatrix = glm::rotate(ViewMatrix, glm::radians(phi), glm::vec3(1.f, 0.f, 0.f));
		ViewMatrix = glm::rotate(ViewMatrix, glm::radians(theta), glm::vec3(0.f, 1.f, 0.f));
#else
		// fps camera stuff

		glm::vec3 left = glm::normalize(glm::vec3(1.f, 0.f, 0.f) * fpsCamera.qrot);
		glm::vec3 up = glm::normalize(glm::vec3(0.f, 1.f, 0.f) * fpsCamera.qrot);
		glm::vec3 forward = glm::normalize(glm::vec3(0.f, 0.f, 1.f) * fpsCamera.qrot);

		if (NKeyboard::GetKeyState(GLFW_KEY_W) == NKeyboard::eKeyHeld)
			fpsCamera.pos += (forward * movementSpeed);
		if (NKeyboard::GetKeyState(GLFW_KEY_A) == NKeyboard::eKeyHeld)
			fpsCamera.pos += (left * movementSpeed);
		if (NKeyboard::GetKeyState(GLFW_KEY_S) == NKeyboard::eKeyHeld)
			fpsCamera.pos -= (forward * movementSpeed);
		if (NKeyboard::GetKeyState(GLFW_KEY_D) == NKeyboard::eKeyHeld)
			fpsCamera.pos -= (left * movementSpeed);
		if (NKeyboard::GetKeyState(GLFW_KEY_F) == NKeyboard::eKeyHeld)
			fpsCamera.pos -= (up * movementSpeed);
		if (NKeyboard::GetKeyState(GLFW_KEY_R) == NKeyboard::eKeyHeld)
			fpsCamera.pos += (up * movementSpeed);
		
		if (NKeyboard::GetKeyState(GLFW_KEY_Q) == NKeyboard::eKeyHeld) {
			glm::vec3 forward = glm::vec3(0.f, 0.f, 1.f) * fpsCamera.qrot;
			QuaternionRotate(fpsCamera.qrot, glm::normalize(forward), rollSpeed);
		}
		else if (NKeyboard::GetKeyState(GLFW_KEY_E) == NKeyboard::eKeyHeld) {
			glm::vec3 forward = glm::vec3(0.f, 0.f, 1.f) * fpsCamera.qrot;
			QuaternionRotate(fpsCamera.qrot, glm::normalize(forward), -rollSpeed);
		}
		
		const glm::vec3 tar = fpsCamera.pos + forward;
		const glm::mat4 ViewMatrix =	glm::lookAt(
											fpsCamera.pos,	// Camera is here
											tar,			// and looks here : at the same position, plus "direction"
											up			// Head is up (set to 0,-1,0 to look upside-down)
										);
#endif
		glm::mat4 ModelMatrix	= glm::mat4(1.0);
		glm::mat4 MVP			= ProjectionMatrix * ViewMatrix * ModelMatrix;

		////////////////////////////////////////////////////////////////
		// update, and possibly render the terrain for the sphere
		if (bUseSamplerPos)
		{
			glm::mat4 samplePtMat;
			samplePtMat = glm::rotate(samplePtMat, glm::radians(sample_pt_phi), glm::vec3(0.f, 0.f, 1.f));
			samplePtMat = glm::rotate(samplePtMat, glm::radians(sample_pt_theta), glm::vec3(0.f, 1.f, 0.f));
			const glm::vec4 surfaceOrigin(1.0f, 0.0f, 0.0f, 1.0f);
			samplingPos = glm::vec3(surfaceOrigin * samplePtMat);
			pSphere->Update(samplingPos);
		}
		else
		{
			pSphere->Update(glm::normalize(fpsCamera.pos));
		}

		////////////////////////////////////////////////////////////////
		// Render the main scene
		glViewport(0, 0, screenWide, screenHigh);
		checkGLError();

		// Clear the screen
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		checkGLError();
		
		////////////////////////////////////////////////////////////////
		// render the bloody sphere here
		if(bUseWireframe) {
			glDisable(GL_CULL_FACE);
			glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );
			pSphere->Render(ViewMatrix,ModelMatrix,MVP);
			glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
			glEnable(GL_CULL_FACE);
		}
		else {
			pSphere->Render(ViewMatrix, ModelMatrix, MVP);
		}

		glUseProgram(0);
		checkGLError();

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		// Swap buffers
		glfwSwapBuffers(PrimaryWindow);
		
		checkGLError();
        glfwPollEvents();

		NKeyboard::UpdateKeyStates(PrimaryWindow);

	} // Check if the ESC key was pressed or the window was closed
	while( glfwGetKey( PrimaryWindow, GLFW_KEY_ESCAPE ) != GLFW_PRESS && (false == s_bShouldClose) );

	checkGLError();
	if(pSphere) {
		delete pSphere;
		pSphere = nullptr;
	}
	checkGLError();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	// Close OpenGL window and terminate GLFW
	glfwTerminate();

	return 0;
}




