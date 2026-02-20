//Header files
#include<windows.h> 
#include<stdio.h> //for file input output (fileI/O) functions
#include<stdlib.h>//for exit()

//Vulkan-related header files
#define VK_USE_PLATFORM_WIN32_KHR

#include<vulkan/vulkan.h>

//GLM-related macros and header files
#define GLM_FORECE_RADIANS
#define GLM_FORCE_DEPTH_0_TO_1 // clip the values in depth between 0 and 1
#include "glm/glm.hpp" //hpp : header file specific for cpp
#include "glm/gtc/matrix_transform.hpp"//gtc: glm's texture-compression related directory -> GLM Texture Compression.

#include "VK.h" //created by me
#include "Teapot.h"

//for texture
#define STB_IMAGE_IMPLEMENTATION 
#include "stb_image.h" 

//Vulkan-related libraries
#pragma comment(lib,  "vulkan-1.lib")

#define WIN_WIDTH 800
#define WIN_HEIGHT 600


//Global Function Declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

//Global Variable declarations
HWND ghwnd = NULL;//g = global
BOOL gbActiveWindow = FALSE;
BOOL gbFullScreen = FALSE;
BOOL gbWindowMinimized = FALSE;
BOOL gbEscapeKeyIsPressed = FALSE;

DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

char gszLogFileName[] = "Log.txt";
FILE *gpFile = NULL;

const char* gpszAppName = "ARTR";

//==============================Vulkan-related Global variables
//---Instance-Extension Related variables
uint32_t enabledInstanceExtensionCount = 0;
const char* enabledInstanceExtensionNames_array[3];//VK_KHR_SURFACE_EXTENSION_NAME, and VK_KHR_WIN32_SURFACE_EXTENSION_NAME, VK_EXT_DEBUG_REPORT_EXTENTION_NAME

//---Instance-Related variables
VkInstance vkInstance = VK_NULL_HANDLE;

//---Vulkan Presentation Surface  Object
VkSurfaceKHR vkSurfaceKHR = VK_NULL_HANDLE;

//--- Vulkan physical device related
VkPhysicalDevice vkPhysicalDevice_selected = VK_NULL_HANDLE;
uint32_t graphicsQueueFamilyIndex_selected = UINT32_MAX;
VkPhysicalDeviceMemoryProperties vkPhysicalDeviceMemoryProperties;

//--- PrintVkInfo related.
uint32_t physicalDeviceCount = 0;
VkPhysicalDevice* vkPhysicalDevice_array = NULL;

//--- Device-Extension Related Variables
uint32_t enabledDeviceExtensionCount = 0;
const char* enabledDeviceExtensionNames_array[1];//VK_KHR_SWAPCHAIN_EXTENSION_NAME

//--- Vulkan Device
VkDevice vkDevice = VK_NULL_HANDLE;

//--- Device queue
VkQueue vkQueue = VK_NULL_HANDLE;

//--- Color format and color space
VkFormat vkFormat_color = VK_FORMAT_UNDEFINED;
VkColorSpaceKHR vkColorSpaceKHR = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;

//--- Presentation mode
VkPresentModeKHR vkPresentModeKHR = VK_PRESENT_MODE_FIFO_KHR;

//--- Swapchain related
int winWidth = WIN_WIDTH;
int winHeight = WIN_HEIGHT;
VkSwapchainKHR vkSwapchainKHR = VK_NULL_HANDLE;
VkExtent2D vkExtent2D_swapchain;

//--- ******************** --- For Color Images
//--- Swapchain Image and ImageView related
uint32_t swapchainImageCount = UINT32_MAX;
VkImage* swapchainImage_array = NULL;
VkImageView* swapchainImageView_array = NULL;

//--- ******************** --- For Depth Image
VkImage vkImage_depth = VK_NULL_HANDLE;
VkDeviceMemory vkDeviceMemory_depth = VK_NULL_HANDLE;
VkImageView vkImageView_depth = VK_NULL_HANDLE;
VkFormat vkFormat_depth = VK_FORMAT_UNDEFINED;

//--- Command Pool
VkCommandPool vkCommandPool = VK_NULL_HANDLE;

//---Command Buffers
VkCommandBuffer* vkCommandBuffer_array = NULL;

//--- RenderPass
VkRenderPass vkRenderPass = VK_NULL_HANDLE;

//--- Framebuffer
VkFramebuffer* vkFramebuffer_array = NULL;

//--- FencesAndSemaphores
VkSemaphore vkSemaphore_backBuffer = VK_NULL_HANDLE;
VkSemaphore vkSemaphore_renderComplete = VK_NULL_HANDLE;
VkFence* vkFence_array = NULL;

//--- Clear colors
VkClearColorValue vkClearColorValue;
VkClearDepthStencilValue vkClearDepthStencilValue;//For Depth

//--- Render
BOOL bInitialized = FALSE;
uint32_t currentImageIndex = UINT32_MAX;

//--- Validation
BOOL bValidation = TRUE;
uint32_t enabledValidationLayerCount = 0;
const char* enabledValidationLayerNames_array[1];//For VK_LAYER_KHRONOS_validation
VkDebugReportCallbackEXT vkDebugReportCallbackEXT = VK_NULL_HANDLE;
PFN_vkDestroyDebugReportCallbackEXT vkDestroyDebugReportCallbackEXT_fnptr = NULL;

//--- vertexBuffer related
typedef struct
{
	VkBuffer vkBuffer;
	VkDeviceMemory vkDeviceMemory;
}VertexData;

//-Position
VertexData vertexData_position;
VertexData vertexData_texcoord;

//Uniform buffer.
struct MyUniformData
{
	glm::mat4 modelMatrix;
	glm::mat4 viewMatrix;
	glm::mat4 projectionMatrix;
};

struct UniformData
{
	VkBuffer vkBuffer;
	VkDeviceMemory vkDeviceMemory;
};
UniformData uniformData;

// --- Shaders related
VkShaderModule vkShaderModule_vertex_shader = VK_NULL_HANDLE;
VkShaderModule vkShaderModule_fragment_shader = VK_NULL_HANDLE;

// --- DescriptorSetLayout related
VkDescriptorSetLayout vkDescriptorSetLayout = VK_NULL_HANDLE;

// --- PipelineLayout related
VkPipelineLayout vkPipelineLayout = VK_NULL_HANDLE;

// --- Descriptor pool
VkDescriptorPool vkDescriptorPool = VK_NULL_HANDLE;
VkDescriptorSet vkDescriptorSet = VK_NULL_HANDLE;

// --- Pipeline related
VkViewport vkViewport;
VkRect2D vkRect2D_scissor;
VkPipeline vkPipeline = VK_NULL_HANDLE;

// --- Rotaion
float angle = 0.0f;

//**************************************************
//                           FBO - Related Variables
//==================================================
#define FBO_WIDTH 512
#define FBO_HEIGHT 512

int fboWidth = FBO_WIDTH;
int fboHeight = FBO_HEIGHT;

//--- Color format
VkFormat vkFormat_color_FBO = VK_FORMAT_UNDEFINED;

//--- FBO Image-related
VkImage vkImage_FBO = VK_NULL_HANDLE;
VkDeviceMemory vkDeviceMemory_FBO = VK_NULL_HANDLE;
VkImageView vkImageView_FBO = VK_NULL_HANDLE;
VkSampler vkSampler_FBO = VK_NULL_HANDLE;

//--- For Depth Image
VkImage vkImage_depth_FBO = VK_NULL_HANDLE;
VkDeviceMemory vkDeviceMemory_depth_FBO = VK_NULL_HANDLE;
VkImageView vkImageView_depth_FBO = VK_NULL_HANDLE;
VkFormat vkFormat_depth_FBO = VK_FORMAT_UNDEFINED;

//---Command Buffers
VkCommandBuffer vkCommandBuffer_FBO = VK_NULL_HANDLE;

//--- RenderPass
VkRenderPass vkRenderPass_FBO = VK_NULL_HANDLE;

//--- Framebuffer
VkFramebuffer vkFramebuffer_FBO = VK_NULL_HANDLE;

//--- FencesAndSemaphores
VkSemaphore vkSemaphore_FBO = VK_NULL_HANDLE;

//--- Clear colors
VkClearColorValue vkClearColorValue_FBO;
VkClearDepthStencilValue vkClearDepthStencilValue_FBO;//For Depth
//--- Render
BOOL bInitialized_FBO = FALSE;

//-Vertex Data
VertexData vertexData_position_FBO;
VertexData vertexData_normal_FBO;
VertexData vertexData_texcoord_FBO;
VertexData vertexData_index_FBO;

//Uniform buffer.
struct MyUniformData_FBO
{
	//Matrices-related uniforms
	glm::mat4 modelMatrix;
	glm::mat4 viewMatrix;
	glm::mat4 projectionMatrix;

	//Lighting-related uniforms
	float lightAmbient[4];
	float lightDiffuse[4];
	float lightSpecular[4];
	float lightPosition[4];

	//Material-related uniforms
	float materialAmbient[4];
	float materialDiffuse[4];
	float materialSpecular[4];
	float materialShininess;

	//KeyPress-related uniform
	unsigned int tKeyIsPressed;
	unsigned int lKeyIsPressed;
};

UniformData uniformData_FBO;


// --- Shaders related
VkShaderModule vkShaderModule_vertex_shader_FBO = VK_NULL_HANDLE;
VkShaderModule vkShaderModule_fragment_shader_FBO = VK_NULL_HANDLE;

// --- DescriptorSetLayout related
VkDescriptorSetLayout vkDescriptorSetLayout_FBO = VK_NULL_HANDLE;

// --- PipelineLayout related
VkPipelineLayout vkPipelineLayout_FBO = VK_NULL_HANDLE;

// --- Descriptor pool
VkDescriptorPool vkDescriptorPool_FBO = VK_NULL_HANDLE;
VkDescriptorSet vkDescriptorSet_FBO = VK_NULL_HANDLE;

// --- Pipeline related
VkViewport vkViewport_FBO;
VkRect2D vkRect2D_scissor_FBO;
VkPipeline vkPipeline_FBO = VK_NULL_HANDLE;


// --- For model-loading
float angleTeapot = 0.0f;
BOOL bAnimate = FALSE;

float* pPositions = NULL;
float* pNormals = NULL;
float* pTexcoords = NULL;
unsigned int* pElements = NULL;

unsigned int numFaceIndices = 0;
unsigned int numElements = 0;
unsigned int numVerts = 0;

//--- Light-related
BOOL bLight = FALSE;

// --- Texture-related data
VkImage vkImage_texture_FBO = VK_NULL_HANDLE;
VkDeviceMemory vkDeviceMemory_texture_FBO = VK_NULL_HANDLE;
VkImageView vkImageView_texture_FBO = VK_NULL_HANDLE;
VkSampler vkSampler_texture_FBO = VK_NULL_HANDLE;
BOOL bTexture = FALSE;

// ****************************************** END OF VULKAN-RELATED GLOBAL VARIABLES**********



//=====================================================================Entry-Point Function
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//functions prototypes
	VkResult initialize(void);
	VkResult display(void);
	void update(void);
	void uninitialize(void);

	//variable declarations
	WNDCLASSEX wndclass; 
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[255];
	BOOL bDone = FALSE;
	VkResult vkResult = VK_SUCCESS;

	//code
	gpFile = fopen(gszLogFileName, "w");
	if(gpFile == NULL)
	{
		MessageBox(NULL, TEXT("WinMain() Failed To Create Log File. Exitting !!!"), TEXT("Error"), MB_OK);
		exit(0);
	}
	else
	{
		fprintf(gpFile, "WinMain() Started Successfully.\n");
	}

	//code
	wsprintf(szAppName, TEXT("%s"), gpszAppName);

	//Initialization of WNDCLASSEX structure
	wndclass.cbSize = sizeof(WNDCLASSEX);
	wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wndclass.cbClsExtra = 0; 
	wndclass.cbWndExtra = 0; 
	wndclass.lpfnWndProc = WndProc; 
	wndclass.hInstance = hInstance;
	wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));//the integer given to be converted into resource
	wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);  
	wndclass.lpszClassName = szAppName;
	wndclass.lpszMenuName = NULL;
	wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));//the integer given to be converted into resource

	//Registering above WNDCLASSEX
	RegisterClassEx(&wndclass);

	//Create Window
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	hwnd  = CreateWindowEx(WS_EX_APPWINDOW,
		szAppName,
	    TEXT("Rama-Vulkan"), 
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
		screenWidth / 2 - WIN_WIDTH /2,
		screenHeight / 2 - WIN_HEIGHT / 2,
		WIN_WIDTH, 
		WIN_HEIGHT, 
		NULL, 
		NULL, 
		hInstance,
		NULL); 

	ghwnd = hwnd;

	//Vulkan initialization
	vkResult = initialize();
	if(vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "WinMain() > initialize() Failed.\n");
		DestroyWindow(hwnd);
		hwnd = NULL;
	}
	else
	{
		fprintf(gpFile, "WinMain()  > initialize() Successfull.\n");
	}

	//Show Window
	ShowWindow(hwnd, iCmdShow); 
	UpdateWindow(hwnd);

	//Foregrounding and focusing the window
	SetForegroundWindow(hwnd); // hwnd and not ghwnd coz still we are local to main where it is hwnd.
	SetFocus(hwnd);// to bring focus on our window.

	//Game Loop
	while (bDone == FALSE)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
				bDone = TRUE;
			else
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else
		{
			if (gbActiveWindow == TRUE)
			{
				if (gbEscapeKeyIsPressed == TRUE)
					bDone = TRUE;
			}
			//Render the scene
			if (gbWindowMinimized == FALSE)
			{
				vkResult = display();
				if (vkResult != VK_FALSE && vkResult != VK_SUCCESS && vkResult != VK_ERROR_OUT_OF_DATE_KHR && vkResult != VK_SUBOPTIMAL_KHR)
				{
					fprintf(gpFile, "WinMain() > Call to display() failed.\n");
					bDone = TRUE;
				}

				//update the scende
				if (gbActiveWindow == TRUE);
				{
					update();
				}
			}
		}
	}
	uninitialize();

	return((int)msg.wParam);
}

//Call Back Function

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
	//Function declaration
	void ToggleFullScreen(void);
	VkResult resize(int, int);
	void uninitialize(void);

	//variable declarations

	//code
	switch (iMsg)
	{
	case WM_CREATE:
		memset(&wpPrev, 0, sizeof(WINDOWPLACEMENT));
		wpPrev.length = sizeof(WINDOWPLACEMENT);
		break;
	case WM_SETFOCUS:
		gbActiveWindow = TRUE;
		break;
	case WM_KILLFOCUS:
		gbActiveWindow = FALSE;
		break;
	case WM_ERASEBKGND://EraseBackGround
//		return(0);
		break;
	case WM_CHAR:
		switch (wParam)
		{
		case 'A':
		case 'a':
			if (bAnimate == FALSE)
				bAnimate = TRUE;
			else
				bAnimate = FALSE;
			break;

		case 'F':
		case 'f':
			if (gbFullScreen == FALSE)
			{
				ToggleFullScreen();
				gbFullScreen = TRUE;
			}
			else
			{
				ToggleFullScreen();
				gbFullScreen = FALSE;
			}
			break;

		case 'l':
		case 'L':
			if (bLight == FALSE)
				bLight = TRUE;
			else
				bLight = FALSE;
			break;

		case 't':
		case 'T':
			if (bTexture == FALSE)
				bTexture = TRUE;
			else
				bTexture = FALSE;
			break;

			break;
		default:
			break;
		}
		break;
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE: 
			if (gbEscapeKeyIsPressed == FALSE)
				gbEscapeKeyIsPressed = TRUE;
			break;
		default:
			break;
		}
		break;
	case WM_SIZE:
		//Change for "Resize considering 'Minimize'
		if (wParam == SIZE_MINIMIZED)
		{
			gbWindowMinimized = TRUE;
		}
		else
		{
			resize(LOWORD(lParam), HIWORD(lParam));
			gbWindowMinimized = FALSE;
		}
		break;
	case WM_CLOSE:
		uninitialize();
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		break;
	}

	return(DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void ToggleFullScreen(void)
{
	//variable declarations
	static DWORD dwStyle;
	static WINDOWPLACEMENT wp;
	MONITORINFO mi;

	//code
	wp.length = sizeof(WINDOWPLACEMENT);

	if (gbFullScreen == FALSE)
	{
		dwStyle = GetWindowLong(ghwnd, GWL_STYLE); // give me long type of a value of my window, with its style. GWL = Get Window Long and put it in dwStyle
		if (dwStyle & WS_OVERLAPPEDWINDOW)
		{
			mi.cbSize = sizeof(MONITORINFO);

			if (GetWindowPlacement(ghwnd, &wp) && GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))//&wp is parameterized ret value, it is passed empty and gets filled by the funciton
			{
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
				SetWindowPos(ghwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
			}
			ShowCursor(FALSE); //hide cursor
			gbFullScreen = TRUE;
		}
	}
	else
	{
		SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
		SetWindowPlacement(ghwnd, &wp);
		SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
		ShowCursor(TRUE);
		gbFullScreen = FALSE;
	}
}

VkResult initialize(void)
{
	//-------------------------------------------------------functions prototypes
	VkResult createVulkanInstance(void);
	VkResult getSupportedSurface(void);
	VkResult getPhysicalDevice(void);
	VkResult printVkInfo(void);
	VkResult createVulkanDevice(void);
	VkResult fillDeviceExtensionNames(void);
	void getDeviceQueue(void);
	VkResult createSwapchain(VkBool32);
	VkResult createImagesAndImageViews(void);
	VkResult createCommandPool(void);
	VkResult createCommandBuffers(void);
	VkResult createVertexBuffer(void);
	VkResult createUniformBuffer(void);
	VkResult createShaders(void);
	VkResult createDescriptorSetLayout(void);
	VkResult createPipelineLayout(void);
	VkResult createDescriptorPool(void);
	VkResult createDescriptorSet(void);
	VkResult createRenderPass(void);
	VkResult createPipeline(void);
	VkResult createFramebuffers(void);
	VkResult createSemaphores(void);
	VkResult createFences(void);
	VkResult buildCommandBuffers(void);

	//------------------------------------------------- FBO-Related functions prototypes
	VkResult createImagesAndImageViews_FBO(void);
	VkResult createCommandBuffer_FBO(void);
	void addTriangle(float[3][3], float[3][3], float[3][2]);//for model-loading
	VkResult createVertexBuffer_FBO(void);
	VkResult createIndexBuffer_FBO(void);
	VkResult createTexture_FBO(const char*); // Texture
	VkResult createUniformBuffer_FBO(void);
	VkResult createShaders_FBO(void);
	VkResult createDescriptorSetLayout_FBO(void);
	VkResult createPipelineLayout_FBO(void);
	VkResult createDescriptorPool_FBO(void);
	VkResult createDescriptorSet_FBO(void);
	VkResult createRenderPass_FBO(void);
	VkResult createPipeline_FBO(void);
	VkResult createFramebuffer_FBO(void);
	VkResult createSemaphore_FBO(void);
	VkResult buildCommandBuffer_FBO(void);

	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	vkResult = createVulkanInstance();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "WinMain() > initialize() > createVulkanInstance() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "WinMain()  > initialize() >createVulkanInstance() Successfull.\n");
	}

	//----------- create Vulkan Presentation Surface
	vkResult = getSupportedSurface();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "initialize() > getSupportedSurface() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > getSupportedSurface() Successfull.\n");
	}

	//----------- Get physical Device and its queue family index
	vkResult = getPhysicalDevice();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "initialize() > getPhysicalDevice() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > getPhysicalDevice() Successfull.\n");
	}

	//----------- Print Vulkan Info
	vkResult = printVkInfo();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "initialize() > printVkInfo() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > printVkInfo() Successfull.\n");
	}

	//----------- Vulkan Device
	vkResult = createVulkanDevice();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "initialize() > createVulkanDevice() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createVulkanDevice() Successfull.\n");
	}

	//----------- Get Device Queue
	getDeviceQueue();

	//----------- Swapchain
	vkResult = createSwapchain(VK_FALSE);
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createSwapchain() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createSwapchain() Successfull.\n");
	}

	//----------- SwapchainImagesAndImageView
	vkResult = createImagesAndImageViews();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createImagesAndImageViews() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createImagesAndImageViews() Successfull.\n");
	}

	vkResult = createImagesAndImageViews_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createImagesAndImageViews_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createImagesAndImageViews_FBO() Successfull.\n");
	}

	//----------- CommandPool
	vkResult = createCommandPool();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createCommandPool() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createCommandPool() Successfull.\n");
	}

	//----------- CommandBuffers
	vkResult = createCommandBuffers();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createCommandBuffers() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createCommandBuffers() Successfull.\n");
	}

	vkResult = createCommandBuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createCommandBuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createCommandBuffer_FBO() Successfull.\n");
	}

	//*********************************************************************************************************
	//----------- Calculate number of face indices - Position - Normals - Texcoords -Elements - For model-loading
	numFaceIndices = sizeof(face_indicies) / sizeof(face_indicies[0]);
	pPositions = (float*)malloc(numFaceIndices * 3 * sizeof(float));
	pNormals = (float*)malloc(numFaceIndices * 3 * sizeof(float));
	pTexcoords = (float*)malloc(numFaceIndices * 2 * sizeof(float));
	pElements = (unsigned int*)malloc(numFaceIndices * 3 * sizeof(unsigned int));

	//----------- Declare temporary arrays to hold triangle vertices
	float vert[3][3];
	float norm[3][3];
	float tex[3][2];

	for (int i = 0; i < (int)numFaceIndices; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			vert[j][0] = vertices[face_indicies[i][j + 0]][0];
			vert[j][1] = vertices[face_indicies[i][j + 0]][1];
			vert[j][2] = vertices[face_indicies[i][j + 0]][2];

			norm[j][0] = normals[face_indicies[i][j + 3]][0];
			norm[j][1] = normals[face_indicies[i][j + 3]][1];
			norm[j][2] = normals[face_indicies[i][j + 3]][2];

			tex[j][0] = textures[face_indicies[i][j + 6]][0];
			tex[j][1] = textures[face_indicies[i][j + 6]][1];
		}
		addTriangle(vert, norm, tex);
	}

	//*********************************************************************************************************

	//----------- VertexBuffers
	vkResult = createVertexBuffer();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createVertexBuffer() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createVertexBuffer() Successfull.\n");
	}

	vkResult = createVertexBuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createVertexBuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createVertexBuffer_FBO() Successfull.\n");
	}

	//----------- IndexBuffer
	vkResult = createIndexBuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createIndexBuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createIndexBuffer_FBO() Successfull.\n");
	}

	//---------- Texture
	vkResult = createTexture_FBO("Marble.png");
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createTexture_FBO() For Marble.png Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createTexture_FBO()) For Marble.png Successfull.\n");
	}

	//----------- UniformBuffers
	vkResult = createUniformBuffer();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createUniformBuffer() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createUniformBuffer() Successfull.\n");
	}

	vkResult = createUniformBuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createUniformBuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createUniformBuffer_FBO() Successfull.\n");
	}

	//----------- Shaders
	vkResult = createShaders();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createShaders() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createShaders() Successfull.\n");
	}

	vkResult = createShaders_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createShaders_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createShaders_FBO() Successfull.\n");
	}

	//----------- DescriptorSetLayout
	vkResult = createDescriptorSetLayout();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createDescriptorSetLayout() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createDescriptorSetLayout() Successfull.\n");
	}

	vkResult = createDescriptorSetLayout_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createDescriptorSetLayout_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createDescriptorSetLayout_FBO() Successfull.\n");
	}

	//----------- PipelineLayout
	vkResult = createPipelineLayout();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createPipelineLayout() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createPipelineLayout() Successfull.\n");
	}

	vkResult = createPipelineLayout_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createPipelineLayout_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createPipelineLayout_FBO() Successfull.\n");
	}

	//----------- DescriptorPool
	vkResult = createDescriptorPool();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createDescriptorPool() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createDescriptorPool() Successfull.\n");
	}

	vkResult = createDescriptorPool_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createDescriptorPool_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createDescriptorPool_FBO() Successfull.\n");
	}

	//----------- DescriptorSet
	vkResult = createDescriptorSet();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createDescriptorSet() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createDescriptorSet() Successfull.\n");
	}

	vkResult = createDescriptorSet_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createDescriptorSet_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createDescriptorSet_FBO() Successfull.\n");
	}

	//----------- RenderPass
	vkResult = createRenderPass();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createRenderPass() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createRenderPass() Successfull.\n");
	}

	vkResult = createRenderPass_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createRenderPass_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createRenderPass_FBO() Successfull.\n");
	}

	// ----------- Pipeline
	vkResult = createPipeline();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createPipeline() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createPipeline() Successfull.\n");
	}

	vkResult = createPipeline_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createPipeline_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createPipeline_FBO() Successfull.\n");
	}

	//----------- Framebuffer
	vkResult = createFramebuffers();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createFramebuffers() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createFramebuffers() Successfull.\n");
	}

	vkResult = createFramebuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createFramebuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createFramebuffer_FBO() Successfull.\n");
	}

	//----------- Semaphore
	vkResult = createSemaphores();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createSemaphores() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createSemaphores() Successfull.\n");
	}

	vkResult = createSemaphore_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createSemaphore_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createSemaphore_FBO() Successfull.\n");
	}

	//----------- Fences 
	vkResult = createFences();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > createFences() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > createFences() Successfull.\n");
	}

	//****************** INITIALIZE CLEAR COLOR VALUES === analogus to glClearColor() of OpenGL.---- change window to black color
	memset((void*)&vkClearColorValue, 0, sizeof(VkClearColorValue));
	vkClearColorValue.float32[0] = 1.0f;
	vkClearColorValue.float32[1] = 1.0f;
	vkClearColorValue.float32[2] = 1.0f;
	vkClearColorValue.float32[3] = 1.0f;

	//For Depth
	memset((void*)&vkClearDepthStencilValue, 0, sizeof(VkClearDepthStencilValue));
	//Set default clear depth
	vkClearDepthStencilValue.depth = 1.0f;//depth value is float

	//Set default clear stencil value 
	vkClearDepthStencilValue.stencil = 0; //stencil value is uint32_t

	//----------- BuildCommandBuffers 
	vkResult = buildCommandBuffers();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > buildCommandBuffers() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > buildCommandBuffers() Successfull.\n");
	}

	//----------- Initialization is complete
	bInitialized = TRUE;



	//****************** INITIALIZE CLEAR COLOR VALUES === analogus to glClearColor() of OpenGL.---- change window to black color
	memset((void*)&vkClearColorValue_FBO, 0, sizeof(VkClearColorValue));
	vkClearColorValue_FBO.float32[0] = 0.0f;
	vkClearColorValue_FBO.float32[1] = 0.0f;
	vkClearColorValue_FBO.float32[2] = 0.0f;
	vkClearColorValue_FBO.float32[3] = 1.0f;

	//For Depth
	memset((void*)&vkClearDepthStencilValue_FBO, 0, sizeof(VkClearDepthStencilValue));
	//Set default clear depth
	vkClearDepthStencilValue_FBO.depth = 1.0f;//depth value is float

	//Set default clear stencil value 
	vkClearDepthStencilValue_FBO.stencil = 0; //stencil value is uint32_t

	vkResult = buildCommandBuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "initialize() > buildCommandBuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "initialize() > buildCommandBuffer_FBO() Successfull.\n");
	}

	bInitialized_FBO = TRUE;

	fprintf(gpFile, "initialize() Completed Successfull.\n");

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}


VkResult resize(int width, int height)
{
	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	//Functions declarations
	VkResult createSwapchain(VkBool32);
	VkResult createImagesAndImageViews(void);
	VkResult createRenderPass(void);
	VkResult createPipelineLayout(void);
	VkResult createPipeline(void);
	VkResult createFramebuffers(void);
	VkResult createCommandBuffers(void);
	VkResult createDescriptorSet(void);
	VkResult buildCommandBuffers(void);

	//FBO-related Functions prototype
	VkResult resize_FBO(int, int);

	//code
	//Call resize_FBO()
	resize_FBO(fboWidth, fboHeight);

	if (height == 0)
		height = 1;

	//Check the 'bInitialized' variable
	if (bInitialized == FALSE)
	{
		fprintf(gpFile, "resize() > Initialization yet not completed or Failed.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}

	//As a recreation of swapchain is needed, we are going to repeat many steps of 
	// initialize() again, hence set bInitialized = FALSE, again.
	bInitialized = FALSE;

	//************************************************* Proper resize() definition
	//01-Set global 'winWidth' and 'winHeight' variables
	winWidth = width;
	winHeight = height;

	//02-Wait for device to complete in-hand tasks.
	if (vkDevice)
	{
		vkDeviceWaitIdle(vkDevice);
	}

	//03-Check presence of Swapchain
	if(vkSwapchainKHR == VK_NULL_HANDLE)
	{
		fprintf(gpFile, "resize() > Swapchain is already NULL, cannot proceed.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
	}

	//04-Destroy framebuffers
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkDestroyFramebuffer(vkDevice, vkFramebuffer_array[i], NULL);
	}
	if (vkFramebuffer_array)
	{
		free(vkFramebuffer_array);
		vkFramebuffer_array = NULL;
		//fprintf(gpFile, "resize() > vkDestroyFramebuffer() is done.\n");
	}

	//05-Destroy CommandBuffers
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkFreeCommandBuffers(vkDevice, vkCommandPool, 1, &vkCommandBuffer_array[i]);
		//fprintf(gpFile, "resize() > vkFreeCommandBuffers() is done.\n");
	}

	if (vkCommandBuffer_array)
	{
		free(vkCommandBuffer_array);
		vkCommandBuffer_array = NULL;
		//fprintf(gpFile, "resize() > vkCommandBuffer_array is Freed.\n");
	}

	//06-Destroy Pipeline 
	if (vkPipeline)
	{
		vkDestroyPipeline(vkDevice, vkPipeline, NULL);
		vkPipeline = VK_NULL_HANDLE;
		//fprintf(gpFile, "resize() > vkDestroyPipeline() is done.\n");
	}
	
	//07-Destroy pipeline layout
	if (vkPipelineLayout)
	{
		vkDestroyPipelineLayout(vkDevice, vkPipelineLayout, NULL);
		vkPipelineLayout = VK_NULL_HANDLE;
		//fprintf(gpFile, "resize() > vkDestroyPipelineLayout() is done.\n");
	}
	//08-Destroy Renderpass
	if (vkRenderPass)
	{
		vkDestroyRenderPass(vkDevice, vkRenderPass, NULL);
		vkRenderPass = VK_NULL_HANDLE;
		//fprintf(gpFile, "resize() > vkDestroyRenderPass() is done.\n");
	}

	// Depth image view
	if (vkImageView_depth)
	{
		vkDestroyImageView(vkDevice, vkImageView_depth, NULL);
		vkImageView_depth = VK_NULL_HANDLE;
		//fprintf(gpFile, "resize() > vkDestroyImageView() Done for vkImageView_depth. \n");
	}

	// Destroy device memory for depth image
	if (vkDeviceMemory_depth)
	{
		vkFreeMemory(vkDevice, vkDeviceMemory_depth, NULL);
		vkDeviceMemory_depth = VK_NULL_HANDLE;
		//fprintf(gpFile, "resize() > vkFreeMemory() Done for vkDeviceMemory_depth. \n");
	}

	//Destroy depth image
	if (vkImage_depth)
	{
		vkDestroyImage(vkDevice, vkImage_depth, NULL);
		vkImage_depth = VK_NULL_HANDLE;
		//fprintf(gpFile, "resize() > vkDestroyImage() Done for vkImage_depth. \n");
	}

	//08-Destroy Swapchain Image views and swapchain image array
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkDestroyImageView(vkDevice, swapchainImageView_array[i], NULL);
		//fprintf(gpFile, "resize() > vkDestroyImageView() is done.\n");
	}

	if (swapchainImageView_array)
	{
		free(swapchainImageView_array);
		swapchainImageView_array = NULL;
		//fprintf(gpFile, "resize() > swapchainImageView_array is Freed.\n");
	}
	/*
	//Free Swapchain Images
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkDestroyImage(vkDevice, swapchainImage_array[i], NULL);
		fprintf(gpFile, "uninitialize() > vkDestroyImage() is done.\n");
	}
	*/
	if (swapchainImage_array)
	{
		free(swapchainImage_array);
		swapchainImage_array = NULL;
		//fprintf(gpFile, "resize() > swapchainImage_array is Freed.\n");
	}

	//09-Destroy swapchain
	if (vkSwapchainKHR)
	{
		vkDestroySwapchainKHR(vkDevice, vkSwapchainKHR, NULL);
		vkSwapchainKHR = NULL;
		//fprintf(gpFile, "resize() > vkDestroySwapchain() is done.\n\n");
	}

	//**** VIMP **** As FBO scene is a texture for a cube and FBO scene is
	//animating, changing, so the textures on the cube should be destroyed
	//and recreated as per resize
	vkResetDescriptorPool(vkDevice, vkDescriptorPool, 0);

	//=============================== ******* RECREATE FOR RESIZE *******
	//01-Create Swapchain
	vkResult = createSwapchain(VK_FALSE);
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > createSwapchain() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//02-Create SwapchainImagesAndImageView
	vkResult = createImagesAndImageViews();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > createImagesAndImageViews() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//03-Create RenderPass
	vkResult = createRenderPass();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > createRenderPass() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//04-Create PipelineLayout
	vkResult = createPipelineLayout();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > createPipelineLayout() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//05-Create Pipeline
	vkResult = createPipeline();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > createPipeline() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//06-Create Framebuffers
	vkResult = createFramebuffers();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > createFramebuffers() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//07-Create CommandBuffers
	vkResult = createCommandBuffers();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > createCommandBuffers() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//**** VIMP **** To balance above, call
	vkResult = createDescriptorSet();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > createDescriptorSet() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//08-Build Command Buffers
	vkResult = buildCommandBuffers();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize() > buildCommandBuffers() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//*************************************************

	bInitialized = TRUE;
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult display(void)
{
	//Function prototypes
	VkResult resize(int, int);
	VkResult updateUniformBuffer(void);
	VkResult resize_FBO(int, int);
	VkResult updateUniformBuffer_FBO(void);

	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	//If control comes here, before initialization gets completed, return FALSE.
	if (bInitialized_FBO == FALSE)
	{
		fprintf(gpFile, "display() : Initialization for FBO yet not complete\n");
		return((VkResult)VK_FALSE);
	}

	if(bInitialized == FALSE)
	{
		fprintf(gpFile, "display() : Initialization yet not complete\n");
		return((VkResult)VK_FALSE);
	}

	//code of display()
	//Acquire  index of next swapchainImage.
	vkResult = vkAcquireNextImageKHR(vkDevice,
		vkSwapchainKHR,
		UINT64_MAX,//time out in nanoseconds 
		vkSemaphore_backBuffer,
		VK_NULL_HANDLE, //Fence
		&currentImageIndex);
	if (vkResult != VK_SUCCESS)
	{
		if (vkResult == VK_ERROR_OUT_OF_DATE_KHR || vkResult == VK_SUBOPTIMAL_KHR)
		{
			resize(winWidth, winHeight);
			resize_FBO(fboWidth, fboHeight);
		}
		else
		{
			fprintf(gpFile, "display() > vkAcquireNextImageKHR() Failed.\n");
			return(vkResult);
		}
	}

	//Use fence to allow host to wait for completion of execution of previous command buffer.
	vkResult = vkWaitForFences(vkDevice,
		1, //wait for how many fences?
		&vkFence_array[currentImageIndex],
		VK_TRUE,
		UINT64_MAX);

	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "display() > vkWaitForFences() Failed.\n");
		return(vkResult);
	}

	//Now, make the fences ready for execution of next command buffer
	vkResult = vkResetFences(vkDevice,
		1,//count of fences
		&vkFence_array[currentImageIndex]);

	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "display() > vkResetFences() Failed.\n");
		return(vkResult);
	}

	//One of the member of VkSubmitInfo structure requires array of pipeline stages. We have only 1 of
	//completion of color attachment output. Still we need one member array.
	const VkPipelineStageFlags waitDstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	
	//Declare, memset, and initialize VkSubmitInfo structure

	//================ For FBO	
	VkSubmitInfo vkSubmitInfo_FBO;
	memset((void*)&vkSubmitInfo_FBO, 0, sizeof(VkSubmitInfo));

	vkSubmitInfo_FBO.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	vkSubmitInfo_FBO.pNext = NULL;
	vkSubmitInfo_FBO.pWaitDstStageMask = NULL;
	vkSubmitInfo_FBO.waitSemaphoreCount = 0;
	vkSubmitInfo_FBO.pWaitSemaphores = NULL;
	vkSubmitInfo_FBO.commandBufferCount = 1;
	vkSubmitInfo_FBO.pCommandBuffers = &vkCommandBuffer_FBO;
	vkSubmitInfo_FBO.signalSemaphoreCount = 1;
	vkSubmitInfo_FBO.pSignalSemaphores = &vkSemaphore_FBO;

	//Now submit above work to the queue
	vkResult = vkQueueSubmit(vkQueue,
		1,//how many
		&vkSubmitInfo_FBO,
		NULL);

	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "display() >vkQueueSubmit() For FBO Failed.\n");
		return(vkResult);
	}

	//**** To Synchronize i.e. to wait host for going ahead, we will add pipeline stage flags
	VkPipelineStageFlags vkPipelineStageFlags_array[2];
	memset((void*)vkPipelineStageFlags_array, 0, sizeof(VkPresentInfoKHR) * _ARRAYSIZE(vkPipelineStageFlags_array));

	vkPipelineStageFlags_array[0] = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	vkPipelineStageFlags_array[1] = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;

	VkSemaphore vkSemaphore_array[2];
	memset((void*)vkSemaphore_array, 0, sizeof(VkPresentInfoKHR)* _ARRAYSIZE(vkSemaphore_array));

	vkSemaphore_array[0] = vkSemaphore_backBuffer;
	vkSemaphore_array[1] = vkSemaphore_FBO;

	//================ For Host
	VkSubmitInfo vkSubmitInfo;
	memset((void*)&vkSubmitInfo, 0, sizeof(VkSubmitInfo));

	vkSubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	vkSubmitInfo.pNext = NULL;
	vkSubmitInfo.pWaitDstStageMask = vkPipelineStageFlags_array;
	vkSubmitInfo.waitSemaphoreCount = _ARRAYSIZE(vkSemaphore_array);
	vkSubmitInfo.pWaitSemaphores = vkSemaphore_array;
	vkSubmitInfo.commandBufferCount = 1;
	vkSubmitInfo.pCommandBuffers = &vkCommandBuffer_array[currentImageIndex];
	vkSubmitInfo.signalSemaphoreCount = 1;
	vkSubmitInfo.pSignalSemaphores = &vkSemaphore_renderComplete;

	//Now submit above work to the queue
	vkResult = vkQueueSubmit(vkQueue,
		1,//how many
		&vkSubmitInfo,
		vkFence_array[currentImageIndex]);

	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "display() >vkQueueSubmit() For Host Failed.\n");
		return(vkResult);
	}

	//We are going to present rendered image after declaring, memsetting and initializing VkPresentInfoKHR structure
	VkPresentInfoKHR vkPresentInfoKHR;
	memset((void*)&vkPresentInfoKHR, 0, sizeof(VkPresentInfoKHR));

	vkPresentInfoKHR.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
	vkPresentInfoKHR.pNext = NULL;
	vkPresentInfoKHR.swapchainCount = 1;
	vkPresentInfoKHR.pSwapchains = &vkSwapchainKHR;
	vkPresentInfoKHR.pImageIndices = &currentImageIndex;
	vkPresentInfoKHR.waitSemaphoreCount = 1;
	vkPresentInfoKHR.pWaitSemaphores = &vkSemaphore_renderComplete;

	//Now present the queue
	vkResult = vkQueuePresentKHR(vkQueue, &vkPresentInfoKHR);
	if (vkResult != VK_SUCCESS)
	{
		if (vkResult == VK_ERROR_OUT_OF_DATE_KHR || vkResult == VK_SUBOPTIMAL_KHR)
		{
			resize(winWidth, winHeight);
			resize_FBO(fboWidth, fboHeight);
		}
		else
		{
			fprintf(gpFile, "display() >vkQueuePresentKHR() Failed.\n");
			return(vkResult);
		}
	}

	vkResult = updateUniformBuffer();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "display() >updateUniformBuffer() Failed.\n");
		return(vkResult);
	}

	vkResult = updateUniformBuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "display() >updateUniformBuffer_FBO() Failed.\n");
		return(vkResult);
	}

	vkDeviceWaitIdle(vkDevice);
	return(vkResult);
}

void update(void)
{
	//function declarations
	void update_FBO(void);

	//code
	angle = angle + 1.0f;
	if (angle >= 360.0f)
		angle = angle - 360.0f;

	//update FBO
	if(bAnimate == TRUE)
		update_FBO();
}

void uninitialize(void)
{
	//function declarations
	void ToggleFullScreenVoid(void);
	void uninitialize_FBO(void);

	//code
	if (gbFullScreen)
	{
		ToggleFullScreen();
	}

	if (ghwnd)
	{
		DestroyWindow(ghwnd);
		ghwnd = NULL;
	}
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");

	//There is no need to uninitialize / destroy device queue.

	//Destroy Vulkan Device
	if (vkDevice)
	{
		vkDeviceWaitIdle(vkDevice);
		//This is the first synchronization function we dealt with. This ensures,
		//that all operations on that device are finished. Till then wait on the device.
		fprintf(gpFile, "uninitialize() > vkDeviceWaitIdle() is done.\n");
		fprintf(gpFile, "\n***************************************************************************************\n\n");
	}
	
	//Uninitialize FBO first
	uninitialize_FBO();

	//Fences
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkDestroyFence(vkDevice, vkFence_array[i], NULL);
	}
	fprintf(gpFile, "uninitialize() > vkDestroyFence() is done.\n");
	if (vkFence_array)
	{
		free(vkFence_array);
		vkFence_array = NULL;
		fprintf(gpFile, "uninitialize() > vkFence_array is freed.\n");
	}

	//Semaphore 
	if (vkSemaphore_renderComplete)
	{
		vkDestroySemaphore(vkDevice, vkSemaphore_renderComplete, NULL);
		vkSemaphore_renderComplete = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroySemaphore() for vkSemaphore_renderComplete is done.\n");
	}

	if (vkSemaphore_backBuffer)
	{
		vkDestroySemaphore(vkDevice, vkSemaphore_backBuffer, NULL);
		vkSemaphore_backBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroySemaphore() for vkSemaphore_backBuffer is done.\n");
	}
	//Framebuffer
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkDestroyFramebuffer(vkDevice, vkFramebuffer_array[i], NULL);
	}
	if (vkFramebuffer_array)
	{
		free(vkFramebuffer_array);
		vkFramebuffer_array = NULL;
		fprintf(gpFile, "uninitialize() > vkDestroyFramebuffer() is done.\n");
	}

	//Pipeline
	if (vkPipeline)
	{
		vkDestroyPipeline(vkDevice, vkPipeline, NULL);
		vkPipeline = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroyPipeline() is done.\n");
	}

	//Renderpass
	if (vkRenderPass)
	{
		vkDestroyRenderPass(vkDevice, vkRenderPass, NULL);
		vkRenderPass = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroyRenderPass() is done.\n");
	}

	// DescriptorPool --- when descriptor pool is destroyed, descriptor sets
	//created by that pool, get destroy implicitly.
	if (vkDescriptorPool)
	{
		vkDestroyDescriptorPool(vkDevice, vkDescriptorPool, NULL);
		vkDescriptorPool = VK_NULL_HANDLE;
		vkDescriptorSet = VK_NULL_HANDLE;

		fprintf(gpFile, "uninitialize() > vkDestroyDescriptorPool() is done Alongwith destruction of Descriptor sets.\n");
	}

	if (vkPipelineLayout)
	{
		vkDestroyPipelineLayout(vkDevice, vkPipelineLayout, NULL);
		vkPipelineLayout = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroyPipelineLayout() is done.\n");
	}

	if (vkDescriptorSetLayout)
	{
		vkDestroyDescriptorSetLayout(vkDevice, vkDescriptorSetLayout, NULL);
		vkDescriptorSetLayout = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroyDescriptorSetLayout() is done.\n");
	}

	//Destroy uniform buffer
	if (uniformData.vkBuffer)
	{
		vkDestroyBuffer(vkDevice, uniformData.vkBuffer, NULL);
		uniformData.vkBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > uniformData.vkBuffer is Destroyed.\n");
	}
	if (uniformData.vkDeviceMemory)
	{
		vkFreeMemory(vkDevice, uniformData.vkDeviceMemory, NULL);
		uniformData.vkDeviceMemory = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > uniformData.vkDeviceMemory is Freed.\n");
	}

	//Vertex Buffer - texcoord buffer
	if (vertexData_texcoord.vkDeviceMemory)
	{
		vkFreeMemory(vkDevice, vertexData_texcoord.vkDeviceMemory, NULL);
		vertexData_texcoord.vkDeviceMemory = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vertexData_texcoord.vkDeviceMemory is Freed.\n");
	}

	if (vertexData_texcoord.vkBuffer)
	{
		vkDestroyBuffer(vkDevice, vertexData_texcoord.vkBuffer, NULL);
		vertexData_texcoord.vkBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vertexData_texcoord.vkBuffer is Destroyed.\n");
	}

	//Vertex Buffer
	if (vertexData_position.vkDeviceMemory)
	{
		vkFreeMemory(vkDevice, vertexData_position.vkDeviceMemory, NULL);
		vertexData_position.vkDeviceMemory = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vertexData_position.vkDeviceMemory is Freed.\n");
	}

	if (vertexData_position.vkBuffer)
	{
		vkDestroyBuffer(vkDevice, vertexData_position.vkBuffer, NULL);
		vertexData_position.vkBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vertexData_position.vkBuffer is Destroyed.\n");
	}

	//Shaders
	if (vkShaderModule_fragment_shader)
	{
		vkDestroyShaderModule(vkDevice, vkShaderModule_fragment_shader, NULL);
		vkShaderModule_fragment_shader = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkShaderModule_fragment_shader is Destroyed.\n");
	}

	if (vkShaderModule_vertex_shader)
	{
		vkDestroyShaderModule(vkDevice, vkShaderModule_vertex_shader, NULL);
		vkShaderModule_vertex_shader = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkShaderModule_vertex_shader is Destroyed.\n");
	}

	//CommandBuffers
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkFreeCommandBuffers(vkDevice, vkCommandPool, 1, &vkCommandBuffer_array[i]);
		fprintf(gpFile, "uninitialize() > vkFreeCommandBuffers() is done.\n");
	}

	if (vkCommandBuffer_array)
	{
		free(vkCommandBuffer_array);
		vkCommandBuffer_array = NULL;
		fprintf(gpFile, "uninitialize() > vkCommandBuffer_array is Freed.\n");
	}

	//Command Pool
	if (vkCommandPool)
	{
		vkDestroyCommandPool(vkDevice, vkCommandPool, NULL);
		vkCommandPool = NULL;
		fprintf(gpFile, "uninitialize() > vkDestroyCommandPool() Done. vkCommandPool is Destroyed.\n");
	}

	// Depth image view
	if (vkImageView_depth)
	{
		vkDestroyImageView(vkDevice, vkImageView_depth, NULL);
		vkImageView_depth = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroyImageView() Done for vkImageView_depth. \n");
	}

	// Destroy device memory for depth image
	if (vkDeviceMemory_depth)
	{
		vkFreeMemory(vkDevice, vkDeviceMemory_depth, NULL);
		vkDeviceMemory_depth = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkFreeMemory() Done for vkDeviceMemory_depth. \n");
	}

	//Destroy depth image
	if (vkImage_depth)
	{
		vkDestroyImage(vkDevice, vkImage_depth, NULL);
		vkImage_depth = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroyImage() Done for vkImage_depth. \n");
	}

	//Destroy Swapchain
	if (vkSwapchainKHR)
	{
		vkDestroySwapchainKHR(vkDevice, vkSwapchainKHR, NULL);
		vkSwapchainKHR = NULL;
		fprintf(gpFile, "uninitialize() > vkDestroySwapchain() is done.\n\n");
	}

	//Destroy Image views
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkDestroyImageView(vkDevice, swapchainImageView_array[i], NULL);
		fprintf(gpFile, "uninitialize() > vkDestroyImageView() is done.\n");
	}

	if (swapchainImageView_array)
	{
		free(swapchainImageView_array);
		swapchainImageView_array = NULL;
		fprintf(gpFile, "uninitialize() > swapchainImageView_array is Freed.\n");
	}
	/*
	//Free Swapchain Images
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkDestroyImage(vkDevice, swapchainImage_array[i], NULL);
		fprintf(gpFile, "uninitialize() > vkDestroyImage() is done.\n");
	}
	*/
	//--------------------------------------------------- No  need to destroy swapchain images. they get destroyed in the call vkDestroySwapchainKHR()
	if (swapchainImage_array)
	{
		free(swapchainImage_array);
		swapchainImage_array = NULL;
		fprintf(gpFile, "uninitialize() > swapchainImage_array is Freed.\n");
	}

	vkDestroyDevice(vkDevice, NULL);
	vkDevice = VK_NULL_HANDLE;
	fprintf(gpFile, "uninitialize() > vkDestroyDevice() Succussful.\n");

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");


	//Destroy Vulkan Instance
	//No need of uninitializing or destroying the selected physical device

	if (vkSurfaceKHR)
	{
		vkDestroySurfaceKHR(vkInstance, vkSurfaceKHR, NULL);
		vkSurfaceKHR = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroySurfaceKHR() Succussful.\n\n");
	}

	if (vkDebugReportCallbackEXT && vkDestroyDebugReportCallbackEXT_fnptr)
	{
		vkDestroyDebugReportCallbackEXT_fnptr(vkInstance, vkDebugReportCallbackEXT, NULL);
		vkDebugReportCallbackEXT = VK_NULL_HANDLE;
		vkDestroyDebugReportCallbackEXT_fnptr = NULL;
	}

	if (vkInstance)
	{
		vkDestroyInstance(vkInstance, NULL);
		vkInstance = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize() > vkDestroyInstance() Succussful.\n\n");
	}

	if (gpFile)
	{
		fprintf(gpFile, "Uninitialize() > Program Terminated Successfully.\n");
		fclose(gpFile);
		gpFile = NULL;
	}
}

// ***************************************************************************
// ======================== VULKAN RELATED FUNCTIONS ========================
// ***************************************************************************
VkResult createVulkanInstance(void)
{
	//functions prototypes
	VkResult fillInstanceExtensionNames(void);
	VkResult fillValidationLayerNames(void);
	VkResult createValidationCallbackFunction(void);

	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code

	//Step 1: As explained before, fill and initialize required extension names and count in global variables.
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");

	vkResult = fillInstanceExtensionNames();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVulkanInstance() > fillInstanceExtensionNames() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVulkanInstance() > fillInstanceExtensionNames() Successfull.\n");
	}

	//Fill validation 
	if (bValidation == TRUE)
	{
		vkResult = fillValidationLayerNames();
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "createVulkanInstance() > fillValidationLayerNames() Failed.\n");
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "createVulkanInstance() > fillValidationLayerNames() Successfull.\n");
		}
	}

	//Step 2: Initialize struct VkApplicationInfo.
	VkApplicationInfo vkApplicationInfo;
	memset((void*)&vkApplicationInfo, 0, sizeof(VkApplicationInfo));
	vkApplicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	vkApplicationInfo.pNext = NULL;
	vkApplicationInfo.pApplicationName = gpszAppName;
	vkApplicationInfo.applicationVersion = 1;
	vkApplicationInfo.pEngineName = gpszAppName;
	vkApplicationInfo.engineVersion = 1;
	vkApplicationInfo.apiVersion = VK_API_VERSION_1_3;
	

	//Step 3: Initialize struct VkInstanceCreateInfo, by using information from step 1 and 2
	VkInstanceCreateInfo vkInstanceCreateInfo;
	memset((void*)&vkInstanceCreateInfo, 0, sizeof(VkInstanceCreateInfo));
	vkInstanceCreateInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	vkInstanceCreateInfo.pNext = NULL;
	vkInstanceCreateInfo.pApplicationInfo = &vkApplicationInfo;
	vkInstanceCreateInfo.enabledExtensionCount = enabledInstanceExtensionCount;
	vkInstanceCreateInfo.ppEnabledExtensionNames = enabledInstanceExtensionNames_array;
	if (bValidation == TRUE)
	{
		vkInstanceCreateInfo.enabledLayerCount = enabledValidationLayerCount;
		vkInstanceCreateInfo.ppEnabledLayerNames = enabledValidationLayerNames_array;
	}
	else
	{
		vkInstanceCreateInfo.enabledLayerCount = 0;
		vkInstanceCreateInfo.ppEnabledLayerNames = NULL;
	}

	//Step 4 :Call vkCreateInstance() to get VkInstance in a global variable, and handle error checking
	vkResult = vkCreateInstance(&vkInstanceCreateInfo, NULL, &vkInstance); //NULL - To use by default
	if (vkResult == VK_ERROR_INCOMPATIBLE_DRIVER)
	{
		fprintf(gpFile, "createVulkanInstance() > vkCreateInstance() Failed Due to Incompatible Driver(%d)\n\n", vkResult);
		return(vkResult);
	}
	else if (vkResult == VK_ERROR_EXTENSION_NOT_PRESENT)
	{
		fprintf(gpFile, "createVulkanInstance() > vkCreateInstance() Failed Due to Required Extension Not Present(%d)\n", vkResult);
		return(vkResult);
	}
	else if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVulkanInstance() > vkCreateInstance() Failed Due to Unknown Reason(%d)\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVulkanInstance() > vkCreateInstance() Successfull(%d)\n\n", vkResult);
	}

	//code for validation callbacks
	if (bValidation == TRUE)
	{
		//createValidationCallbackFunction 
		vkResult = createValidationCallbackFunction();
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "createVulkanInstance() > createValidationCallbackFunction() Failed.\n");
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "createVulkanInstance() > createValidationCallbackFunction() Successfull.\n");
		}
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult fillInstanceExtensionNames(void)
{
	//variable declarations
	VkResult vkResult = VK_SUCCESS;
	VkExtensionProperties* vkExtensionProperties_array = NULL;

	// Step 1 Find how many instance extensions are supported by the Vulkan driver of this 
	//version and keep that count in a local variable.
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	uint32_t instanceExtensionCount = 0;
	vkResult = vkEnumerateInstanceExtensionProperties(NULL, &instanceExtensionCount, NULL);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "First call to initialize() > vkEnumerateInstanceExtensionProperties() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "First call to initialize() > vkEnumerateInstanceExtensionProperties() Successfull.\n");
	}

	vkExtensionProperties_array = (VkExtensionProperties*)malloc(sizeof(VkExtensionProperties) * instanceExtensionCount);
	//Here there should be error checking for 'malloc'
	
	//Step 2: Allocate and fill Struct VkExtensionProperties array corresponding to above count.
	vkResult = vkEnumerateInstanceExtensionProperties(NULL, &instanceExtensionCount, vkExtensionProperties_array);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "Second call to initialize() > vkEnumerateInstanceExtensionProperties() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "Second call to initialize() > vkEnumerateInstanceExtensionProperties() Successfull.\n");
	}

	//Step 3: Fill and display a local string array of extension names, obtained from VkExtensionProperties
	char** instanceExtensionNames_array = NULL;
	instanceExtensionNames_array = (char**)malloc(sizeof(char*) * instanceExtensionCount);
	//Here there should be error checking for 'malloc'

	for (uint32_t i = 0; i < instanceExtensionCount; i++)
	{
		instanceExtensionNames_array[i] = (char*)malloc(sizeof(char) * strlen(vkExtensionProperties_array[i].extensionName) + 1);
		memcpy(instanceExtensionNames_array[i], vkExtensionProperties_array[i].extensionName, strlen(vkExtensionProperties_array[i].extensionName) + 1);
		fprintf(gpFile, "FillInstanceExtensionNames() : VulkanInstanceExtensionName = %s\n", instanceExtensionNames_array[i]);
	}

	//Step4: As NOT required henceforth, free the VkExtensionProperties array
	free(vkExtensionProperties_array);
	vkExtensionProperties_array = NULL;

	//Step 5: Find whether above extension names contain our required extensions 
	VkBool32 vulkanSurfaceExtensionFound = VK_FALSE;
	VkBool32 vulkanSurfaceWIN32ExtensionFound = VK_FALSE;
	VkBool32 debugReportExtentionFound = VK_FALSE;

	for (uint32_t i = 0; i < instanceExtensionCount; i++)
	{
		if (strcmp(instanceExtensionNames_array[i], VK_KHR_SURFACE_EXTENSION_NAME) == 0)
		{
			vulkanSurfaceExtensionFound = VK_TRUE;
			enabledInstanceExtensionNames_array[enabledInstanceExtensionCount++] = VK_KHR_SURFACE_EXTENSION_NAME;
		}
		if (strcmp(instanceExtensionNames_array[i], VK_KHR_WIN32_SURFACE_EXTENSION_NAME) == 0)
		{
			vulkanSurfaceWIN32ExtensionFound = VK_TRUE;
			enabledInstanceExtensionNames_array[enabledInstanceExtensionCount++] = VK_KHR_WIN32_SURFACE_EXTENSION_NAME;
		}
		if (strcmp(instanceExtensionNames_array[i], VK_EXT_DEBUG_REPORT_EXTENSION_NAME) == 0)
		{
			debugReportExtentionFound = VK_TRUE;
			if (bValidation == TRUE)
			{
				enabledInstanceExtensionNames_array[enabledInstanceExtensionCount++] = VK_EXT_DEBUG_REPORT_EXTENSION_NAME;
			}
			else
			{
				//array will NOT have entry of VK_EXT_DEBUG_REPORT_EXTENTION_NAME
			}
		}
	}

	//Step 6: As NOT required henceforth, free the local strings array
	for (uint32_t i = 0; i < instanceExtensionCount; i++)
	{
		free(instanceExtensionNames_array[i]);
	}
	free(instanceExtensionNames_array);
	instanceExtensionNames_array = NULL;

	//Step7: Print whether our Vulkan driver supports our required Extensions names or not.
	if (vulkanSurfaceExtensionFound == VK_FALSE)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "fillInstanceExtensionNames() > VK_KHR_SURFACE_EXTENSION_NAME not found.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "fillInstanceExtensionNames() > VK_KHR_SURFACE_EXTENSION_NAME found.\n");
	}

	if (vulkanSurfaceWIN32ExtensionFound == VK_FALSE)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "fillInstanceExtensionNames() > VK_KHR_WIN32_SURFACE_EXTENSION_NAME not found.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "fillInstanceExtensionNames() > VK_KHR_WIN32_SURFACE_EXTENSION_NAME found.\n");
	}

	if (debugReportExtentionFound == VK_FALSE)
	{
		if (bValidation == TRUE)
		{
			vkResult = VK_ERROR_INITIALIZATION_FAILED;
			fprintf(gpFile, "VK_EXT_DEBUG_REPORT_EXTENTION_NAME not found.Validation is OFF\n");
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "fillInstanceExtensionNames() > Validation is OFF\n");
		}
	}
	else
	{
		if (bValidation == TRUE)
		{
			fprintf(gpFile, "fillInstanceExtensionNames() > Validation is On... VK_EXT_DEBUG_REPORT_EXTENTION_NAME Suported.\n");
		}
		else
		{
			fprintf(gpFile, "fillInstanceExtensionNames() > VK_EXT_DEBUG_REPORT_EXTENTION_NAME Suported. But Validation is OFF\n");
		}
	}

	//Step 8 :  Print ONLY supported Extensions names
	for (uint32_t i = 0; i < enabledInstanceExtensionCount; i++)
	{
		fprintf(gpFile, "fillInstanceExtensionNames > enabledVulkanInstanceExtensionName = %s\n", enabledInstanceExtensionNames_array[i]);
	}
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult fillValidationLayerNames(void)
{
	//variable declarations
	VkResult vkResult = VK_SUCCESS;
	uint32_t validationLayerCount = 0;

	//Code
	vkResult = vkEnumerateInstanceLayerProperties(&validationLayerCount, NULL);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "fillValidationLayerNames() > First call to initialize() > vkEnumerateInstanceLayerProperties() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "fillValidationLayerNames() > First call to initialize() > vkEnumerateInstanceLayerProperties() Successfull.\n");
	}

	VkLayerProperties* vkLayerProperties_array = NULL;
	vkLayerProperties_array = (VkLayerProperties*)malloc(sizeof(VkLayerProperties) * validationLayerCount);

	vkResult = vkEnumerateInstanceLayerProperties(&validationLayerCount, vkLayerProperties_array);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "fillValidationLayerNames() > Second call to initialize() > vkEnumerateInstanceLayerProperties() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "fillValidationLayerNames() > Second call to initialize() > vkEnumerateInstanceLayerProperties() Successfull.\n");
	}

	char** validationLayerNames_array = NULL;
	validationLayerNames_array = (char**)malloc(sizeof(char*) * validationLayerCount);

	for (uint32_t i = 0; i < validationLayerCount; i++)
	{
		validationLayerNames_array[i] = (char*)malloc(sizeof(char) * strlen(vkLayerProperties_array[i].layerName) + 1);
		memcpy(validationLayerNames_array[i], vkLayerProperties_array[i].layerName, strlen(vkLayerProperties_array[i].layerName) + 1);
		fprintf(gpFile, "fillValidationLayerNames() : VulkanInstanceLayerName = %s\n", validationLayerNames_array[i]);
	}

	free(vkLayerProperties_array);
	vkLayerProperties_array = NULL;

	//Find whether for 
	VkBool32 validationLayerFound = VK_FALSE;
	for (uint32_t i = 0; i < validationLayerCount; i++)
	{
		if (strcmp(validationLayerNames_array[i], "VK_LAYER_KHRONOS_validation") == 0)
		{
			validationLayerFound = VK_TRUE;
			enabledValidationLayerNames_array[enabledValidationLayerCount++] = "VK_LAYER_KHRONOS_validation";
		}
	}

	for (uint32_t i = 0; i < validationLayerCount; i++)
	{
		free(validationLayerNames_array[i]);
	}

	free(validationLayerNames_array);
	validationLayerNames_array = NULL;

	if (validationLayerFound == VK_FALSE)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "fillValidationLayerNames() > VK_LAYER_KHRONOS_validation not supported.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "fillValidationLayerNames() > VK_LAYER_KHRONOS_validation supported.\n");
	}

	//Print Layer count names
	for (uint32_t i = 0; i < enabledValidationLayerCount; i++)
	{
		fprintf(gpFile, "fillValidationLayerNames() > enabledVulkanValidationLayerCount = %s\n", enabledValidationLayerNames_array[i]);
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createValidationCallbackFunction(void)
{
	//Function prototype
	VKAPI_ATTR VkBool32 VKAPI_CALL debugReportCallback(VkDebugReportFlagsEXT,
		VkDebugReportObjectTypeEXT,
		uint64_t,
		size_t,
		int32_t,
		const char*,
		const char*,
		void*);

	//variable declarations
	VkResult vkResult = VK_SUCCESS;
	PFN_vkCreateDebugReportCallbackEXT vkCreateDebugReportCallbackEXT_fnptr = NULL;

	//Code
	//Get the required function pointers
	vkCreateDebugReportCallbackEXT_fnptr = (PFN_vkCreateDebugReportCallbackEXT)vkGetInstanceProcAddr(vkInstance, "vkCreateDebugReportCallbackEXT");
	if (vkCreateDebugReportCallbackEXT_fnptr == NULL)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "createValidationCallbackFunction() > vkGetInstanceProcAddr() failed to get function pointer for vkCreateDebugReportCallbackEXT.\n");
	}
	else
	{
		fprintf(gpFile, "createValidationCallbackFunction() > vkGetInstanceProcAddr() Succeeded to get function pointer for vkCreateDebugReportCallbackEXT.\n");
	}

	//---------------------------
	vkDestroyDebugReportCallbackEXT_fnptr = (PFN_vkDestroyDebugReportCallbackEXT)vkGetInstanceProcAddr(vkInstance, "vkDestroyDebugReportCallbackEXT");
	if (vkDestroyDebugReportCallbackEXT_fnptr == NULL)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "createValidationCallbackFunction() > vkGetInstanceProcAddr() failed to get function pointer for vkDestroyDebugReportCallbackEXT.\n");
	}
	else
	{
		fprintf(gpFile, "createValidationCallbackFunction() > vkGetInstanceProcAddr() Succeeded to get function pointer for vkDestroyDebugReportCallbackEXT.\n");
	}

	//Get the Vulkan Debug Report Callback Object
	VkDebugReportCallbackCreateInfoEXT vkDebugReportCallbackCreateInfoEXT;
	memset((void*)&vkDebugReportCallbackCreateInfoEXT, 0, sizeof(VkDebugReportCallbackCreateInfoEXT));

	vkDebugReportCallbackCreateInfoEXT.sType = VK_STRUCTURE_TYPE_DEBUG_REPORT_CREATE_INFO_EXT;
	vkDebugReportCallbackCreateInfoEXT.pNext = NULL;
	vkDebugReportCallbackCreateInfoEXT.flags = VK_DEBUG_REPORT_ERROR_BIT_EXT | VK_DEBUG_REPORT_WARNING_BIT_EXT;
	vkDebugReportCallbackCreateInfoEXT.pfnCallback = debugReportCallback;
	vkDebugReportCallbackCreateInfoEXT.pUserData = NULL;

	vkResult = vkCreateDebugReportCallbackEXT_fnptr(vkInstance, &vkDebugReportCallbackCreateInfoEXT, NULL, &vkDebugReportCallbackEXT);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createValidationCallbackFunction() > vkCreateDebugReportCallbackEXT_fnptr() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createValidationCallbackFunction() > vkCreateDebugReportCallbackEXT_fnptr() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult getSupportedSurface(void)
{
	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	VkWin32SurfaceCreateInfoKHR vkWin32SurfaceCreateInfoKHR;
	memset((void*)&vkWin32SurfaceCreateInfoKHR, 0, sizeof(VkWin32SurfaceCreateInfoKHR));
	vkWin32SurfaceCreateInfoKHR.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
	vkWin32SurfaceCreateInfoKHR.pNext = NULL;
	vkWin32SurfaceCreateInfoKHR.flags = 0;
	vkWin32SurfaceCreateInfoKHR.hinstance = (HINSTANCE)GetWindowLongPtr(ghwnd, GWLP_HINSTANCE);
	vkWin32SurfaceCreateInfoKHR.hwnd = ghwnd;

	vkResult = vkCreateWin32SurfaceKHR(vkInstance, &vkWin32SurfaceCreateInfoKHR, NULL, &vkSurfaceKHR);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "getSupportedSurface() > vkCreateWin32SurfaceKHR() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "getSupportedSurface() > vkCreateWin32SurfaceKHR() Successfull.\n");
	}
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");

	return(vkResult);
}

VkResult getPhysicalDevice(void)
{
	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");

	vkResult = vkEnumeratePhysicalDevices(vkInstance, &physicalDeviceCount, NULL);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "getPhysicalDevice() >vkEnumeratePhysicalDevices() - First call - Failed. %d\n", vkResult);
		return(vkResult);
	}
	else if (physicalDeviceCount == 0)
	{
		fprintf(gpFile, "getPhysicalDevice() >vkEnumeratePhysicalDevices() - First call - Resulted in 0 physical devices. \n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "getPhysicalDevice() >vkEnumeratePhysicalDevices() - First call - Successfull.\n");
	}


	vkPhysicalDevice_array = (VkPhysicalDevice*)malloc(sizeof(VkPhysicalDevice) * physicalDeviceCount);
	//Here there should be error checking for malloc()

	vkResult = vkEnumeratePhysicalDevices(vkInstance, &physicalDeviceCount, vkPhysicalDevice_array);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "getPhysicalDevice() >vkEnumeratePhysicalDevices() - Second call - Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "getPhysicalDevice() >vkEnumeratePhysicalDevices() - Second call - Successfull.\n");
	}

	//Step 5 of algorythm
	VkBool32 bFound = VK_FALSE;

	for (uint32_t i = 0; i < physicalDeviceCount; i++)
	{
		uint32_t qCount = UINT32_MAX;
		vkGetPhysicalDeviceQueueFamilyProperties(vkPhysicalDevice_array[i], &qCount, NULL);
		VkQueueFamilyProperties* vkQueueFamilyProperties_array = NULL;
		vkQueueFamilyProperties_array = (VkQueueFamilyProperties*)malloc(sizeof(VkQueueFamilyProperties) * qCount);
		//Here there should be error checking for malloc()
		//Step 5 d]
		vkGetPhysicalDeviceQueueFamilyProperties(vkPhysicalDevice_array[i], &qCount, vkQueueFamilyProperties_array);
		VkBool32 *isQueueSurfaceSupported_array = NULL;
		isQueueSurfaceSupported_array = (VkBool32*)malloc(sizeof(VkBool32) * qCount);
		for (uint32_t j = 0; j < qCount; j++)
		{
			vkGetPhysicalDeviceSurfaceSupportKHR(vkPhysicalDevice_array[i], j, vkSurfaceKHR, &isQueueSurfaceSupported_array[j]);
		}
		//Step 5 g]
		for (uint32_t j = 0; j < qCount; j++)
		{
			if (vkQueueFamilyProperties_array[j].queueFlags & VK_QUEUE_GRAPHICS_BIT)
			{
				//..1
				if (isQueueSurfaceSupported_array[j] == VK_TRUE)
				{
					vkPhysicalDevice_selected = vkPhysicalDevice_array[i];
					graphicsQueueFamilyIndex_selected = j;
					bFound = VK_TRUE;
					break;
				}
			}
		}

		if (isQueueSurfaceSupported_array)
		{
			free(isQueueSurfaceSupported_array);
			isQueueSurfaceSupported_array = NULL;
			fprintf(gpFile, "getPhysicalDevice() > Succeeded to free() > isQueueSurfaceSupported_array \n");
		}

		if (vkQueueFamilyProperties_array)
		{
			free(vkQueueFamilyProperties_array);
			vkQueueFamilyProperties_array = NULL;
			fprintf(gpFile, "getPhysicalDevice() > Succeeded to free() > vkQueueFamilyProperties_array\n");
		}

		if (bFound == VK_TRUE)
			break;
	}
	
	if (bFound == VK_TRUE)
	{
		fprintf(gpFile, "getPhysicalDevice() > Succeeded to select Required PhysicalDevice with graphics enabled.\n\n");
	}
	else
	{
		if (vkPhysicalDevice_array)
		{
			free(vkPhysicalDevice_array);
			vkPhysicalDevice_array = NULL;
			fprintf(gpFile, "getPhysicalDevice() > Succeeded to free() > vkPhysicalDevice_array .\n\n");
		}
		fprintf(gpFile, "getPhysicalDevice() > Failed to select Required PhysicalDevice with graphics enabled.\n\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}


	//Step 7 = memset the global VkPhysicalDeviceMemoryProperty structure.
	memset((void*)&vkPhysicalDeviceMemoryProperties, 0, sizeof(VkPhysicalDeviceMemoryProperties));

	//step 8 = Initialize above structure with vkGetPhysicalDeviceMemoryProperties()
	vkGetPhysicalDeviceMemoryProperties(vkPhysicalDevice_selected, &vkPhysicalDeviceMemoryProperties);

	//Step 9 = Declare a local structure variable VkPhysicalDeviceFeatures, memset it and initialize it
	//by calling vkGetPhysicalDeviceFeatures()
	VkPhysicalDeviceFeatures vkPhysicalDeviceFeatures;
	memset((void*)&vkPhysicalDeviceFeatures, 0, sizeof(VkPhysicalDeviceFeatures));
	vkGetPhysicalDeviceFeatures(vkPhysicalDevice_selected, &vkPhysicalDeviceFeatures);
	if (vkPhysicalDeviceFeatures.tessellationShader)
	{
		fprintf(gpFile, "getPhysicalDevice() > vkGetPhysicalDeviceFeatures() > tessellationShader supported\n\n");
	}
	else
	{
		fprintf(gpFile, "getPhysicalDevice() > vkGetPhysicalDeviceFeatures() > tessellationShader NOT supported\n\n");
	}

	if (vkPhysicalDeviceFeatures.geometryShader)
	{
		fprintf(gpFile, "getPhysicalDevice() > vkGetPhysicalDeviceFeatures() > geometryShader supported\n\n");
	}
	else
	{
		fprintf(gpFile, "getPhysicalDevice() > vkGetPhysicalDeviceFeatures() > geometryShader NOT supported\n\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult printVkInfo(void)
{
	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	fprintf(gpFile, "\n**************************** \n Print Vulkan Info \n******************************** \n\n");
	for(uint32_t i = 0; i < physicalDeviceCount; i++)
	{
		VkPhysicalDeviceProperties vkPhysicalDeviceProperties;
		memset((void*)&vkPhysicalDeviceProperties, 0, sizeof(VkPhysicalDeviceProperties));
		vkGetPhysicalDeviceProperties(vkPhysicalDevice_array[i], &vkPhysicalDeviceProperties);
		uint32_t majorVersion = VK_API_VERSION_MAJOR(vkPhysicalDeviceProperties.apiVersion);
		uint32_t minorVersion = VK_API_VERSION_MINOR(vkPhysicalDeviceProperties.apiVersion);
		uint32_t patchVersion = VK_API_VERSION_PATCH(vkPhysicalDeviceProperties.apiVersion);
		// APIVersion ---- Step - 
		fprintf(gpFile, "APIVersion = %d.%d.%d\n", majorVersion, minorVersion, patchVersion);
		fprintf(gpFile, "DeviceName = %s\n", vkPhysicalDeviceProperties.deviceName);
		
		// Device Type
		switch (vkPhysicalDeviceProperties.deviceType)
		{
		case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
			fprintf(gpFile, "Device Type = IntegratedGPU(iGPU)\n");
			break;
		case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
			fprintf(gpFile, "Device Type = DiscreteGPU(dGPU)\n");
			break;
		case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
			fprintf(gpFile, "Device Type = VirtualGPU(vGPU)\n");
			break;
		case VK_PHYSICAL_DEVICE_TYPE_CPU:
			fprintf(gpFile, "Device Type = CPU\n");
			break;
		case VK_PHYSICAL_DEVICE_TYPE_OTHER:
			fprintf(gpFile, "Device Type = Other\n");
			break;
		default:
			fprintf(gpFile, "Device Type = Unknown\n");
			break;
		}

		//Vendor ID
		fprintf(gpFile, "Vendor ID = 0x%04x\n", vkPhysicalDeviceProperties.vendorID);

		//Device ID
		fprintf(gpFile, "Device ID = 0x%04x\n", vkPhysicalDeviceProperties.deviceID);
	}

	//Free global physical device array.
	if (vkPhysicalDevice_array)
	{
		free(vkPhysicalDevice_array);
		vkPhysicalDevice_array = NULL;
		fprintf(gpFile, "printVkInfo() > Succeeded to free() > vkPhysicalDevice_array .\n\n");
	}
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult fillDeviceExtensionNames(void)
{
	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	// Step 1 Find how many instance extensions are supported by the Vulkan driver of this 
	//version and keep that count in a local variable.
	uint32_t deviceExtensionCount = 0;

	//1: Which layer's extension you want - Name of the layer
	//2: 
	//3: Array of extension-property
	vkResult = vkEnumerateDeviceExtensionProperties(vkPhysicalDevice_selected, NULL, &deviceExtensionCount, NULL);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "First call to initialize() > vkEnumerateDeviceExtensionProperties() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "First call to initialize() > vkEnumerateDeviceExtensionProperties() Successfull.\n");
		fprintf(gpFile, "\n\n**** === DeviceExtensionCount = %d.\n\n", deviceExtensionCount);
	}

	VkExtensionProperties* vkExtensionProperties_array = NULL;
	vkExtensionProperties_array = (VkExtensionProperties*)malloc(sizeof(VkExtensionProperties) * deviceExtensionCount);
	//Here there should be error checking for 'malloc'

	//Step 2: Allocate and fill Struct VkExtensionProperties array corresponding to above count.
	vkResult = vkEnumerateDeviceExtensionProperties(vkPhysicalDevice_selected, NULL, &deviceExtensionCount, vkExtensionProperties_array);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "Second call to initialize() > vkEnumerateDeviceExtensionProperties() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "Second call to initialize() > vkEnumerateDeviceExtensionProperties() Successfull.\n");
	}

	//Step 3: Fill and display a local string array of extension names, obtained from VkExtensionProperties
	char** deviceExtensionNames_array = NULL;
	deviceExtensionNames_array = (char**)malloc(sizeof(char*) * deviceExtensionCount);
	//Here there should be error checking for 'malloc'

	for (uint32_t i = 0; i < deviceExtensionCount; i++)
	{
		deviceExtensionNames_array[i] = (char*)malloc(sizeof(char) * strlen(vkExtensionProperties_array[i].extensionName) + 1);
		memcpy(deviceExtensionNames_array[i], vkExtensionProperties_array[i].extensionName, strlen(vkExtensionProperties_array[i].extensionName) + 1);
		fprintf(gpFile, "FillDeviceExtensionNames() : VulkanDeviceExtensionName = %s\n", deviceExtensionNames_array[i]);
	}

	//Step4: As NOT required henceforth, free the VkExtensionProperties array
	free(vkExtensionProperties_array);
	vkExtensionProperties_array = NULL;

	//Step 5: Find whether above extension names contain our required two extensions 
	VkBool32 vulkanSwapchainExtensionFound = VK_FALSE;
	for (uint32_t i = 0; i < deviceExtensionCount; i++)
	{
		if (strcmp(deviceExtensionNames_array[i], VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0)
		{
			vulkanSwapchainExtensionFound = VK_TRUE;
			enabledDeviceExtensionNames_array[enabledDeviceExtensionCount++] = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
		}
	}

	//Step 6: As NOT required henceforth, free the local strings array
	for (uint32_t i = 0; i < deviceExtensionCount; i++)
	{
		free(deviceExtensionNames_array[i]);
	}
	free(deviceExtensionNames_array);
	deviceExtensionNames_array = NULL;

	//Step7: Print whether our Vulkan driver supports our required Extensions names or not.
	if (vulkanSwapchainExtensionFound == VK_FALSE)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "VK_KHR_SWAPCHAIN_EXTENSION_NAME not found.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "VK_KHR_SWAPCHAIN_EXTENSION_NAME found.\n");
	}

	//Step 8 :  Print ONLY supported Extensions names
	for (uint32_t i = 0; i < enabledDeviceExtensionCount; i++)
	{
		fprintf(gpFile, "fillDeviceExtensionNames > enabledVulkanDeviceExtensionName = %s\n\n", enabledDeviceExtensionNames_array[i]);
	}
	return(vkResult);
}

VkResult createVulkanDevice(void)
{
	//Functions declarations
	VkResult fillDeviceExtensionNames(void);

	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//----------- Fill Device Extension
	vkResult = fillDeviceExtensionNames();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVulkanDevice() > fillDeviceExtensionNames() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVulkanDevice() > fillDeviceExtensionNames() Successfull.\n");
	}

	//Newly added code ****************************** {
	float queuePriorities[1];
	queuePriorities[0] = 0.0f;

	VkDeviceQueueCreateInfo vkDeviceQueueCreateInfo;
	memset((void*)&vkDeviceQueueCreateInfo, 0, sizeof(VkDeviceQueueCreateInfo));

	vkDeviceQueueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
	vkDeviceQueueCreateInfo.pNext = NULL;
	vkDeviceQueueCreateInfo.flags = 0;
	vkDeviceQueueCreateInfo.queueFamilyIndex = graphicsQueueFamilyIndex_selected;
	vkDeviceQueueCreateInfo.queueCount = 1;
	vkDeviceQueueCreateInfo.pQueuePriorities = queuePriorities;

	//Newly added code ****************************** }
	
	// Initialize VkDeviceCreateInfo structure

	VkDeviceCreateInfo vkDeviceCreateInfo;
	memset((void*)&vkDeviceCreateInfo, 0, sizeof(VkDeviceCreateInfo));

	vkDeviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	vkDeviceCreateInfo.pNext = NULL;
	vkDeviceCreateInfo.flags = 0;
	vkDeviceCreateInfo.enabledExtensionCount = enabledDeviceExtensionCount;
	vkDeviceCreateInfo.ppEnabledExtensionNames = enabledDeviceExtensionNames_array;
	vkDeviceCreateInfo.enabledLayerCount = 0;
	vkDeviceCreateInfo.ppEnabledLayerNames = NULL;
	vkDeviceCreateInfo.pEnabledFeatures = NULL;
	vkDeviceCreateInfo.queueCreateInfoCount = 1;
	vkDeviceCreateInfo.pQueueCreateInfos = &vkDeviceQueueCreateInfo;

	vkResult = vkCreateDevice(vkPhysicalDevice_selected, &vkDeviceCreateInfo, NULL, &vkDevice);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVulkanDevice() > vkCreateDevice() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVulkanDevice() > vkCreateDevice() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

void getDeviceQueue(void)
{
	//Variables

	//Functions Prototypes

	//Code
	vkGetDeviceQueue(vkDevice, graphicsQueueFamilyIndex_selected, 0, &vkQueue);
	if (vkQueue == VK_NULL_HANDLE)
	{
		fprintf(gpFile, "getDeviceQueue() > vkGetDeviceQueue() gave NULL.\n");
	}
	else
	{
		fprintf(gpFile, "getDeviceQueue() > vkGetDeviceQueue()  Successfull.\n");
	}
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
}

VkResult getPhysicalDeviceSurfaceFormatAndColorSpace(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Get the count of supported color formats
	uint32_t formatCount = 0;
	vkResult = vkGetPhysicalDeviceSurfaceFormatsKHR(vkPhysicalDevice_selected, vkSurfaceKHR, &formatCount, NULL);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "First call to getPhysicalDeviceSurfaceFormatAndColorSpace() > vkGetPhysicalDeviceSurfaceFormatsKHR() Failed.\n");
		return(vkResult);
	}
	else if(vkResult == 0)
	{
		fprintf(gpFile, "First call to getPhysicalDeviceSurfaceFormatAndColorSpace() > vkGetPhysicalDeviceSurfaceFormatsKHR() is 0.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
	}
	else
	{
		fprintf(gpFile, "First call to getPhysicalDeviceSurfaceFormatAndColorSpace() > vkGetPhysicalDeviceSurfaceFormatsKHR() Successfull.\n");
	}

	//Declare and allocate VkSurfaceFormatKHR array
	VkSurfaceFormatKHR* vkSurfaceFormatKHR_array = (VkSurfaceFormatKHR*)malloc(formatCount * sizeof(VkSurfaceFormatKHR*));

	//Filling the array
	vkResult = vkGetPhysicalDeviceSurfaceFormatsKHR(vkPhysicalDevice_selected, vkSurfaceKHR, &formatCount, vkSurfaceFormatKHR_array);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "Second call to getPhysicalDeviceSurfaceFormatAndColorSpace() > vkGetPhysicalDeviceSurfaceFormatsKHR() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "Second call to getPhysicalDeviceSurfaceFormatAndColorSpace() > vkGetPhysicalDeviceSurfaceFormatsKHR() Successfull.\n");
	}

	//decide the surface color format, and color space. First Color Format
	if (formatCount == 1 && vkSurfaceFormatKHR_array[0].format == VK_FORMAT_UNDEFINED)
	{
		vkFormat_color = VK_FORMAT_B8G8R8A8_UNORM;
	}
	else
	{
		vkFormat_color = vkSurfaceFormatKHR_array[0].format;
	}

	//decide the surface Color space 
	vkColorSpaceKHR = vkSurfaceFormatKHR_array[0].colorSpace;

	if (vkSurfaceFormatKHR_array)
	{
		free(vkSurfaceFormatKHR_array);
		vkSurfaceFormatKHR_array = NULL;
		fprintf(gpFile, "vkSurfaceFormatKHR_array is Freed.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult getPhysicalDevicePresentMode(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	uint32_t presentModesCount = 0;
	// retrieve the count of supported PresentationModes.
	vkResult = vkGetPhysicalDeviceSurfacePresentModesKHR(vkPhysicalDevice_selected, vkSurfaceKHR, &presentModesCount, NULL);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "First call to getPhysicalDevicePresentMode() > vkGetPhysicalDeviceSurfacePresentModesKHR() Failed.\n");
		return(vkResult);
	}
	else if (presentModesCount == 0)
	{
		fprintf(gpFile, "First call to getPhysicalDevicePresentMode() > vkGetPhysicalDeviceSurfacePresentModesKHR() is 0.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
	}
	else
	{
		fprintf(gpFile, "First call to getPhysicalDevicePresentMode() > vkGetPhysicalDeviceSurfacePresentModesKHR() Successfull.\n");
	}
	
	//Declare and allocate VkSurfaceFormatKHR array
	VkPresentModeKHR* vkPresentModeKHR_array = (VkPresentModeKHR*)malloc(presentModesCount * sizeof(VkPresentModeKHR*));

	//Filling the array
	vkResult = vkGetPhysicalDeviceSurfacePresentModesKHR(vkPhysicalDevice_selected, vkSurfaceKHR, &presentModesCount, vkPresentModeKHR_array);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "Second call to getPhysicalDevicePresentMode() > vkGetPhysicalDeviceSurfacePresentModesKHR() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "Second call to getPhysicalDevicePresentMode() > vkGetPhysicalDeviceSurfacePresentModesKHR() Successfull.\n");
	}

	//Decide presentation mode
	for (uint32_t i = 0; i < presentModesCount; i++)
	{
		if (vkPresentModeKHR_array[i] == VK_PRESENT_MODE_MAILBOX_KHR)
		{
			vkPresentModeKHR = VK_PRESENT_MODE_MAILBOX_KHR;
			break;
		}
	}

	if (vkPresentModeKHR != VK_PRESENT_MODE_MAILBOX_KHR)
	{
		vkPresentModeKHR = VK_PRESENT_MODE_FIFO_KHR;
		fprintf(gpFile, "Obtained FIFO Present Mode.\n");
	}
	else
	{
		fprintf(gpFile, "Obtained Mailbox Present Mode.\n");
	}

	if (vkPresentModeKHR_array)
	{
		free(vkPresentModeKHR_array);
		vkPresentModeKHR_array = NULL;
		fprintf(gpFile, "vkPresentModeKHR_array is Freed.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createSwapchain(VkBool32 vsync)//vsync = vertical sync
{
	//Functions prototypes
	VkResult getPhysicalDeviceSurfaceFormatAndColorSpace(void);
	VkResult getPhysicalDevicePresentMode(void);

	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//----------- ColorFormat and Color space - 01
	vkResult = getPhysicalDeviceSurfaceFormatAndColorSpace();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createSwapchain() > getPhysicalDeviceSurfaceFormatAndColorSpace() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createSwapchain() > getPhysicalDeviceSurfaceFormatAndColorSpace() Successfull.\n");
	}

	// - 02 Get physical device surface capabilities by using Vulkan API vkGetPhysicalDeviceSurfaceCapabilitiesKHR(), 
	// and accordingly, initialize, VkSurfaceCapabilitiesKHR structure.
	VkSurfaceCapabilitiesKHR vkSurfaceCapabilitiesKHR;
	memset((void*)&vkSurfaceCapabilitiesKHR, 0, sizeof(VkSurfaceCapabilitiesKHR));
	vkResult = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(vkPhysicalDevice_selected, vkSurfaceKHR, &vkSurfaceCapabilitiesKHR);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createSwapchain() > vkGetPhysicalDeviceSurfaceCapabilitiesKHR() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createSwapchain() > vkGetPhysicalDeviceSurfaceCapabilitiesKHR() Successfull.\n");
	}

	// - 03 -By using minImageCount and maxImageCount members of above structure, decide desired image count of swapchain.
	uint32_t testingNumberOfSwapchainImages = vkSurfaceCapabilitiesKHR.minImageCount + 1;
	uint32_t desiredNumberOfSwapchainImages = 0;
	if (vkSurfaceCapabilitiesKHR.maxImageCount > 0 && vkSurfaceCapabilitiesKHR.maxImageCount < testingNumberOfSwapchainImages)
	{
		desiredNumberOfSwapchainImages = vkSurfaceCapabilitiesKHR.maxImageCount;
	}
	else
	{
		desiredNumberOfSwapchainImages = vkSurfaceCapabilitiesKHR.minImageCount;
	}

	//04. decide imageWidth, and imageHeight of swapchain.
	memset((void*)&vkExtent2D_swapchain, 0, sizeof(VkExtent2D));
	if (vkSurfaceCapabilitiesKHR.currentExtent.width != UINT32_MAX)
	{
		vkExtent2D_swapchain.width = vkSurfaceCapabilitiesKHR.currentExtent.width;
		vkExtent2D_swapchain.height = vkSurfaceCapabilitiesKHR.currentExtent.height;
		fprintf(gpFile, "createSwapchain() - in if() :Swapchain image width x height = %d x %d \n", 
			vkExtent2D_swapchain.width, vkExtent2D_swapchain.height);
	}
	else
	{
		//if surface size is already defined, then swapchain image size MUST match with it.
		VkExtent2D vkExtent2D;
		memset((void*)&vkExtent2D, 0, sizeof(VkExtent2D));
		vkExtent2D.width = (uint32_t)winWidth;
		vkExtent2D.height = (uint32_t)winHeight;
		vkExtent2D_swapchain.width = glm::max(vkSurfaceCapabilitiesKHR.minImageExtent.width,
			glm::min(vkSurfaceCapabilitiesKHR.maxImageExtent.width, vkExtent2D.width));
		vkExtent2D_swapchain.height = glm::max(vkSurfaceCapabilitiesKHR.minImageExtent.height,
			glm::min(vkSurfaceCapabilitiesKHR.maxImageExtent.height, vkExtent2D.height));
		fprintf(gpFile, "createSwapchain() - in else() :Swapchain image width x height = %d x %d \n",
			vkExtent2D_swapchain.width, vkExtent2D_swapchain.height);
	}
		
	// - 05-Set swapchain image usage flags.
	VkImageUsageFlags vkImageUsageFlags = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;

	// - 06-we can decide whether to preTransform or not the swapchain images.Pretransform also includes flipping of images
	VkSurfaceTransformFlagBitsKHR vkSurfaceTransformFlagBitsKHR;
	if (vkSurfaceCapabilitiesKHR.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR)
	{
		vkSurfaceTransformFlagBitsKHR = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
	}
	else
	{
		vkSurfaceTransformFlagBitsKHR = vkSurfaceCapabilitiesKHR.currentTransform;
	}

	// 07- PresentationMode - Get presentation mode for swapchain images
	vkResult = getPhysicalDevicePresentMode();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createSwapchain() > getPhysicalDevicePresentMode() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createSwapchain() > getPhysicalDevicePresentMode() Successfull.\n");
	}

	// 08 - According to above data, declare, memset and initialize VkSwapchainCreateInfo structure
	VkSwapchainCreateInfoKHR vkSwapchainCreateInfoKHR;
	memset((void*)&vkSwapchainCreateInfoKHR, 0, sizeof(VkSwapchainCreateInfoKHR));

	vkSwapchainCreateInfoKHR.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
	vkSwapchainCreateInfoKHR.pNext = NULL;
	vkSwapchainCreateInfoKHR.flags = 0;
	vkSwapchainCreateInfoKHR.surface = vkSurfaceKHR;
	vkSwapchainCreateInfoKHR.minImageCount = desiredNumberOfSwapchainImages;
	vkSwapchainCreateInfoKHR.imageFormat = vkFormat_color;
	vkSwapchainCreateInfoKHR.imageColorSpace = vkColorSpaceKHR;
	vkSwapchainCreateInfoKHR.imageExtent.width = vkExtent2D_swapchain.width;
	vkSwapchainCreateInfoKHR.imageExtent.height = vkExtent2D_swapchain.height;
	vkSwapchainCreateInfoKHR.imageUsage = vkImageUsageFlags;
	vkSwapchainCreateInfoKHR.preTransform = vkSurfaceTransformFlagBitsKHR;
	vkSwapchainCreateInfoKHR.imageArrayLayers = 1;//How many layers?This is the array of layers.
	vkSwapchainCreateInfoKHR.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;//images are to be or not shared across queues.
	vkSwapchainCreateInfoKHR.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
	vkSwapchainCreateInfoKHR.presentMode = vkPresentModeKHR;
	vkSwapchainCreateInfoKHR.clipped = VK_TRUE;

	vkResult = vkCreateSwapchainKHR(vkDevice, &vkSwapchainCreateInfoKHR, NULL, &vkSwapchainKHR);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createSwapchain() > vkCreateSwapchainKHR() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createSwapchain() > vkCreateSwapchainKHR() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createImagesAndImageViews(void)
{
	//Functions prototypes --- For Depth
	VkResult getSupportedDepthFormat(void);

	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01 - Get SwapchainImage count in a global variable, using vkGetSwapchainImagesKHR() API.
	vkResult = vkGetSwapchainImagesKHR(vkDevice, vkSwapchainKHR, &swapchainImageCount, NULL);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "First call to createImagesAndImageViews() > vkGetSwapchainImagesKHR() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else if (swapchainImageCount == 0)
	{
		fprintf(gpFile, "First call to createImagesAndImageViews() > vkGetSwapchainImagesKHR()  is 0.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
	}
	else
	{
		fprintf(gpFile, "First call to createImagesAndImageViews() > vkGetSwapchainImagesKHR()  Successfull.\n");
		fprintf(gpFile, "vkGetSwapchainImagesKHR()  Gives image count  =  %d\n", swapchainImageCount);
	}

	//02. Declare a global VkImage type array and allocate it to the size of SwapchainImageCount using malloc().
	swapchainImage_array = (VkImage*)malloc(sizeof(VkImage) * swapchainImageCount);

	//03. Now call the same function again from step 01, and fill this array.
	vkResult = vkGetSwapchainImagesKHR(vkDevice, vkSwapchainKHR, &swapchainImageCount, swapchainImage_array);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "Second call to createImagesAndImageViews() > vkGetSwapchainImagesKHR() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "Second call to createImagesAndImageViews() > vkGetSwapchainImagesKHR()  Successfull.\n");
		fprintf(gpFile, "vkGetSwapchainImagesKHR()  Gives image count  =  %d\n", swapchainImageCount);
	}

	//04. Declare another global array, of type VkImageView, and allocate it to the size of SwapchainImage Count.
	swapchainImageView_array = (VkImageView*)malloc(sizeof(VkImageView*) * swapchainImageCount);

	//05. Declare and initialize VkImageViewCreateInfo struct, except its ".image" member for now.
	VkImageViewCreateInfo vkImageViewCreateInfo;
	memset((void*)&vkImageViewCreateInfo, 0, sizeof(VkImageViewCreateInfo));
	vkImageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	vkImageViewCreateInfo.pNext = NULL;
	vkImageViewCreateInfo.flags = 0;
	vkImageViewCreateInfo.format = vkFormat_color;
	vkImageViewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_R;
	vkImageViewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_G;
	vkImageViewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_B;
	vkImageViewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_A;
	vkImageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	vkImageViewCreateInfo.subresourceRange.baseMipLevel = 0;
	vkImageViewCreateInfo.subresourceRange.levelCount = 1;
	vkImageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
	vkImageViewCreateInfo.subresourceRange.layerCount = 1;
	vkImageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;

	//06. Now, start a loop for Swapchain image count, and inside this loop, initialize above ".image" member to
	//the SwapchainImage Array Index we obtained earlier, and then call vkCreateImageView() API, to fill
	//above ImageView array.
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkImageViewCreateInfo.image = swapchainImage_array[i];
		vkResult = vkCreateImageView(vkDevice, &vkImageViewCreateInfo, NULL, &swapchainImageView_array[i]);
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "createImagesAndImageViews() > vkCreateImageView() Failed for iteration %d. (%d)\n", i, vkResult);
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "createImagesAndImageViews() > vkCreateImageView()  Successfull  for iteration %d.\n", i);
		}
	}

	//========================= FOR DEPTH IMAGE 
	vkResult = getSupportedDepthFormat();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > getSupportedDepthFormat() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > getSupportedDepthFormat()  Successfull.\n");
	}

	//For depth image, initialize VkImageCreateInfo.
	VkImageCreateInfo vkImageCreateInfo;
	memset((void*)&vkImageCreateInfo, 0, sizeof(VkImageCreateInfo));

	vkImageCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	vkImageCreateInfo.pNext = NULL;
	vkImageCreateInfo.flags = 0;
	vkImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;
	vkImageCreateInfo.format = vkFormat_depth;
	vkImageCreateInfo.extent.width = winWidth;//Validation on MAC... Swapchain2DExtent width expected
	vkImageCreateInfo.extent.height = winHeight;//Validation on MAC... Swapchain2DExtent height expected
	vkImageCreateInfo.extent.depth = 1;
	vkImageCreateInfo.mipLevels = 1;
	vkImageCreateInfo.arrayLayers = 1;
	vkImageCreateInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	vkImageCreateInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
	vkImageCreateInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;

	vkResult = vkCreateImage(vkDevice, &vkImageCreateInfo, NULL, &vkImage_depth);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkCreateImage() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkCreateImage()  Successfull.\n");
	}

	//Memory requirements for depth image
	VkMemoryRequirements vkMemoryRequirements;
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetImageMemoryRequirements(vkDevice, vkImage_depth, &vkMemoryRequirements);

	//To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	VkMemoryAllocateInfo vkMemoryAllocateInfo;
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &vkDeviceMemory_depth);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkAllocateMemory() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkAllocateMemory() Successfull.\n");
	}

	//Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindImageMemory(vkDevice, vkImage_depth, vkDeviceMemory_depth, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkBindImageMemory() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkBindImageMemory() Successfull.\n");
	}

	//Create ImageView for above depth imagel
	memset((void*)&vkImageViewCreateInfo, 0, sizeof(VkImageViewCreateInfo));
	vkImageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	vkImageViewCreateInfo.pNext = NULL;
	vkImageViewCreateInfo.flags = 0;
	vkImageViewCreateInfo.format = vkFormat_depth;
	vkImageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
	vkImageViewCreateInfo.subresourceRange.baseMipLevel = 0;
	vkImageViewCreateInfo.subresourceRange.levelCount = 1;
	vkImageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
	vkImageViewCreateInfo.subresourceRange.layerCount = 1;
	vkImageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	vkImageViewCreateInfo.image = vkImage_depth;

	vkResult = vkCreateImageView(vkDevice, &vkImageViewCreateInfo, NULL, &vkImageView_depth);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkCreateImageView() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkCreateImageView() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

//-- - For Depth
VkResult getSupportedDepthFormat(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	VkFormat vkFormat_depth_array[] =
	{
		VK_FORMAT_D32_SFLOAT_S8_UINT,//32bit depth, data is supposed to be signed float, with 8bit format
		VK_FORMAT_D32_SFLOAT,
		VK_FORMAT_D24_UNORM_S8_UINT,
		VK_FORMAT_D16_UNORM_S8_UINT,
		VK_FORMAT_D16_UNORM
	};

	for (uint32_t i = 0; i < sizeof(vkFormat_depth_array) / sizeof(vkFormat_depth_array[0]); i++)
	{
		VkFormatProperties vkFormatProperties;
		memset((void*)&vkFormatProperties, 0, sizeof(VkFormatProperties));

		vkGetPhysicalDeviceFormatProperties(vkPhysicalDevice_selected, vkFormat_depth_array[i], &vkFormatProperties);
		if (vkFormatProperties.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT)
		{
			vkFormat_depth = vkFormat_depth_array[i];
			vkResult = VK_SUCCESS;
			break;
		}
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}


VkResult createCommandPool(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01. Declare and initialize VkCommandPoolCreateInfo structure.
	VkCommandPoolCreateInfo vkCommandPoolCreateInfo;
	memset((void*)&vkCommandPoolCreateInfo, 0, sizeof(VkCommandPoolCreateInfo));
	vkCommandPoolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	vkCommandPoolCreateInfo.pNext = NULL;
	vkCommandPoolCreateInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
	vkCommandPoolCreateInfo.queueFamilyIndex = graphicsQueueFamilyIndex_selected;
	
	//02. Call vkCreateCommandPool() API to create the command pool.
	vkResult = vkCreateCommandPool(vkDevice, &vkCommandPoolCreateInfo, NULL, &vkCommandPool);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createCommandPool() >vkCreateCommandPool() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createCommandPool() >vkCreateCommandPool() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createCommandBuffers(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01. Declare and initialize struct VkCommandBufferAllocateInfo. The number of command buffers are conventionally equal 
	// to the number of swapchain images.
	VkCommandBufferAllocateInfo vkCommandBufferAllocateInfo;
	memset((void*)&vkCommandBufferAllocateInfo, 0, sizeof(VkCommandBufferAllocateInfo));
	vkCommandBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	vkCommandBufferAllocateInfo.pNext = NULL;
	vkCommandBufferAllocateInfo.commandPool = vkCommandPool;
	vkCommandBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	vkCommandBufferAllocateInfo.commandBufferCount = 1;

	//02. Declare a command buffer array globally and allocate it to the size of swapchainImageCount.
	vkCommandBuffer_array = (VkCommandBuffer*)malloc(sizeof(VkCommandBuffer) * swapchainImageCount);

	//03. In a loop, which is equal to swapchainImageCount, allocate each command buffer in	above array, by using 
	// vkAllocateCommandBuffers()API.Remember, at the time of allocation all buffers are going to be empty, later we 
	// will record graphics or compute commands in them.
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkResult = vkAllocateCommandBuffers(vkDevice, &vkCommandBufferAllocateInfo, &vkCommandBuffer_array[i]);
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "createCommandBuffers() > vkAllocateCommandBuffers() Failed for iteration %d. (%d)\n", i, vkResult);
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "createCommandBuffers() > vkAllocateCommandBuffers() Successfull  for iteration %d.\n", i);
		}
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createVertexBuffer()
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//Code
	
	//03-Implement this user defined function, inside it first declare our triangle's position array.
	float cube_position[] =
	{
		// Front face     
		1.0f, 1.0f, 1.0f,
		-1.0f, 1.0f, 1.0f,
		-1.0f, -1.0f, 1.0f,

		1.0f, 1.0f, 1.0f,
		-1.0f, -1.0f, 1.0f,
		1.0f, -1.0f, 1.0f,

		// Right face 
		1.0f, 1.0f, -1.0f,
		1.0f, 1.0f, 1.0f,
		1.0f, -1.0f, 1.0f,

		1.0f, 1.0f, -1.0f,
		1.0f, -1.0f, 1.0f,
		1.0f, -1.0f, -1.0f,

		// Back face
		1.0f, 1.0f, -1.0f,
		-1.0f, 1.0f, -1.0f,
		-1.0f, -1.0f, -1.0f,

		1.0f, 1.0f, -1.0f,
		-1.0f, -1.0f, -1.0f,
		1.0f, -1.0f, -1.0f,

		// Left face 
		-1.0f, 1.0f, 1.0f,
		-1.0f, 1.0f, -1.0f,
		-1.0f, -1.0f, -1.0f,

		-1.0f, 1.0f, 1.0f,
		-1.0f, -1.0f, -1.0f,
		-1.0f, -1.0f, 1.0f,

		// Top face 
		1.0f, 1.0f, -1.0f,
		-1.0f, 1.0f, -1.0f,
		-1.0f, 1.0f, 1.0f,

		1.0f, 1.0f, -1.0f,
		-1.0f, 1.0f, 1.0f,
		1.0f, 1.0f, 1.0f,

		// Bottom face 
		1.0f, -1.0f, 1.0f,
		-1.0f, -1.0f, 1.0f,
		-1.0f, -1.0f, -1.0f,

		1.0f, -1.0f, 1.0f,
		-1.0f, -1.0f, -1.0f,
		1.0f, -1.0f, -1.0f
	};

	float cube_texcoords[] =
	{
		// SIDE 1 ( TOP )
		+0.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +0.0f,

		+1.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +1.0f,

		// SIDE 2 ( BOTTOM )
		+0.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +0.0f,

		+1.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +1.0f,

		// SIDE 3 ( FRONT )
		+0.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +0.0f,

		+1.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +1.0f,

		// SIDE 4 ( BACK )
		+0.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +0.0f,

		+1.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +1.0f,

		// SIDE 5 ( LEFT )
		+0.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +0.0f,

		+1.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +1.0f,

		// SIDE 6 ( RIGHT )
		+0.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +0.0f,

		+1.0f, +0.0f,
		+0.0f, +1.0f,
		+1.0f, +1.0f,
	};

	//****************************************************** VERTEX POSITION BUFFER
	//04-Memset our global vertexData_position
	memset((void*)&vertexData_position, 0, sizeof(VertexData));
	
	//05. Declare and memset struct VkBufferCreateInfo. It has 8 members, we will use 5. Out of
	//these, 2 are very important. 1 : Usage, 2 : Size.
	VkBufferCreateInfo vkBufferCreateInfo;
	memset((void*)&vkBufferCreateInfo, 0, sizeof(VkBufferCreateInfo));
	vkBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo.pNext = NULL;
	vkBufferCreateInfo.flags = 0;//valid flags are used in scattered buffer - sparse buffer.
	vkBufferCreateInfo.size = sizeof(cube_position);
	vkBufferCreateInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

	//06. Call vkCreateBuffer() vulkan API, in the .vkBuffer member of our global structure.
	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo, NULL, &vertexData_position.vkBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() Successfull.\n");
	}

	//07. Declare and memset struct VkMemoryRequirements, and then call vkGetBufferMemoryRequirements() to get the memory requirements.
	VkMemoryRequirements vkMemoryRequirements;
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, vertexData_position.vkBuffer, &vkMemoryRequirements);

	//08- To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	VkMemoryAllocateInfo vkMemoryAllocateInfo;
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//09.call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &vertexData_position.vkDeviceMemory);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() Successfull.\n");
	}

	//10. Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindBufferMemory(vkDevice, vertexData_position.vkBuffer, vertexData_position.vkDeviceMemory, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() Successfull.\n");
	}

	//11. Declare a local void* buffer-"data" and call vkMapMemory() to map our device memory object handle to this data.
	void* data = NULL;
	vkResult = vkMapMemory(vkDevice, vertexData_position.vkDeviceMemory, 0, vkMemoryAllocateInfo.allocationSize, 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() >vkMapMemory() Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkMapMemory() Successfull.\n");
	}

	//12. Now to do actual Memory Mapped I/O, call memcpy().
	memcpy(data, cube_position, sizeof(cube_position));

	//13. To complete this Memory mapped I/O, finally call vkUnmapMemory() API.
	vkUnmapMemory(vkDevice, vertexData_position.vkDeviceMemory);

	//****************************************************** VERTEX TEXTURE BUFFER
	//04-Memset our global vertexData_texcoord
	memset((void*)&vertexData_texcoord, 0, sizeof(VertexData));

	//05. Declare and memset struct VkBufferCreateInfo. It has 8 members, we will use 5. Out of
	//these, 2 are very important. 1 : Usage, 2 : Size.
	memset((void*)&vkBufferCreateInfo, 0, sizeof(VkBufferCreateInfo));
	vkBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo.pNext = NULL;
	vkBufferCreateInfo.flags = 0;//valid flags are used in scattered buffer - sparse buffer.
	vkBufferCreateInfo.size = sizeof(cube_texcoords);
	vkBufferCreateInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

	//06. Call vkCreateBuffer() vulkan API, in the .vkBuffer member of our global structure.
	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo, NULL, &vertexData_texcoord.vkBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() for texcoords Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() for texcoords Successfull.\n");
	}

	//07. Declare and memset struct VkMemoryRequirements, and then call vkGetBufferMemoryRequirements() to get the memory requirements.
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, vertexData_texcoord.vkBuffer, &vkMemoryRequirements);

	//08- To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//09.call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &vertexData_texcoord.vkDeviceMemory);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() for texcoords Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() for texcoords Successfull.\n");
	}

	//10. Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindBufferMemory(vkDevice, vertexData_texcoord.vkBuffer, vertexData_texcoord.vkDeviceMemory, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() for texcoords Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() for texcoords Successfull.\n");
	}

	//11. Declare a local void* buffer-"data" and call vkMapMemory() to map our device memory object handle to this data.
	data = NULL;
	vkResult = vkMapMemory(vkDevice, vertexData_texcoord.vkDeviceMemory, 0, vkMemoryAllocateInfo.allocationSize, 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() >vkMapMemory() for texcoords Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkMapMemory() for texcoords Successfull.\n");
	}

	//12. Now to do actual Memory Mapped I/O, call memcpy().
	memcpy(data, cube_texcoords, sizeof(cube_texcoords));

	//13. To complete this Memory mapped I/O, finally call vkUnmapMemory() API.
	vkUnmapMemory(vkDevice, vertexData_texcoord.vkDeviceMemory);

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createUniformBuffer(void)
{
	//Function prototypes
	VkResult updateUniformBuffer(void);

	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Memset our global vertexData_position
	memset((void*)&uniformData, 0, sizeof(UniformData));
	VkBufferCreateInfo vkBufferCreateInfo;
	memset((void*)&vkBufferCreateInfo, 0, sizeof(VkBufferCreateInfo));
	vkBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo.pNext = NULL;
	vkBufferCreateInfo.flags = 0;//valid flags are used in scattered buffer - sparse buffer.
	vkBufferCreateInfo.size = sizeof(MyUniformData);
	vkBufferCreateInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;

	//06. Call vkCreateBuffer() vulkan API, in the .vkBuffer member of our global structure.
	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo, NULL, &uniformData.vkBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createUniformBuffer() > vkCreateBuffer() Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createUniformBuffer() > vkCreateBuffer() Successfull.\n");
	}

	//07. Declare and memset struct VkMemoryRequirements, and then call vkGetBufferMemoryRequirements() to get the memory requirements.
	VkMemoryRequirements vkMemoryRequirements;
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, uniformData.vkBuffer, &vkMemoryRequirements);

	//08- To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	VkMemoryAllocateInfo vkMemoryAllocateInfo;
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//09.call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &uniformData.vkDeviceMemory);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createUniformBuffer() > vkAllocateMemory() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createUniformBuffer() > vkAllocateMemory() Successfull.\n");
	}

	//10. Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindBufferMemory(vkDevice, uniformData.vkBuffer, uniformData.vkDeviceMemory, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createUniformBuffer() > vkBindBufferMemory() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createUniformBuffer() > vkBindBufferMemory() Successfull.\n");
	}

	//Call update uniform buffer
	vkResult = updateUniformBuffer();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createUniformBuffer() > updateUniformBuffer() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createUniformBuffer() > updateUniformBuffer() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult updateUniformBuffer(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	MyUniformData myUniformData;
	memset((void*)&myUniformData, 0, sizeof(MyUniformData));

	//update matrices
	myUniformData.modelMatrix = glm::mat4(1.0f);

	//translation
	glm::mat4 translationMatrix = glm::mat4(1.0f);
	translationMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -4.0f));

	//rotation
	glm::mat4 rotationMatrix_X = glm::mat4(1.0f);
	rotationMatrix_X = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(1.0f, 0.0f, 0.0f));//X-axis rotation

	glm::mat4 rotationMatrix_Y = glm::mat4(1.0f);
	rotationMatrix_Y = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f));//X-axis rotation

	glm::mat4 rotationMatrix_Z = glm::mat4(1.0f);
	rotationMatrix_Z = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f));//X-axis rotation

	glm::mat4 rotationMatrix = glm::mat4(1.0f);
	rotationMatrix = rotationMatrix_X * rotationMatrix_Y * rotationMatrix_Z;

	//scale
	glm::mat4 scaleMatrix = glm::mat4(1.0f);
	scaleMatrix = glm::scale(glm::mat4(1.0f), glm::vec3(0.75f, 0.75f, 0.75f));

	//Matrix multiplication
	myUniformData.modelMatrix = translationMatrix * scaleMatrix * rotationMatrix;

	//viewMatrix
	myUniformData.viewMatrix = glm::mat4(1.0f);

	glm::mat4 perspectiveProjectionMatrix = glm::mat4(1.0f);

	perspectiveProjectionMatrix = glm::perspective(glm::radians(45.0f), (float)winWidth / (float)winHeight, 0.1f, 100.0f);

	perspectiveProjectionMatrix[1][1] = perspectiveProjectionMatrix[1][1] * (-1.0f);

	myUniformData.projectionMatrix = perspectiveProjectionMatrix;

	//map uniformBuffer
	void* data = NULL;
	vkResult = vkMapMemory(vkDevice, uniformData.vkDeviceMemory, 0, sizeof(MyUniformData), 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "updateUniformBuffer() >vkMapMemory() Failed %d\n", vkResult);
		return(vkResult);
	}

	//Copy the data to the mapped buffer
	memcpy(data, &myUniformData, sizeof(MyUniformData));

	//unmap the memory
	vkUnmapMemory(vkDevice, uniformData.vkDeviceMemory);


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createShaders(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//************************************ VERTEX SHADER
	//06 -a
	const char* szFileName = "Shader.vert.spv";
	FILE* fp = NULL;
	size_t size;

	fp = fopen(szFileName, "rb");
	if (fp == NULL)
	{
		fprintf(gpFile, "createShader() failed to open SPIR-V Vertex Shader file\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShader() Successful to open SPIR-V Vertex Shader file\n");
	}

	//06-b
	fseek(fp, 0L, SEEK_END);
	size = ftell(fp);
	if (size == 0)
	{
			fprintf(gpFile, "createShader() gave SPIR-V file size 0\n");
			vkResult = VK_ERROR_INITIALIZATION_FAILED;
			return(vkResult);
	}

	fseek(fp, 0L, SEEK_SET);

	//06-c
	char* shaderData = (char*)malloc(sizeof(char) * size);

	//06-d
	size_t retVal = fread(shaderData, size, 1, fp);
	if(retVal != 1)
	{
		fprintf(gpFile, "createShader() failed to read SPIR-V shader file\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShader() Successful to read SPIR-V shader file\n");
	}

	//06-e
	fclose(fp);

	//07-Declare and memset struct VkShaderModuleCreateInfo, & specify above file size and buffer while initializing it.
	VkShaderModuleCreateInfo vkShaderModuleCreateInfo;
	memset((void*)&vkShaderModuleCreateInfo, 0, sizeof(VkShaderModuleCreateInfo));

	vkShaderModuleCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	vkShaderModuleCreateInfo.pNext = NULL;
	vkShaderModuleCreateInfo.flags = 0;//Reserved, hence must be 0
	vkShaderModuleCreateInfo.codeSize = size;
	vkShaderModuleCreateInfo.pCode = (uint32_t*)shaderData;

	//08-
	vkResult = vkCreateShaderModule(vkDevice, &vkShaderModuleCreateInfo, NULL, &vkShaderModule_vertex_shader);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createShaders() > vkCreateShaderModule() for Vertex Shader Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShaders() > vkCreateShaderModule() for Vertex Shader Successfull.\n");
	}

	//09-
	if (shaderData)
	{
		free(shaderData);
		shaderData = NULL;
	}

	fprintf(gpFile, "createShaders() > Vertex Shader Module Created Successfully.\n");

	//************************************ FRAGMENT SHADER
	szFileName = "Shader.frag.spv";
	fp = NULL;
	size = 0;

	fp = fopen(szFileName, "rb");
	if (fp == NULL)
	{
		fprintf(gpFile, "createShader() failed to open SPIR-V Fragment Shader file\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShader() Successful to open SPIR-V Fragment Shader file\n");
	}

	//06-b
	fseek(fp, 0L, SEEK_END);
	size = ftell(fp);
	if (size == 0)
	{
		fprintf(gpFile, "createShader() gave SPIR-V Fragment Shader file size 0\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}

	fseek(fp, 0L, SEEK_SET);

	//06-c
	shaderData = (char*)malloc(sizeof(char) * size);

	//06-d
	retVal = fread(shaderData, size, 1, fp);
	if (retVal != 1)
	{
		fprintf(gpFile, "createShader() failed to read SPIR-V Fragment Shader file\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShader() Successful to read SPIR-V Fragment shader file\n");
	}

	//06-e
	fclose(fp);

	//07-Declare and memset struct VkShaderModuleCreateInfo, & specify above file size and buffer while initializing it.
	memset((void*)&vkShaderModuleCreateInfo, 0, sizeof(VkShaderModuleCreateInfo));

	vkShaderModuleCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	vkShaderModuleCreateInfo.pNext = NULL;
	vkShaderModuleCreateInfo.flags = 0;//Reserved, hence must be 0
	vkShaderModuleCreateInfo.codeSize = size;
	vkShaderModuleCreateInfo.pCode = (uint32_t*)shaderData;

	//08-
	vkResult = vkCreateShaderModule(vkDevice, &vkShaderModuleCreateInfo, NULL, &vkShaderModule_fragment_shader);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createShaders() > vkCreateShaderModule() for Fragment Shader Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShaders() > vkCreateShaderModule() for Fragment Shader Successfull.\n");
	}

	//09-
	if (shaderData)
	{
		free(shaderData);
		shaderData = NULL;
	}

	fprintf(gpFile, "createShaders() > Fragment Shader Module Created Successfully.\n");


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createDescriptorSetLayout(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Initialize descriptorSet binding
	VkDescriptorSetLayoutBinding vkDescriptorSetLayoutBinding_array[2];//0'th index for uniform, 1'st index for texture image
	memset((void*)&vkDescriptorSetLayoutBinding_array, 0, sizeof(VkDescriptorSetLayoutBinding) * _ARRAYSIZE(vkDescriptorSetLayoutBinding_array));

	//For Uniform
	vkDescriptorSetLayoutBinding_array[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	vkDescriptorSetLayoutBinding_array[0].binding = 0;//relates with the 0 binding in vertex shader
	vkDescriptorSetLayoutBinding_array[0].descriptorCount = 1;//Descriptor sets
	vkDescriptorSetLayoutBinding_array[0].stageFlags = VK_SHADER_STAGE_VERTEX_BIT;//stage = Vertex shader
	vkDescriptorSetLayoutBinding_array[0].pImmutableSamplers = NULL;

	//For Texture image and sampler
	vkDescriptorSetLayoutBinding_array[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vkDescriptorSetLayoutBinding_array[1].binding = 1;//relates with the 1'st binding in vertex shader
	vkDescriptorSetLayoutBinding_array[1].descriptorCount = 1;
	vkDescriptorSetLayoutBinding_array[1].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;//stage = Fragment shader
	vkDescriptorSetLayoutBinding_array[1].pImmutableSamplers = NULL;


	VkDescriptorSetLayoutCreateInfo vkDescriptorSetLayoutCreateInfo;
	memset((void*)&vkDescriptorSetLayoutCreateInfo, 0, sizeof(VkDescriptorSetLayoutCreateInfo));
	vkDescriptorSetLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
	vkDescriptorSetLayoutCreateInfo.pNext = NULL;
	vkDescriptorSetLayoutCreateInfo.flags = 0;//Reserved, hence 0
	vkDescriptorSetLayoutCreateInfo.bindingCount = _ARRAYSIZE(vkDescriptorSetLayoutBinding_array);
	vkDescriptorSetLayoutCreateInfo.pBindings = vkDescriptorSetLayoutBinding_array;

	vkResult = vkCreateDescriptorSetLayout(vkDevice, &vkDescriptorSetLayoutCreateInfo, NULL, &vkDescriptorSetLayout);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createDescriptorSetLayout() > vkCreateDescriptorSetLayout() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createDescriptorSetLayout() > vkCreateDescriptorSetLayout() Successfull.\n");
	}


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createPipelineLayout(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	VkPipelineLayoutCreateInfo vkPipelineLayoutCreateInfo;
	memset((void*)&vkPipelineLayoutCreateInfo, 0, sizeof(VkPipelineLayoutCreateInfo));
	vkPipelineLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	vkPipelineLayoutCreateInfo.pNext = NULL;
	vkPipelineLayoutCreateInfo.flags = 0;//Reserved, hence 0
	vkPipelineLayoutCreateInfo.setLayoutCount = 1;
	vkPipelineLayoutCreateInfo.pSetLayouts = &vkDescriptorSetLayout;
	vkPipelineLayoutCreateInfo.pushConstantRangeCount = 0;
	vkPipelineLayoutCreateInfo.pPushConstantRanges = NULL;

	vkResult = vkCreatePipelineLayout(vkDevice, &vkPipelineLayoutCreateInfo, NULL, &vkPipelineLayout);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createDescriptorSetLayout() > vkCreatePiplineLayout() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createDescriptorSetLayout() > vkCreatePiplineLayout() Successfull.\n");
	}


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createDescriptorPool(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Before creating actual descriptor pool, Vulkan expects descriptor pool size
	VkDescriptorPoolSize vkDescriptorPoolSize_array[2]; //1. mvpUniform and 2. Texture sampler
	memset((void*)&vkDescriptorPoolSize_array, 0, sizeof(VkDescriptorPoolSize) * _ARRAYSIZE(vkDescriptorPoolSize_array));

	//For mvpUniform
	vkDescriptorPoolSize_array[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	vkDescriptorPoolSize_array[0].descriptorCount = 1;
	
	//For Texture sampler
	vkDescriptorPoolSize_array[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vkDescriptorPoolSize_array[1].descriptorCount = 1;

	//Create the pool
	VkDescriptorPoolCreateInfo vkDescriptorPoolCreateInfo;
	memset((void*)&vkDescriptorPoolCreateInfo, 0, sizeof(VkDescriptorPoolCreateInfo));
	vkDescriptorPoolCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	vkDescriptorPoolCreateInfo.pNext = NULL;
	vkDescriptorPoolCreateInfo.flags = 0;
	vkDescriptorPoolCreateInfo.poolSizeCount = _ARRAYSIZE(vkDescriptorPoolSize_array);
	vkDescriptorPoolCreateInfo.pPoolSizes = vkDescriptorPoolSize_array;
	vkDescriptorPoolCreateInfo.maxSets = 2;

	vkResult = vkCreateDescriptorPool(vkDevice, &vkDescriptorPoolCreateInfo, NULL, &vkDescriptorPool);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createDescriptorPool() > vkCreateDescriptorPool() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createDescriptorPool() > vkCreateDescriptorPool() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createDescriptorSet(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Initialize descriptorSetAllocationInfo
	VkDescriptorSetAllocateInfo vkDescriptorSetAllocateInfo;
	memset((void*)&vkDescriptorSetAllocateInfo, 0, sizeof(VkDescriptorSetAllocateInfo));
	vkDescriptorSetAllocateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	vkDescriptorSetAllocateInfo.pNext = NULL;
	vkDescriptorSetAllocateInfo.descriptorPool = vkDescriptorPool;
	vkDescriptorSetAllocateInfo.descriptorSetCount = 1;
	//Though we have 2 descriptors, 1 for mvpUniform, and 1 for texture sampler, both are in one same descriptor set.
	vkDescriptorSetAllocateInfo.pSetLayouts = &vkDescriptorSetLayout;
	
	vkResult = vkAllocateDescriptorSets(vkDevice, &vkDescriptorSetAllocateInfo, &vkDescriptorSet);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createDescriptorSet() > vkAllocateDescriptorSets() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createDescriptorSet() > vkAllocateDescriptorSets() Successfull.\n");
	}

	//Describe whether we want buffer as uniform or Image as uniform

	//This is for Uniform Buffer
	VkDescriptorBufferInfo vkDescriptorBufferInfo;
	memset((void*)&vkDescriptorBufferInfo, 0, sizeof(VkDescriptorBufferInfo));
	vkDescriptorBufferInfo.buffer = uniformData.vkBuffer;
	vkDescriptorBufferInfo.offset = 0;
	vkDescriptorBufferInfo.range = sizeof(MyUniformData);

	//This is for Texture image and sampler
	VkDescriptorImageInfo vkDescriptorImageInfo;
	memset((void*)&vkDescriptorImageInfo, 0, sizeof(VkDescriptorImageInfo));
	vkDescriptorImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	vkDescriptorImageInfo.imageView = vkImageView_FBO;
	vkDescriptorImageInfo.sampler = vkSampler_FBO;

	//Now Update the above descriptor set directly to the shader
	//There are tw0 ways to update : 1)Writing directly to shader and 2) copying from
	//One shader to another shader. We will prefer directly writing to shader. For this
	//Initialization of following structure is required.

	VkWriteDescriptorSet vkWriteDescriptorSet_array[2];//For above two structures
	memset((void*)&vkWriteDescriptorSet_array, 0, sizeof(VkWriteDescriptorSet) * _ARRAYSIZE(vkWriteDescriptorSet_array));

	//For BufferInfo
	vkWriteDescriptorSet_array[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	vkWriteDescriptorSet_array[0].dstSet = vkDescriptorSet;//dst = destination
	vkWriteDescriptorSet_array[0].dstArrayElement = 0;
	vkWriteDescriptorSet_array[0].descriptorCount = 1;
	vkWriteDescriptorSet_array[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	vkWriteDescriptorSet_array[0].pBufferInfo = &vkDescriptorBufferInfo;
	vkWriteDescriptorSet_array[0].pImageInfo = NULL;
	vkWriteDescriptorSet_array[0].pTexelBufferView = NULL;
	vkWriteDescriptorSet_array[0].dstBinding = 0;//As our uniform is at binding 0 index

	//For BufferInfo
	vkWriteDescriptorSet_array[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	vkWriteDescriptorSet_array[1].dstSet = vkDescriptorSet;//dst = destination
	vkWriteDescriptorSet_array[1].dstArrayElement = 0;
	vkWriteDescriptorSet_array[1].descriptorCount = 1;
	vkWriteDescriptorSet_array[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vkWriteDescriptorSet_array[1].pBufferInfo = NULL;
	vkWriteDescriptorSet_array[1].pImageInfo = &vkDescriptorImageInfo;
	vkWriteDescriptorSet_array[1].pTexelBufferView = NULL;
	vkWriteDescriptorSet_array[1].dstBinding = 1;//As our uniform is at binding 0 index

	vkUpdateDescriptorSets(vkDevice, _ARRAYSIZE(vkWriteDescriptorSet_array), vkWriteDescriptorSet_array, 0, NULL);
	fprintf(gpFile, "createDescriptorSet() > vkUpdateDescriptorSets() Successfull.\n");

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createRenderPass(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01. Declare and initialize VkAttachmentDescription structure array.No. of elements in the array
	//depend on attachments.Although we have only one attachment, i.e.texcoords, we will consider as array.
	VkAttachmentDescription vkAttachmentDescription_array[2];//*Addition of 1 for depth
	memset((void*)vkAttachmentDescription_array, 0, sizeof(VkAttachmentDescription) * _ARRAYSIZE(vkAttachmentDescription_array));

	// for texcoords
	vkAttachmentDescription_array[0].flags = 0;
	vkAttachmentDescription_array[0].format = vkFormat_color;
	vkAttachmentDescription_array[0].samples = VK_SAMPLE_COUNT_1_BIT;
	vkAttachmentDescription_array[0].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	vkAttachmentDescription_array[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	vkAttachmentDescription_array[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;//For both, depth and stensil.
	vkAttachmentDescription_array[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	vkAttachmentDescription_array[0].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;//Nothing specific for now.
	vkAttachmentDescription_array[0].finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

	// for depth
	vkAttachmentDescription_array[1].flags = 0;
	vkAttachmentDescription_array[1].format = vkFormat_depth;
	vkAttachmentDescription_array[1].samples = VK_SAMPLE_COUNT_1_BIT;
	vkAttachmentDescription_array[1].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	vkAttachmentDescription_array[1].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	vkAttachmentDescription_array[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;//For both, depth and stensil.
	vkAttachmentDescription_array[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	vkAttachmentDescription_array[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;//Nothing specific for now.
	vkAttachmentDescription_array[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

	//02. Declare and initialize VkAttachmentReference structure which will have information about the 
	//attachment we described above.

	//For color attachment
	VkAttachmentReference vkAttachmentReference_color;
	memset((void*)&vkAttachmentReference_color, 0, sizeof(VkAttachmentReference));

	vkAttachmentReference_color.attachment = 0;//0'th index in above array, i.e. color attachment
	vkAttachmentReference_color.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

	//For depth attachment
	VkAttachmentReference vkAttachmentReference_depth;
	memset((void*)&vkAttachmentReference_depth, 0, sizeof(VkAttachmentReference));

	vkAttachmentReference_depth.attachment = 1;//1'st index in above array, i.e. depth attachment
	vkAttachmentReference_depth.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

	//03. Declare and initialize VkSubpassDescription structure and keep reference about above
	//VkAttachmentReference structure.
	VkSubpassDescription vkSubpassDescription;
	memset((void*)&vkSubpassDescription, 0, sizeof(VkSubpassDescription));

	vkSubpassDescription.flags = 0;
	vkSubpassDescription.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	vkSubpassDescription.inputAttachmentCount = 0;
	vkSubpassDescription.pInputAttachments = NULL;
	vkSubpassDescription.colorAttachmentCount = 1;//Recommended for depth. This count should be the count of VkAttachmentReference for color.
	vkSubpassDescription.pColorAttachments = &vkAttachmentReference_color;
	vkSubpassDescription.pResolveAttachments = NULL;
	vkSubpassDescription.pDepthStencilAttachment = &vkAttachmentReference_depth;
	vkSubpassDescription.preserveAttachmentCount = 0;
	vkSubpassDescription.pPreserveAttachments = NULL;

	//04. Declare and initialize VkRenderPassCreateInfo structure and refer above VkAttachmentDescription
	//and VkSubpassDescription into it.
	VkRenderPassCreateInfo vkRenderPassCreateInfo;
	memset((void*)&vkRenderPassCreateInfo, 0, sizeof(VkRenderPassCreateInfo));
	vkRenderPassCreateInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	vkRenderPassCreateInfo.pNext = NULL;
	vkRenderPassCreateInfo.flags = 0;
	vkRenderPassCreateInfo.attachmentCount = _ARRAYSIZE(vkAttachmentDescription_array);
	vkRenderPassCreateInfo.pAttachments = vkAttachmentDescription_array;
	vkRenderPassCreateInfo.subpassCount = 1;
	vkRenderPassCreateInfo.pSubpasses = &vkSubpassDescription;
	vkRenderPassCreateInfo.dependencyCount = 0;
	vkRenderPassCreateInfo.pDependencies = NULL;

	//05. Now call vkCreateRenderPass() to create the actual renderpass.
	vkResult = vkCreateRenderPass(vkDevice, &vkRenderPassCreateInfo, NULL, &vkRenderPass);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createRenderPass() >vkCreateRenderPass() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createRenderPass() >vkCreateRenderPass() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createPipeline(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01-Vertex Input State
	VkVertexInputBindingDescription vkVertexInputBindingDescription_array[2];
	memset((void*)vkVertexInputBindingDescription_array, 0, sizeof(VkVertexInputBindingDescription) * _ARRAYSIZE(vkVertexInputBindingDescription_array));
	//for position
	vkVertexInputBindingDescription_array[0].binding = 0;//corresponding to layout = 0 in vertex shader
	vkVertexInputBindingDescription_array[0].stride = sizeof(float) * 3;
	vkVertexInputBindingDescription_array[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;//Rate is value, NOT time unit

	//for texture
	vkVertexInputBindingDescription_array[1].binding = 1;//corresponding to layout = 1 in vertex shader
	vkVertexInputBindingDescription_array[1].stride = sizeof(float) * 2;
	vkVertexInputBindingDescription_array[1].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;//Rate is value, NOT time unit

	//========================
	VkVertexInputAttributeDescription vkVertexInputAttributeDescription_array[2];
	memset((void*)vkVertexInputAttributeDescription_array, 0, sizeof(VkVertexInputAttributeDescription) * _ARRAYSIZE(vkVertexInputAttributeDescription_array));

	// For position
	vkVertexInputAttributeDescription_array[0].binding = 0;
	vkVertexInputAttributeDescription_array[0].location = 0;
	vkVertexInputAttributeDescription_array[0].format = VK_FORMAT_R32G32B32_SFLOAT;
	vkVertexInputAttributeDescription_array[0].offset = 0;

	// For texture
	vkVertexInputAttributeDescription_array[1].binding = 1;
	vkVertexInputAttributeDescription_array[1].location = 1;
	vkVertexInputAttributeDescription_array[1].format = VK_FORMAT_R32G32_SFLOAT;
	vkVertexInputAttributeDescription_array[1].offset = 0;

	//========================
	VkPipelineVertexInputStateCreateInfo vkPipelineVertexInputStateCreateInfo;
	memset((void*)&vkPipelineVertexInputStateCreateInfo, 0, sizeof(VkPipelineVertexInputStateCreateInfo));

	vkPipelineVertexInputStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	vkPipelineVertexInputStateCreateInfo.pNext = NULL;
	vkPipelineVertexInputStateCreateInfo.flags = 0;
	vkPipelineVertexInputStateCreateInfo.vertexBindingDescriptionCount = _ARRAYSIZE(vkVertexInputBindingDescription_array);
	vkPipelineVertexInputStateCreateInfo.pVertexBindingDescriptions = vkVertexInputBindingDescription_array;
	vkPipelineVertexInputStateCreateInfo.vertexAttributeDescriptionCount = _ARRAYSIZE(vkVertexInputAttributeDescription_array);
	vkPipelineVertexInputStateCreateInfo.pVertexAttributeDescriptions = vkVertexInputAttributeDescription_array;

	//========================
	//02-InputAssembly State
	VkPipelineInputAssemblyStateCreateInfo vkPipelineInputAssemblyStateCreateInfo;
	memset((void*)&vkPipelineInputAssemblyStateCreateInfo, 0, sizeof(VkPipelineInputAssemblyStateCreateInfo));

	vkPipelineInputAssemblyStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	vkPipelineInputAssemblyStateCreateInfo.pNext = NULL;
	vkPipelineInputAssemblyStateCreateInfo.flags = 0;
	vkPipelineInputAssemblyStateCreateInfo.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

	//========================
	//03-Rasterizer State
	VkPipelineRasterizationStateCreateInfo vkPipelineRasterizationStateCreateInfo;
	memset((void*)&vkPipelineRasterizationStateCreateInfo, 0, sizeof(VkPipelineRasterizationStateCreateInfo));

	vkPipelineRasterizationStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	vkPipelineRasterizationStateCreateInfo.pNext = NULL;
	vkPipelineRasterizationStateCreateInfo.flags = 0;
	vkPipelineRasterizationStateCreateInfo.polygonMode = VK_POLYGON_MODE_FILL;
	vkPipelineRasterizationStateCreateInfo.cullMode = VK_CULL_MODE_NONE;
	vkPipelineRasterizationStateCreateInfo.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;//winding order for vertex placement
	vkPipelineRasterizationStateCreateInfo.lineWidth = 1.0f;//It is implementation dependant

	//04-Color-Blend State
	
	VkPipelineColorBlendAttachmentState vkPipelineColorBlendAttachmentState_array[1];
	memset((void*)vkPipelineColorBlendAttachmentState_array, 0, sizeof(VkPipelineColorBlendAttachmentState) * _ARRAYSIZE(vkPipelineColorBlendAttachmentState_array));

//	vkPipelineColorBlendAttachmentState_array[0].colorWriteMask = 0xf;
	vkPipelineColorBlendAttachmentState_array[0].colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
	vkPipelineColorBlendAttachmentState_array[0].blendEnable = VK_FALSE;
	
	VkPipelineColorBlendStateCreateInfo vkPipelineColorBlendStateCreateInfo;
	memset((void*)&vkPipelineColorBlendStateCreateInfo, 0, sizeof(VkPipelineColorBlendStateCreateInfo));

	vkPipelineColorBlendStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	vkPipelineColorBlendStateCreateInfo.pNext = NULL;
	vkPipelineColorBlendStateCreateInfo.flags = 0;
	vkPipelineColorBlendStateCreateInfo.attachmentCount = _ARRAYSIZE(vkPipelineColorBlendAttachmentState_array);
	vkPipelineColorBlendStateCreateInfo.pAttachments = vkPipelineColorBlendAttachmentState_array;
	
	//05-Viewport / scissor State
	VkPipelineViewportStateCreateInfo vkPipelineViewportStateCreateInfo;
	memset((void*)&vkPipelineViewportStateCreateInfo, 0, sizeof(VkPipelineViewportStateCreateInfo));

	vkPipelineViewportStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	vkPipelineViewportStateCreateInfo.pNext = NULL;
	vkPipelineViewportStateCreateInfo.flags = 0;
	vkPipelineViewportStateCreateInfo.viewportCount = 1; //means we can specify multiple count as array
	
	memset((void*)&vkViewport, 0, sizeof(VkViewport));
	vkViewport.x = 0;
	vkViewport.y = 0;
	vkViewport.width = (float)vkExtent2D_swapchain.width;
	vkViewport.height = (float)vkExtent2D_swapchain.height;
	vkViewport.minDepth = 0.0f;
	vkViewport.maxDepth = 1.0f;

	vkPipelineViewportStateCreateInfo.pViewports = &vkViewport;
	vkPipelineViewportStateCreateInfo.scissorCount = 1;

	memset((void*)&vkRect2D_scissor, 0, sizeof(VkRect2D));
	vkRect2D_scissor.offset.x = 0;
	vkRect2D_scissor.offset.y = 0;
	vkRect2D_scissor.extent.width = vkExtent2D_swapchain.width;
	vkRect2D_scissor.extent.height = vkExtent2D_swapchain.height;

	vkPipelineViewportStateCreateInfo.pScissors = &vkRect2D_scissor;

	//06. Depth-Stencil State 
	VkPipelineDepthStencilStateCreateInfo vkPipelineDepthStencilStateCreateInfo;
	memset((void*)&vkPipelineDepthStencilStateCreateInfo, 0, sizeof(VkPipelineDepthStencilStateCreateInfo));

	vkPipelineDepthStencilStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
	vkPipelineDepthStencilStateCreateInfo.depthTestEnable = VK_TRUE;
	vkPipelineDepthStencilStateCreateInfo.depthWriteEnable = VK_TRUE;
	vkPipelineDepthStencilStateCreateInfo.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
	vkPipelineDepthStencilStateCreateInfo.depthBoundsTestEnable = VK_FALSE;
	vkPipelineDepthStencilStateCreateInfo.back.failOp = VK_STENCIL_OP_KEEP;
	vkPipelineDepthStencilStateCreateInfo.back.passOp = VK_STENCIL_OP_KEEP;
	vkPipelineDepthStencilStateCreateInfo.back.compareOp = VK_COMPARE_OP_ALWAYS;
	vkPipelineDepthStencilStateCreateInfo.stencilTestEnable = VK_FALSE;
	vkPipelineDepthStencilStateCreateInfo.front = vkPipelineDepthStencilStateCreateInfo.back;

	//07. Dynamic State - AS WE DO NOT HAVE DYNAMICS YET, WE CAN OMIT THIS STATE FOR NOW

	//08. MultiSample State

	VkPipelineMultisampleStateCreateInfo vkPipelineMultisampleStateCreateInfo;
	memset((void*)&vkPipelineMultisampleStateCreateInfo, 0, sizeof(VkPipelineMultisampleStateCreateInfo));

	vkPipelineMultisampleStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	vkPipelineMultisampleStateCreateInfo.pNext = NULL;
	vkPipelineMultisampleStateCreateInfo.flags = 0;
	vkPipelineMultisampleStateCreateInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;//This if not explicitly given, raises validation error

	//09. Shader State
	VkPipelineShaderStageCreateInfo vkPipelineShaderStageCreateInfo_array[2];
	memset((void*)vkPipelineShaderStageCreateInfo_array, 0, sizeof(VkPipelineShaderStageCreateInfo)* _ARRAYSIZE(vkPipelineShaderStageCreateInfo_array));
	//Vertex Shader
	vkPipelineShaderStageCreateInfo_array[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	vkPipelineShaderStageCreateInfo_array[0].pNext = NULL;
	vkPipelineShaderStageCreateInfo_array[0].flags = 0;
	vkPipelineShaderStageCreateInfo_array[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
	vkPipelineShaderStageCreateInfo_array[0].module = vkShaderModule_vertex_shader;
	vkPipelineShaderStageCreateInfo_array[0].pName = "main";
	vkPipelineShaderStageCreateInfo_array[0].pSpecializationInfo = NULL;

	//Fragment Shader
	vkPipelineShaderStageCreateInfo_array[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	vkPipelineShaderStageCreateInfo_array[1].pNext = NULL;
	vkPipelineShaderStageCreateInfo_array[1].flags = 0;
	vkPipelineShaderStageCreateInfo_array[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
	vkPipelineShaderStageCreateInfo_array[1].module = vkShaderModule_fragment_shader;
	vkPipelineShaderStageCreateInfo_array[1].pName = "main";
	vkPipelineShaderStageCreateInfo_array[1].pSpecializationInfo = NULL;

	//10.Tessellator State - WE DO NOT HAVE TESSELLATION SHADER YET, SO WE CAN OMIT THIS STATE FOR NOW

	//As pipelines are created from pipeline cache, we need to create pipeline cache object
	VkPipelineCacheCreateInfo vkPipelineCacheCreateInfo;
	memset((void*)&vkPipelineCacheCreateInfo, 0, sizeof(VkPipelineCacheCreateInfo));

	vkPipelineCacheCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
	vkPipelineCacheCreateInfo.pNext = NULL;
	vkPipelineCacheCreateInfo.flags = 0;

	VkPipelineCache vkPipelineCache = VK_NULL_HANDLE;

	vkResult = vkCreatePipelineCache(vkDevice, &vkPipelineCacheCreateInfo, NULL, &vkPipelineCache);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createPipeline() >vkCreatePipelineCache() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createPipeline() >vkCreatePipelineCache() Successfull.\n");
	}

	//CREATE THE ACTUAL GRAPHICS PIPELINE
	VkGraphicsPipelineCreateInfo vkGraphicsPipelineCreateInfo;
	memset((void*)&vkGraphicsPipelineCreateInfo, 0, sizeof(VkGraphicsPipelineCreateInfo));

	vkGraphicsPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	vkGraphicsPipelineCreateInfo.pNext = NULL;
	vkGraphicsPipelineCreateInfo.flags = 0;
	vkGraphicsPipelineCreateInfo.pVertexInputState = &vkPipelineVertexInputStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pInputAssemblyState = &vkPipelineInputAssemblyStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pRasterizationState = &vkPipelineRasterizationStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pColorBlendState = &vkPipelineColorBlendStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pViewportState = &vkPipelineViewportStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pDepthStencilState = &vkPipelineDepthStencilStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pDynamicState = NULL;
	vkGraphicsPipelineCreateInfo.pMultisampleState = &vkPipelineMultisampleStateCreateInfo;
	vkGraphicsPipelineCreateInfo.stageCount = _ARRAYSIZE(vkPipelineShaderStageCreateInfo_array);
	vkGraphicsPipelineCreateInfo.pStages = vkPipelineShaderStageCreateInfo_array;
	vkGraphicsPipelineCreateInfo.pTessellationState = NULL;
	vkGraphicsPipelineCreateInfo.layout = vkPipelineLayout;
	vkGraphicsPipelineCreateInfo.renderPass = vkRenderPass;
	vkGraphicsPipelineCreateInfo.subpass = 0;
	vkGraphicsPipelineCreateInfo.basePipelineHandle = VK_NULL_HANDLE;
	vkGraphicsPipelineCreateInfo.basePipelineIndex = 0;

	//FINALLY ************* CREATE THE PIPELINE
	vkResult = vkCreateGraphicsPipelines(vkDevice, vkPipelineCache, 1, &vkGraphicsPipelineCreateInfo, NULL, &vkPipeline);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createPipeline() >vkCreateGraphicsPipelines() Failed. %d\n", vkResult);
		//Free the pipeline cache
		vkDestroyPipelineCache(vkDevice, vkPipelineCache, NULL);
		vkPipelineCache = VK_NULL_HANDLE;
		fprintf(gpFile, "createPipeline() >vkDestroyPipelineCache() Done. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createPipeline() >vkCreateGraphicsPipelines() Successfull.\n");
	}

	//Free the pipeline cache
	vkDestroyPipelineCache(vkDevice, vkPipelineCache, NULL);
	vkPipelineCache = VK_NULL_HANDLE;

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createFramebuffers(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01. Declare an array of VkImageViewType equal to the number of attachments

	//	03. Allocate the Framebuffer array, by malloc equal to the sizeof swapchain image count.
	vkFramebuffer_array = (VkFramebuffer*)malloc(sizeof(VkFramebuffer) * swapchainImageCount);

	//	04. Start loop for swapchain image count, and call vkCreateFramebuffer() API to create framebuffers.
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		VkImageView vkImageView_attachments_array[2];
		memset((void*)vkImageView_attachments_array, 0, sizeof(VkImageView) * _ARRAYSIZE(vkImageView_attachments_array));

		//	02. Declare and initialize VkFramebufferCreateInfo structure
		VkFramebufferCreateInfo vkFramebufferCreateInfo;
		memset((void*)&vkFramebufferCreateInfo, 0, sizeof(VkFramebufferCreateInfo));
		vkFramebufferCreateInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		vkFramebufferCreateInfo.pNext = NULL;
		vkFramebufferCreateInfo.flags = 0;
		vkFramebufferCreateInfo.renderPass = vkRenderPass;
		vkFramebufferCreateInfo.attachmentCount = _ARRAYSIZE(vkImageView_attachments_array);
		vkFramebufferCreateInfo.pAttachments = vkImageView_attachments_array;
		vkFramebufferCreateInfo.width = vkExtent2D_swapchain.width;
		vkFramebufferCreateInfo.height = vkExtent2D_swapchain.height;
		vkFramebufferCreateInfo.layers = 1;

		vkImageView_attachments_array[0] = swapchainImageView_array[i];
		vkImageView_attachments_array[1] = vkImageView_depth;

		vkResult = vkCreateFramebuffer(vkDevice, &vkFramebufferCreateInfo, NULL, &vkFramebuffer_array[i]);
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "createFramebuffers() >vkCreateFramebuffer() Failed. %d\n", vkResult);
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "createFramebuffers() >vkCreateFramebuffer() Successfull.\n");
		}
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createSemaphores(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//	02. In CreateSempaphore user defined function, declare, memset, and initialize VkSemaphoreCreateInfo structure.
	VkSemaphoreCreateInfo vkSemaphoreCreateInfo;
	memset((void*)&vkSemaphoreCreateInfo, 0, sizeof(VkSemaphoreCreateInfo));

	vkSemaphoreCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
	vkSemaphoreCreateInfo.pNext = NULL;
	vkSemaphoreCreateInfo.flags = 0;//MUST BE 0

	//	03. Now Call vkCreateSemaphore() API two times, to create our two semaphore objects.
	vkResult = vkCreateSemaphore(vkDevice, &vkSemaphoreCreateInfo, NULL, &vkSemaphore_backBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createSemaphore() >vkCreateSemaphore() for vkSemaphore_backBuffer Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createSemaphore() >vkCreateSemaphore() for vkSemaphore_backBuffer  Successfull.\n");
	}

	vkResult = vkCreateSemaphore(vkDevice, &vkSemaphoreCreateInfo, NULL, &vkSemaphore_renderComplete);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createSemaphore() >vkCreateSemaphore() for vkSemaphore_renderComplete Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createSemaphore() >vkCreateSemaphore() for vkSemaphore_renderComplete  Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createFences(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//	04. In CreateFences user defined function(UDF), declare, memset, and initialize VkFenceCreateInfo structure.
	VkFenceCreateInfo vkFenceCreateInfo;
	memset((void*)&vkFenceCreateInfo, 0, sizeof(VkFenceCreateInfo));

	vkFenceCreateInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	vkFenceCreateInfo.pNext = NULL;
	vkFenceCreateInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

	//	05. In this UDF allocate our global fence array, to the size of swapchainImageCount using malloc.
	vkFence_array = (VkFence*)malloc(sizeof(VkFence) * swapchainImageCount);

	//	06. Now in a loop, call vkCreateFence() API, to initialize our global fences array.
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		vkResult = vkCreateFence(vkDevice, &vkFenceCreateInfo, NULL, &vkFence_array[i]);
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "createFences() >vkCreateFence() for %d Failed. %d\n", i, vkResult);
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "createFences() >vkCreateFence() for %d Successfull.\n", i);
		}
	}

		fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult buildCommandBuffers(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Loop per swapchainImageCount
	for (uint32_t i = 0; i < swapchainImageCount; i++)
	{
		//Reset Command Buffers
		vkResult = vkResetCommandBuffer(vkCommandBuffer_array[i], 0); // 0 = Do not release the resources created by these command buffers.
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "buildCommandBuffers() >vkResetCommandBuffer() for %d Failed. %d\n", i, vkResult);
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "buildCommandBuffers() >vkResetCommandBuffer() for %d Successfull.\n", i);
		}

		VkCommandBufferBeginInfo vkCommandBufferBeginInfo;
		memset((void*)&vkCommandBufferBeginInfo, 0, sizeof(VkCommandBufferBeginInfo));
		vkCommandBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		vkCommandBufferBeginInfo.pNext = NULL;
		vkCommandBufferBeginInfo.flags = 0;
		//This 0 indicates, we will use only "Primary command buffers", and we are not going to use it simultaneously between multiple threads.

		vkResult = vkBeginCommandBuffer(vkCommandBuffer_array[i], &vkCommandBufferBeginInfo);
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "buildCommandBuffers() >vkBeginCommandBuffer() for %d Failed. %d\n", i, vkResult);
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "buildCommandBuffers() >vkBeginCommandBuffer() for %d Successfull.\n", i);
		}

		//Set clear values
		VkClearValue vkClearValue_array[2];
		memset((void*)vkClearValue_array, 0, sizeof(VkClearValue) * _ARRAYSIZE(vkClearValue_array));
		vkClearValue_array[0].color = vkClearColorValue;
		vkClearValue_array[1].depthStencil = vkClearDepthStencilValue;

		VkRenderPassBeginInfo vkRenderPassBeginInfo;
		memset((void*)&vkRenderPassBeginInfo, 0, sizeof(VkRenderPassBeginInfo));
		vkRenderPassBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		vkRenderPassBeginInfo.pNext = NULL;
		vkRenderPassBeginInfo.renderPass = vkRenderPass;
		vkRenderPassBeginInfo.renderArea.offset.x = 0;
		vkRenderPassBeginInfo.renderArea.offset.y = 0;
		vkRenderPassBeginInfo.renderArea.extent.width = vkExtent2D_swapchain.width;
		vkRenderPassBeginInfo.renderArea.extent.height = vkExtent2D_swapchain.height;
		vkRenderPassBeginInfo.clearValueCount = _ARRAYSIZE(vkClearValue_array);
		vkRenderPassBeginInfo.pClearValues = vkClearValue_array;
		vkRenderPassBeginInfo.framebuffer = vkFramebuffer_array[i];

		//Begin the renderpass
		vkCmdBeginRenderPass(vkCommandBuffer_array[i], &vkRenderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);

		//Bind with the pipeline
		vkCmdBindPipeline(vkCommandBuffer_array[i], VK_PIPELINE_BIND_POINT_GRAPHICS, vkPipeline);

		//Bind descriptor Set with the pipeline
		vkCmdBindDescriptorSets(vkCommandBuffer_array[i],
			VK_PIPELINE_BIND_POINT_GRAPHICS,
			vkPipelineLayout,
			0,
			1,
			&vkDescriptorSet,
			0,
			NULL);

		//Bind with the vertex buffer
		//changes for multicolored triangle
		
		//************************************* Bind Vertex Position Buffer
		VkDeviceSize vkDeviceSize_offset_position[1];
		memset((void*)vkDeviceSize_offset_position, 0, sizeof(VkDeviceSize) * _ARRAYSIZE(vkDeviceSize_offset_position));

		vkCmdBindVertexBuffers(vkCommandBuffer_array[i], 0, 1, &vertexData_position.vkBuffer, vkDeviceSize_offset_position);

		//************************************* Bind Vertex Texture Buffer
		VkDeviceSize vkDeviceSize_offset_texcoords[1];
		memset((void*)vkDeviceSize_offset_texcoords, 0, sizeof(VkDeviceSize) * _ARRAYSIZE(vkDeviceSize_offset_texcoords));

		vkCmdBindVertexBuffers(vkCommandBuffer_array[i], 1, 1, &vertexData_texcoord.vkBuffer, vkDeviceSize_offset_texcoords);

		//*************************************************
		//Here we should call Vulkan Drawing Functions.
		vkCmdDraw(vkCommandBuffer_array[i], 36, 1, 0, 0); //4: index count, 5: index count

		//End Renderpass
		vkCmdEndRenderPass(vkCommandBuffer_array[i]);

		//End Command Buffer recording
		vkResult = vkEndCommandBuffer(vkCommandBuffer_array[i]);
		if (vkResult != VK_SUCCESS)
		{
			fprintf(gpFile, "buildCommandBuffers() >vkEndCommandBuffer() for %d Failed. %d\n", i, vkResult);
			return(vkResult);
		}
		else
		{
			fprintf(gpFile, "buildCommandBuffers() >vkEndCommandBuffer() for %d Successfull.\n", i);
		}
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}


//******************************************************************
// CALL BACK FUNCTION
//******************************************************************
VKAPI_ATTR VkBool32 VKAPI_CALL debugReportCallback(VkDebugReportFlagsEXT vkDebugReportFlagsEXT,
	VkDebugReportObjectTypeEXT vkDebugReportObjectTypeEXT,
	uint64_t object,
	size_t location,
	int32_t messageCode,
	const char* pLayerPrefix,
	const char* pMessage,
	void* pUserData)
{
	//code
	fprintf(gpFile, "RAMA_Validation: debugReportCallback() : %s (%d) = %s\n", pLayerPrefix, messageCode, pMessage);

	fprintf(gpFile, "\n***************************************************************************************\n\n");

	return(VK_FALSE);
}

//******************************************************************
//											  FBO-Related Functions
//******************************************************************

VkResult resize_FBO(int fbo_width, int fbo_height)
{
	//variable declarations
	VkResult vkResult = VK_SUCCESS;

	//Functions declarations
	VkResult createImagesAndImageViews_FBO(void);
	VkResult createRenderPass_FBO(void);
	VkResult createPipelineLayout_FBO(void);
	VkResult createPipeline_FBO(void);
	VkResult createFramebuffer_FBO(void);
	VkResult createCommandBuffer_FBO(void);
	VkResult buildCommandBuffer_FBO(void);

	//code
	if (fbo_height == 0)
		fbo_height = 1;

	//Check the 'bInitialized' variable
	if (bInitialized_FBO == FALSE)
	{
		fprintf(gpFile, "resize() > Initialization yet not completed or Failed.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}

	//As a recreation of swapchain is needed, we are going to repeat many steps of 
	// initialize() again, hence set bInitialized = FALSE, again.
	bInitialized_FBO = FALSE;

	//************************************************* Proper resize() definition
	//01-Set global 'winWidth' and 'winHeight' variables
	fboWidth = fbo_width;
	fboHeight = fbo_height;

	//03-Check presence of Swapchain
	if (vkSwapchainKHR == VK_NULL_HANDLE)
	{
		fprintf(gpFile, "resize() > Swapchain is already NULL, cannot proceed.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
	}

	//04-Destroy framebuffers
	if (vkFramebuffer_FBO)
	{
		vkDestroyFramebuffer(vkDevice, vkFramebuffer_FBO, NULL);
		vkFramebuffer_FBO = NULL;
		fprintf(gpFile, "resize_FBO() > vkDestroyFramebuffer_FBO() is done.\n");
	}

	//05-Destroy CommandBuffers

	if (vkCommandBuffer_FBO)
	{
		vkFreeCommandBuffers(vkDevice, vkCommandPool, 1, &vkCommandBuffer_FBO);
		vkCommandBuffer_FBO = NULL;
		fprintf(gpFile, "resize_FBO() > vkCommandBuffer_FBO is Freed.\n");
	}

	//06-Destroy Pipeline 
	if (vkPipeline_FBO)
	{
		vkDestroyPipeline(vkDevice, vkPipeline_FBO, NULL);
		vkPipeline_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkDestroyPipeline() for FBO is done.\n");
	}

	//07-Destroy pipeline layout
	if (vkPipelineLayout_FBO)
	{
		vkDestroyPipelineLayout(vkDevice, vkPipelineLayout_FBO, NULL);
		vkPipelineLayout_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkDestroyPipelineLayout() for FBO is done.\n");
	}
	//08-Destroy Renderpass
	if (vkRenderPass_FBO)
	{
		vkDestroyRenderPass(vkDevice, vkRenderPass_FBO, NULL);
		vkRenderPass_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkDestroyRenderPass() for FBO is done.\n");
	}

	// Depth image view
	if (vkImageView_depth_FBO)
	{
		vkDestroyImageView(vkDevice, vkImageView_depth_FBO, NULL);
		vkImageView_depth_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkDestroyImageView() Done for vkImageView_depth_FBO. \n");
	}

	// Destroy device memory for depth image
	if (vkDeviceMemory_depth_FBO)
	{
		vkFreeMemory(vkDevice, vkDeviceMemory_depth_FBO, NULL);
		vkDeviceMemory_depth_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkFreeMemory() Done for vkDeviceMemory_depth_FBO. \n");
	}

	//Destroy depth image
	if (vkImage_depth_FBO)
	{
		vkDestroyImage(vkDevice, vkImage_depth_FBO, NULL);
		vkImage_depth_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkDestroyImage() Done for vkImage_depth_FBO. \n");
	}

	//--- FBO Image-related
	if (vkSampler_FBO)
	{
		vkDestroySampler(vkDevice, vkSampler_FBO, NULL);
		vkSampler_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkDestroySampler() Done for vkSampler_FBO. \n");
	}

	if (vkImageView_FBO)
	{
		vkDestroyImageView(vkDevice, vkImageView_FBO, NULL);
		vkImageView_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkDestroyImageView() Done for vkImageView_FBO. \n");
	}

	if (vkDeviceMemory_FBO)
	{
		vkFreeMemory(vkDevice, vkDeviceMemory_FBO, NULL);
		vkDeviceMemory_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkFreeMemory() Done for vkDeviceMemory_FBO. \n");
	}

	if (vkImage_FBO)
	{
		vkDestroyImage(vkDevice, vkImage_FBO, NULL);
		vkImage_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "resize_FBO() > vkDestroyImage() Done for vkImage_FBO. \n");
	}

	//******* RECREATE FOR RESIZE *******

	//02-Create SwapchainImagesAndImageView
	vkResult = createImagesAndImageViews_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize_FBO() > createImagesAndImageViews_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//03-Create RenderPass
	vkResult = createRenderPass_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize_FBO() > createRenderPass_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//04-Create PipelineLayout
	vkResult = createPipelineLayout_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize_FBO() > createPipelineLayout_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//05-Create Pipeline
	vkResult = createPipeline_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize_FBO() > createPipeline_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//06-Create Framebuffer
	vkResult = createFramebuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize_FBO() > createFramebuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//07-Create CommandBuffer
	vkResult = createCommandBuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize_FBO() > createCommandBuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//08-Build Command Buffer
	vkResult = buildCommandBuffer_FBO();
	if (vkResult != VK_SUCCESS)
	{
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		fprintf(gpFile, "resize_FBO() > buildCommandBuffer_FBO() Failed. %d\n", vkResult);
		return(vkResult);
	}

	//*************************************************
	bInitialized_FBO = TRUE;
	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

void update_FBO(void)
{
	//code
	angleTeapot = angleTeapot + 0.5f;
	if (angleTeapot >= 360.0f)
		angleTeapot = angleTeapot - 360.0f;
}

void uninitialize_FBO(void)
{

	//Semaphore 
	if (vkSemaphore_FBO)
	{
		vkDestroySemaphore(vkDevice, vkSemaphore_FBO, NULL);
		vkSemaphore_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroySemaphore() for vkSemaphore_FBO is done.\n");
	}

	//Framebuffer
	vkDestroyFramebuffer(vkDevice, vkFramebuffer_FBO, NULL);

	if (vkFramebuffer_FBO)
	{
		vkDestroyFramebuffer(vkDevice, vkFramebuffer_FBO, NULL);
		vkFramebuffer_FBO = NULL;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyFramebuffer_FBO() is done.\n");
	}

	//Pipeline
	if (vkPipeline_FBO)
	{
		vkDestroyPipeline(vkDevice, vkPipeline_FBO, NULL);
		vkPipeline_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyPipeline() is done.\n");
	}

	//Renderpass
	if (vkRenderPass_FBO)
	{
		vkDestroyRenderPass(vkDevice, vkRenderPass_FBO, NULL);
		vkRenderPass_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyRenderPass() is done.\n");
	}

	// DescriptorPool --- when descriptor pool is destroyed, descriptor sets
	//created by that pool, get destroy implicitly.
	if (vkDescriptorPool_FBO)
	{
		vkDestroyDescriptorPool(vkDevice, vkDescriptorPool_FBO, NULL);
		vkDescriptorPool_FBO = VK_NULL_HANDLE;
		vkDescriptorSet_FBO = VK_NULL_HANDLE;

		fprintf(gpFile, "uninitialize_FBO() > vkDestroyDescriptorPool() is done Alongwith destruction of Descriptor sets.\n");
	}

	if (vkPipelineLayout_FBO)
	{
		vkDestroyPipelineLayout(vkDevice, vkPipelineLayout_FBO, NULL);
		vkPipelineLayout_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyPipelineLayout() is done.\n");
	}

	if (vkDescriptorSetLayout_FBO)
	{
		vkDestroyDescriptorSetLayout(vkDevice, vkDescriptorSetLayout_FBO, NULL);
		vkDescriptorSetLayout_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyDescriptorSetLayout() is done.\n");
	}

	//Destroy uniform buffer
	if (uniformData_FBO.vkBuffer)
	{
		vkDestroyBuffer(vkDevice, uniformData_FBO.vkBuffer, NULL);
		uniformData_FBO.vkBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > uniformData.vkBuffer is Destroyed.\n");
	}
	if (uniformData_FBO.vkDeviceMemory)
	{
		vkFreeMemory(vkDevice, uniformData_FBO.vkDeviceMemory, NULL);
		uniformData_FBO.vkDeviceMemory = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > uniformData.vkDeviceMemory is Freed.\n");
	}

	//Texture-related uninitializations
	if (vkSampler_texture_FBO)
	{
		vkDestroySampler(vkDevice, vkSampler_texture_FBO, NULL);
		vkSampler_texture_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroySampler() is successful for texture.\n");
	}

	if (vkImageView_texture_FBO)
	{
		vkDestroyImageView(vkDevice, vkImageView_texture_FBO, NULL);
		vkImageView_texture_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyImageViewr() is successful for texture.\n");
	}

	if (vkDeviceMemory_texture_FBO)
	{
		vkFreeMemory(vkDevice, vkDeviceMemory_texture_FBO, NULL);
		vkDeviceMemory_texture_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDeviceMemory_texture is Freed.\n");
	}

	if (vkImage_texture_FBO)
	{
		vkDestroyImage(vkDevice, vkImage_texture_FBO, NULL);
		vkImage_texture_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyImaage() is successful for texture.\n");
	}

	//Vertex Buffer --- Index
	if (vertexData_index_FBO.vkDeviceMemory)
	{
		vkFreeMemory(vkDevice, vertexData_index_FBO.vkDeviceMemory, NULL);
		vertexData_index_FBO.vkDeviceMemory = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vertexData_index.vkDeviceMemory is Freed.\n");
	}

	if (vertexData_index_FBO.vkBuffer)
	{
		vkDestroyBuffer(vkDevice, vertexData_index_FBO.vkBuffer, NULL);
		vertexData_index_FBO.vkBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vertexData_index.vkBuffer is Destroyed.\n");
	}

	//Vertex Buffer --- Texcoord
	if (vertexData_texcoord_FBO.vkDeviceMemory)
	{
		vkFreeMemory(vkDevice, vertexData_texcoord_FBO.vkDeviceMemory, NULL);
		vertexData_texcoord_FBO.vkDeviceMemory = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vertexData_texcoord.vkDeviceMemory is Freed.\n");
	}

	if (vertexData_texcoord_FBO.vkBuffer)
	{
		vkDestroyBuffer(vkDevice, vertexData_texcoord_FBO.vkBuffer, NULL);
		vertexData_texcoord_FBO.vkBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vertexData_texcoord.vkBuffer is Destroyed.\n");
	}

	//Vertex Buffer --- Normal
	if (vertexData_normal_FBO.vkDeviceMemory)
	{
		vkFreeMemory(vkDevice, vertexData_normal_FBO.vkDeviceMemory, NULL);
		vertexData_normal_FBO.vkDeviceMemory = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vertexData_normal.vkDeviceMemory is Freed.\n");
	}

	if (vertexData_normal_FBO.vkBuffer)
	{
		vkDestroyBuffer(vkDevice, vertexData_normal_FBO.vkBuffer, NULL);
		vertexData_normal_FBO.vkBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vertexData_normal.vkBuffer is Destroyed.\n");
	}

	//Vertex Buffer --- Position
	if (vertexData_position_FBO.vkDeviceMemory)
	{
		vkFreeMemory(vkDevice, vertexData_position_FBO.vkDeviceMemory, NULL);
		vertexData_position_FBO.vkDeviceMemory = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vertexData_position.vkDeviceMemory is Freed.\n");
	}

	if (vertexData_position_FBO.vkBuffer)
	{
		vkDestroyBuffer(vkDevice, vertexData_position_FBO.vkBuffer, NULL);
		vertexData_position_FBO.vkBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vertexData_position.vkBuffer is Destroyed.\n");
	}

	//---- Free malloc ed buffers
	if (pElements)
	{
		free(pElements);
		pElements = NULL;
	}

	if (pNormals)
	{
		free(pNormals);
		pNormals = NULL;
	}

	if (pTexcoords)
	{
		free(pTexcoords);
		pTexcoords = NULL;
	}

	//Shaders
	if (vkShaderModule_fragment_shader_FBO)
	{
		vkDestroyShaderModule(vkDevice, vkShaderModule_fragment_shader_FBO, NULL);
		vkShaderModule_fragment_shader_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkShaderModule_fragment_shader_FBO is Destroyed.\n");
	}

	if (vkShaderModule_vertex_shader_FBO)
	{
		vkDestroyShaderModule(vkDevice, vkShaderModule_vertex_shader_FBO, NULL);
		vkShaderModule_vertex_shader_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkShaderModule_vertex_shader_FBO is Destroyed.\n");
	}

	vkFreeCommandBuffers(vkDevice, vkCommandPool, 1, &vkCommandBuffer_FBO);

	if (vkCommandBuffer_FBO)
	{
		vkFreeCommandBuffers(vkDevice, vkCommandPool, 1, &vkCommandBuffer_FBO);
		vkCommandBuffer_FBO = NULL;
		fprintf(gpFile, "uninitialize_FBO() > vkCommandBuffer_FBO is Freed.\n");
	}

	// Depth image view
	if (vkImageView_depth_FBO)
	{
		vkDestroyImageView(vkDevice, vkImageView_depth_FBO, NULL);
		vkImageView_depth_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyImageView() Done for vkImageView_depth_FBO. \n");
	}

	// Destroy device memory for depth image
	if (vkDeviceMemory_depth_FBO)
	{
		vkFreeMemory(vkDevice, vkDeviceMemory_depth_FBO, NULL);
		vkDeviceMemory_depth_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkFreeMemory() Done for vkDeviceMemory_depth_FBO. \n");
	}

	//Destroy depth image
	if (vkImage_depth_FBO)
	{
		vkDestroyImage(vkDevice, vkImage_depth_FBO, NULL);
		vkImage_depth_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyImage() Done for vkImage_depth_FBO. \n");
	}

	if (vkSampler_FBO)
	{
		vkDestroySampler(vkDevice, vkSampler_FBO, NULL);
		vkSampler_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroySampler() Done for vkSampler_FBO. \n");
	}

	if (vkImageView_FBO)
	{
		vkDestroyImageView(vkDevice, vkImageView_FBO, NULL);
		vkImageView_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyImageView() Done for vkImageView_FBO. \n");
	}

	if (vkDeviceMemory_FBO)
	{
		vkFreeMemory(vkDevice, vkDeviceMemory_FBO, NULL);
		vkDeviceMemory_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkFreeMemory() Done for vkDeviceMemory_FBO. \n");
	}

	if (vkImage_FBO)
	{
		vkDestroyImage(vkDevice, vkImage_FBO, NULL);
		vkImage_FBO = VK_NULL_HANDLE;
		fprintf(gpFile, "uninitialize_FBO() > vkDestroyImage() Done for vkImage_FBO. \n");
	}

}

VkResult createImagesAndImageViews_FBO(void)
{
	//Functions prototypes --- For Depth

	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	vkFormat_color_FBO = vkFormat_color;
	vkFormat_depth_FBO = vkFormat_depth;

	//----------------------------------------------------------
	VkImageCreateInfo vkImageCreateInfo;
	memset((void*)&vkImageCreateInfo, 0, sizeof(VkImageCreateInfo));

	vkImageCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	vkImageCreateInfo.pNext = NULL;
	vkImageCreateInfo.flags = 0;
	vkImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;
	vkImageCreateInfo.format = vkFormat_color_FBO;
	vkImageCreateInfo.extent.width = fboWidth;
	vkImageCreateInfo.extent.height = fboHeight;
	vkImageCreateInfo.extent.depth = 1;
	vkImageCreateInfo.mipLevels = 1;
	vkImageCreateInfo.arrayLayers = 1;
	vkImageCreateInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	vkImageCreateInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
	vkImageCreateInfo.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;//DST = destination
	vkImageCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
	vkImageCreateInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

	vkResult = vkCreateImage(vkDevice, &vkImageCreateInfo, NULL, &vkImage_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkCreateImage() For FBO Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkCreateImage() For FBO Successfull.\n");
	}

	//Memory requirements for texture image
	VkMemoryRequirements vkMemoryRequirements_image;
	memset((void*)&vkMemoryRequirements_image, 0, sizeof(VkMemoryRequirements));

	vkGetImageMemoryRequirements(vkDevice, vkImage_FBO, &vkMemoryRequirements_image);

	VkMemoryAllocateInfo vkMemoryAllocateInfo_image;
	memset((void*)&vkMemoryAllocateInfo_image, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo_image.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo_image.pNext = NULL;
	vkMemoryAllocateInfo_image.allocationSize = vkMemoryRequirements_image.size;
	vkMemoryAllocateInfo_image.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements_image.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)
			{
				vkMemoryAllocateInfo_image.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements_image.memoryTypeBits >>= 1;
	}

	//call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo_image, NULL, &vkDeviceMemory_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkAllocateMemory() For FBO For Device only-visible image Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkAllocateMemory() For FBO For Device only-visible image  Successfull.\n");
	}

	//Bind Image memory
	vkResult = vkBindImageMemory(vkDevice, vkImage_FBO, vkDeviceMemory_FBO, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkBindImageMemory() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkBindImageMemory() For FBO Successfull.\n");
	}

	//08. Create image view for above texture.
	VkImageViewCreateInfo vkImageViewCreateInfo;

	memset((void*)&vkImageViewCreateInfo, 0, sizeof(VkImageViewCreateInfo));
	vkImageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	vkImageViewCreateInfo.pNext = NULL;
	vkImageViewCreateInfo.flags = 0;
	vkImageViewCreateInfo.format = vkFormat_color_FBO;
	vkImageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	vkImageViewCreateInfo.subresourceRange.baseMipLevel = 0;
	vkImageViewCreateInfo.subresourceRange.levelCount = 1;
	vkImageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
	vkImageViewCreateInfo.subresourceRange.layerCount = 1;
	vkImageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	vkImageViewCreateInfo.image = vkImage_FBO;

	vkResult = vkCreateImageView(vkDevice, &vkImageViewCreateInfo, NULL, &vkImageView_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkCreateImageView() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkCreateImageView() For FBO Successfull.\n");
	}

	//09. Create texture sampler for above image.
	VkSamplerCreateInfo vkSamplerCreateInfo;
	memset((void*)&vkSamplerCreateInfo, 0, sizeof(VkSamplerCreateInfo));

	vkSamplerCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	vkSamplerCreateInfo.pNext = NULL;
	vkSamplerCreateInfo.magFilter = VK_FILTER_LINEAR;
	vkSamplerCreateInfo.minFilter = VK_FILTER_LINEAR;
	vkSamplerCreateInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
	vkSamplerCreateInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	vkSamplerCreateInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	vkSamplerCreateInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	vkSamplerCreateInfo.anisotropyEnable = VK_FALSE;
	vkSamplerCreateInfo.maxAnisotropy = 16;
	vkSamplerCreateInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
	vkSamplerCreateInfo.unnormalizedCoordinates = VK_FALSE;
	vkSamplerCreateInfo.compareEnable = VK_FALSE;
	vkSamplerCreateInfo.compareOp = VK_COMPARE_OP_ALWAYS;

	vkResult = vkCreateSampler(vkDevice, &vkSamplerCreateInfo, NULL, &vkSampler_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkCreateSampler() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkCreateSampler() For FBO Successfull.\n");
	}

	//========================= FOR DEPTH IMAGE 

	//For depth image, initialize VkImageCreateInfo.
	memset((void*)&vkImageCreateInfo, 0, sizeof(VkImageCreateInfo));

	vkImageCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	vkImageCreateInfo.pNext = NULL;
	vkImageCreateInfo.flags = 0;
	vkImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;
	vkImageCreateInfo.format = vkFormat_depth_FBO;
	vkImageCreateInfo.extent.width = winWidth;
	vkImageCreateInfo.extent.height = winHeight;
	vkImageCreateInfo.extent.depth = 1;
	vkImageCreateInfo.mipLevels = 1;
	vkImageCreateInfo.arrayLayers = 1;
	vkImageCreateInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	vkImageCreateInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
	vkImageCreateInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;

	vkResult = vkCreateImage(vkDevice, &vkImageCreateInfo, NULL, &vkImage_depth_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkCreateImage() For FBO Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkCreateImage() For FBO  Successfull.\n");
	}

	//Memory requirements for depth image
	VkMemoryRequirements vkMemoryRequirements;
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetImageMemoryRequirements(vkDevice, vkImage_depth, &vkMemoryRequirements);

	//To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	VkMemoryAllocateInfo vkMemoryAllocateInfo;
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &vkDeviceMemory_depth_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkAllocateMemory() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkAllocateMemory() For FBO Successfull.\n");
	}

	//Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindImageMemory(vkDevice, vkImage_depth_FBO, vkDeviceMemory_depth_FBO, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkBindBufferMemory() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkBindBufferMemory() For FBO Successfull.\n");
	}

	//Create ImageView for above depth imagel
	memset((void*)&vkImageViewCreateInfo, 0, sizeof(VkImageViewCreateInfo));
	vkImageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	vkImageViewCreateInfo.pNext = NULL;
	vkImageViewCreateInfo.flags = 0;
	vkImageViewCreateInfo.format = vkFormat_depth_FBO;
	vkImageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
	vkImageViewCreateInfo.subresourceRange.baseMipLevel = 0;
	vkImageViewCreateInfo.subresourceRange.levelCount = 1;
	vkImageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
	vkImageViewCreateInfo.subresourceRange.layerCount = 1;
	vkImageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	vkImageViewCreateInfo.image = vkImage_depth;

	vkResult = vkCreateImageView(vkDevice, &vkImageViewCreateInfo, NULL, &vkImageView_depth_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkCreateImageView() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createImagesAndImageViews() > vkCreateImageView() For FBO Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createCommandBuffer_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01. Declare and initialize struct VkCommandBufferAllocateInfo. The number of command buffers are conventionally equal 
	// to the number of swapchain images.
	VkCommandBufferAllocateInfo vkCommandBufferAllocateInfo;
	memset((void*)&vkCommandBufferAllocateInfo, 0, sizeof(VkCommandBufferAllocateInfo));
	vkCommandBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	vkCommandBufferAllocateInfo.pNext = NULL;
	vkCommandBufferAllocateInfo.commandPool = vkCommandPool;
	vkCommandBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	vkCommandBufferAllocateInfo.commandBufferCount = 1;

	vkResult = vkAllocateCommandBuffers(vkDevice, &vkCommandBufferAllocateInfo, &vkCommandBuffer_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createCommandBuffers() > vkAllocateCommandBuffers() Failed. \n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createCommandBuffers() > vkAllocateCommandBuffers() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createVertexBuffer_FBO()
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//Code
	//03-Implement this user defined function, inside it first declare our triangle's position array.

	//================================================== POSITION
	//04-Memset our global vertexData_position
	memset((void*)&vertexData_position_FBO, 0, sizeof(VertexData));

	//05. Declare and memset struct VkBufferCreateInfo. It has 8 members, we will use 5. Out of
	//these, 2 are very important. 1 : Usage, 2 : Size.
	VkBufferCreateInfo vkBufferCreateInfo;
	memset((void*)&vkBufferCreateInfo, 0, sizeof(VkBufferCreateInfo));
	vkBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo.pNext = NULL;
	vkBufferCreateInfo.flags = 0;//valid flags are used in scattered buffer - sparse buffer.
	vkBufferCreateInfo.size = sizeof(float) * 3 * numVerts;
	vkBufferCreateInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

	//06. Call vkCreateBuffer() vulkan API, in the .vkBuffer member of our global structure.
	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo, NULL, &vertexData_position_FBO.vkBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() For position_FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() For position_FBO Successfull.\n");
	}

	//07. Declare and memset struct VkMemoryRequirements, and then call vkGetBufferMemoryRequirements() to get the memory requirements.
	VkMemoryRequirements vkMemoryRequirements;
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, vertexData_position_FBO.vkBuffer, &vkMemoryRequirements);

	//08- To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	VkMemoryAllocateInfo vkMemoryAllocateInfo;
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//09.call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &vertexData_position_FBO.vkDeviceMemory);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() For position_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() For position_FBO Successfull.\n");
	}

	//10. Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindBufferMemory(vkDevice, vertexData_position_FBO.vkBuffer, vertexData_position_FBO.vkDeviceMemory, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() For position_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() For position_FBO Successfull.\n");
	}

	//11. Declare a local void* buffer-"data" and call vkMapMemory() to map our device memory object handle to this data.
	void* data = NULL;
	vkResult = vkMapMemory(vkDevice, vertexData_position_FBO.vkDeviceMemory, 0, vkMemoryAllocateInfo.allocationSize, 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() >vkMapMemory() For position_FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkMapMemory() For position_FBO Successfull.\n");
	}

	//12. Now to do actual Memory Mapped I/O, call memcpy().
	memcpy(data, pPositions, sizeof(float) * 3 * numVerts);

	//13. To complete this Memory mapped I/O, finally call vkUnmapMemory() API.
	vkUnmapMemory(vkDevice, vertexData_position_FBO.vkDeviceMemory);

	//================================================== NORMALS
	//04-Memset our global vertexData_normal
	memset((void*)&vertexData_normal_FBO, 0, sizeof(VertexData));

	//05. Declare and memset struct VkBufferCreateInfo. It has 8 members, we will use 5. Out of
	//these, 2 are very important. 1 : Usage, 2 : Size.
	memset((void*)&vkBufferCreateInfo, 0, sizeof(VkBufferCreateInfo));
	vkBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo.pNext = NULL;
	vkBufferCreateInfo.flags = 0;//valid flags are used in scattered buffer - sparse buffer.
	vkBufferCreateInfo.size = sizeof(float) * 3 * numVerts;
	vkBufferCreateInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

	//06. Call vkCreateBuffer() vulkan API, in the .vkBuffer member of our global structure.
	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo, NULL, &vertexData_normal_FBO.vkBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() For normals_FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() For normals_FBO Successfull.\n");
	}

	//07. Declare and memset struct VkMemoryRequirements, and then call vkGetBufferMemoryRequirements() to get the memory requirements.
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, vertexData_normal_FBO.vkBuffer, &vkMemoryRequirements);

	//08- To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//09.call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &vertexData_normal_FBO.vkDeviceMemory);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() For normals_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() For normals_FBO Successfull.\n");
	}

	//10. Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindBufferMemory(vkDevice, vertexData_normal_FBO.vkBuffer, vertexData_normal_FBO.vkDeviceMemory, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() For normals_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() For normals_FBO Successfull.\n");
	}

	//11. Declare a local void* buffer-"data" and call vkMapMemory() to map our device memory object handle to this data.
	vkResult = vkMapMemory(vkDevice, vertexData_normal_FBO.vkDeviceMemory, 0, vkMemoryAllocateInfo.allocationSize, 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() >vkMapMemory() For normals_FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkMapMemory() For normals_FBO Successfull.\n");
	}

	//12. Now to do actual Memory Mapped I/O, call memcpy().
	memcpy(data, pNormals, sizeof(float) * 3 * numVerts);

	//13. To complete this Memory mapped I/O, finally call vkUnmapMemory() API.
	vkUnmapMemory(vkDevice, vertexData_normal_FBO.vkDeviceMemory);

	//================================================== TEXCOORDS
	//04-Memset our global vertexData_texcoord
	memset((void*)&vertexData_texcoord_FBO, 0, sizeof(VertexData));

	//05. Declare and memset struct VkBufferCreateInfo. It has 8 members, we will use 5. Out of
	//these, 2 are very important. 1 : Usage, 2 : Size.
	memset((void*)&vkBufferCreateInfo, 0, sizeof(VkBufferCreateInfo));
	vkBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo.pNext = NULL;
	vkBufferCreateInfo.flags = 0;//valid flags are used in scattered buffer - sparse buffer.
	vkBufferCreateInfo.size = sizeof(float) * 2 * numVerts;
	vkBufferCreateInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

	//06. Call vkCreateBuffer() vulkan API, in the .vkBuffer member of our global structure.
	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo, NULL, &vertexData_texcoord_FBO.vkBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() For texcoord_FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() For texcoord_FBO Successfull.\n");
	}

	//07. Declare and memset struct VkMemoryRequirements, and then call vkGetBufferMemoryRequirements() to get the memory requirements.
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, vertexData_texcoord_FBO.vkBuffer, &vkMemoryRequirements);

	//08- To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//09.call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &vertexData_texcoord_FBO.vkDeviceMemory);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() For texcoord_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() For texcoord_FBO Successfull.\n");
	}

	//10. Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindBufferMemory(vkDevice, vertexData_texcoord_FBO.vkBuffer, vertexData_texcoord_FBO.vkDeviceMemory, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() For texcoord_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() For texcoord_FBO Successfull.\n");
	}

	//11. Declare a local void* buffer-"data" and call vkMapMemory() to map our device memory object handle to this data.
	vkResult = vkMapMemory(vkDevice, vertexData_texcoord_FBO.vkDeviceMemory, 0, vkMemoryAllocateInfo.allocationSize, 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() >vkMapMemory() For texcoord_FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkMapMemory() For texcoord_FBO Successfull.\n");
	}

	//12. Now to do actual Memory Mapped I/O, call memcpy().
	memcpy(data, pTexcoords, sizeof(float) * 2 * numVerts);

	//13. To complete this Memory mapped I/O, finally call vkUnmapMemory() API.
	vkUnmapMemory(vkDevice, vertexData_texcoord_FBO.vkDeviceMemory);

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createIndexBuffer_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code

	//***********************
	//POSITION INDEX BUFFER

	//04-Memset our global vertexData_index
	memset((void*)&vertexData_index_FBO, 0, sizeof(VertexData));

	//05. Declare and memset struct VkBufferCreateInfo. It has 8 members, we will use 5. Out of
	//these, 2 are very important. 1 : Usage, 2 : Size.
	VkBufferCreateInfo vkBufferCreateInfo;
	memset((void*)&vkBufferCreateInfo, 0, sizeof(VkBufferCreateInfo));
	vkBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo.pNext = NULL;
	vkBufferCreateInfo.flags = 0;//valid flags are used in scattered buffer - sparse buffer.
	vkBufferCreateInfo.size = sizeof(unsigned int) * numElements;
	vkBufferCreateInfo.usage = VK_BUFFER_USAGE_INDEX_BUFFER_BIT;

	//06. Call vkCreateBuffer() vulkan API, in the .vkBuffer member of our global structure.
	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo, NULL, &vertexData_index_FBO.vkBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() for IndexBuffer_FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkCreateBuffer() for IndexBuffer_FBO Successfull.\n");
	}

	//07. Declare and memset struct VkMemoryRequirements, and then call vkGetBufferMemoryRequirements() to get the memory requirements.
	VkMemoryRequirements vkMemoryRequirements;
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, vertexData_index_FBO.vkBuffer, &vkMemoryRequirements);

	//08- To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	VkMemoryAllocateInfo vkMemoryAllocateInfo;
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//09.call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &vertexData_index_FBO.vkDeviceMemory);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() for IndexBuffer_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkAllocateMemory() for IndexBuffer_FBO Successfull.\n");
	}

	//10. Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindBufferMemory(vkDevice, vertexData_index_FBO.vkBuffer, vertexData_index_FBO.vkDeviceMemory, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() for IndexBuffer_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkBindBufferMemory() for IndexBuffer_FBO Successfull.\n");
	}

	//11. Declare a local void* buffer-"data" and call vkMapMemory() to map our device memory object handle to this data.
	void* data = NULL;
	data = NULL;
	vkResult = vkMapMemory(vkDevice, vertexData_index_FBO.vkDeviceMemory, 0, vkMemoryAllocateInfo.allocationSize, 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createVertexBuffer() >vkMapMemory() for IndexBuffer_FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createVertexBuffer() > vkMapMemory() for IndexBuffer_FBO Successfull.\n");
	}

	//12. Now to do actual Memory Mapped I/O, call memcpy().
	memcpy(data, pElements, sizeof(unsigned int) * numElements);

	//13. To complete this Memory mapped I/O, finally call vkUnmapMemory() API.
	vkUnmapMemory(vkDevice, vertexData_index_FBO.vkDeviceMemory);


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createTexture_FBO(const char* textureFileName)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01. Get image info like width, height, number of channels(RGBA) and actual image data, 
	//using functions in stb_image.h.
	FILE* fp = NULL;
	fp = fopen(textureFileName, "rb");//rb = read and binary
	if (fp == NULL)
	{
		fprintf(gpFile, "fopen Failed to open the Marble.png for reading.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}

	uint8_t* image_data = NULL;
	int texture_width, texture_height, texture_channels;
	image_data = stbi_load_from_file(fp, &texture_width, &texture_height, &texture_channels, STBI_rgb_alpha);
	if ((image_data == NULL) || texture_width <= 0 || texture_height <= 0 || texture_channels <= 0)
	{
		fprintf(gpFile, "stbi_load_from_file() Failed to get the Marble.png data.\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}

	VkDeviceSize image_size = texture_width * texture_height * 4;//4 = RGBA

	//02. Put above image info into a staging buffer.
	VkBuffer vkBuffer_stagingBuffer = VK_NULL_HANDLE;
	VkDeviceMemory vkDeviceMemory_stagingBuffer = VK_NULL_HANDLE;
	VkBufferCreateInfo vkBufferCreateInfo_stagingBuffer;
	memset((void*)&vkBufferCreateInfo_stagingBuffer, 0, sizeof(VkBufferCreateInfo));

	vkBufferCreateInfo_stagingBuffer.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo_stagingBuffer.pNext = NULL;
	vkBufferCreateInfo_stagingBuffer.flags = 0;
	vkBufferCreateInfo_stagingBuffer.size = image_size;
	vkBufferCreateInfo_stagingBuffer.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;//This buffer is our source = SRC
	vkBufferCreateInfo_stagingBuffer.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo_stagingBuffer, NULL, &vkBuffer_stagingBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkCreateBuffer() for stagingBuffer Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkCreateBuffer() for stagingBuffer Successfull.\n");
	}

	VkMemoryRequirements vkMemoryRequirements_stagingBuffer;
	memset((void*)&vkMemoryRequirements_stagingBuffer, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, vkBuffer_stagingBuffer, &vkMemoryRequirements_stagingBuffer);

	VkMemoryAllocateInfo vkMemoryAllocateInfo_stagingBuffer;
	memset((void*)&vkMemoryAllocateInfo_stagingBuffer, 0, sizeof(VkMemoryAllocateInfo));

	vkMemoryAllocateInfo_stagingBuffer.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo_stagingBuffer.pNext = NULL;
	vkMemoryAllocateInfo_stagingBuffer.allocationSize = vkMemoryRequirements_stagingBuffer.size;
	vkMemoryAllocateInfo_stagingBuffer.memoryTypeIndex = 0;

	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements_stagingBuffer.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
			{
				vkMemoryAllocateInfo_stagingBuffer.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements_stagingBuffer.memoryTypeBits >>= 1;
	}

	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo_stagingBuffer, NULL, &vkDeviceMemory_stagingBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkAllocateMemory() for stagingBuffer Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkAllocateMemory() for stagingBuffer Successfull.\n");
	}

	vkResult = vkBindBufferMemory(vkDevice, vkBuffer_stagingBuffer, vkDeviceMemory_stagingBuffer, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkBindBufferMemory() for stagingBuffer Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkBindBufferMemory() for stagingBuffer Successfull.\n");
	}

	void* data = NULL;
	vkResult = vkMapMemory(vkDevice, vkDeviceMemory_stagingBuffer, 0, image_size, 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkMapMemory() for stagingBuffer Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkMapMemory() for stagingBuffer Successfull.\n");
	}

	memcpy(data, image_data, image_size);

	vkUnmapMemory(vkDevice, vkDeviceMemory_stagingBuffer);

	//As copying of image data is done into the staging buffer, now we 
	// can free the actual image data given by stb.
	stbi_image_free(image_data);
	image_data = NULL;
	fprintf(gpFile, "createTexture() > stbi_image_free() for stagingBuffer Successfull.\n");

	//03. Create "Device only - visible", empty but enough sized VkImage equal to the sizeof the image
	//(image width * image height).
	VkImageCreateInfo vkImageCreateInfo;
	memset((void*)&vkImageCreateInfo, 0, sizeof(VkImageCreateInfo));

	vkImageCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	vkImageCreateInfo.pNext = NULL;
	vkImageCreateInfo.flags = 0;
	vkImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;
	vkImageCreateInfo.format = VK_FORMAT_R8G8B8A8_UNORM;
	vkImageCreateInfo.extent.width = texture_width;
	vkImageCreateInfo.extent.height = texture_height;
	vkImageCreateInfo.extent.depth = 1;
	vkImageCreateInfo.mipLevels = 1;
	vkImageCreateInfo.arrayLayers = 1;
	vkImageCreateInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	vkImageCreateInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
	vkImageCreateInfo.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;//DST = destination
	vkImageCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
	vkImageCreateInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

	vkResult = vkCreateImage(vkDevice, &vkImageCreateInfo, NULL, &vkImage_texture_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkCreateImage() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkCreateImage()  Successfull.\n");
	}

	//Memory requirements for texture image
	VkMemoryRequirements vkMemoryRequirements_image;
	memset((void*)&vkMemoryRequirements_image, 0, sizeof(VkMemoryRequirements));

	vkGetImageMemoryRequirements(vkDevice, vkImage_texture_FBO, &vkMemoryRequirements_image);

	VkMemoryAllocateInfo vkMemoryAllocateInfo_image;
	memset((void*)&vkMemoryAllocateInfo_image, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo_image.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo_image.pNext = NULL;
	vkMemoryAllocateInfo_image.allocationSize = vkMemoryRequirements_image.size;
	vkMemoryAllocateInfo_image.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements_image.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)
			{
				vkMemoryAllocateInfo_image.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements_image.memoryTypeBits >>= 1;
	}

	//call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo_image, NULL, &vkDeviceMemory_texture_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkAllocateMemory() For Device only-visible image Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkAllocateMemory() For Device only-visible image  Successfull.\n");
	}

	//Bind Image memory
	vkResult = vkBindImageMemory(vkDevice, vkImage_texture_FBO, vkDeviceMemory_texture_FBO, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkBindImageMemory() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkBindImageMemory() Successfull.\n");
	}

	//04. Send "image transition layout" to the Vulkan / GPU before the actual staging buffer from 
	//step - 2 to the empty VkImage from step - 3 (image copy) using "pipeline barrier".

	VkCommandBufferAllocateInfo vkCommandBufferAllocateInfo_transition_image_layout;
	memset((void*)&vkCommandBufferAllocateInfo_transition_image_layout, 0, sizeof(VkCommandBufferAllocateInfo));
	vkCommandBufferAllocateInfo_transition_image_layout.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	vkCommandBufferAllocateInfo_transition_image_layout.pNext = NULL;
	vkCommandBufferAllocateInfo_transition_image_layout.commandPool = vkCommandPool;
	vkCommandBufferAllocateInfo_transition_image_layout.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	vkCommandBufferAllocateInfo_transition_image_layout.commandBufferCount = 1;

	VkCommandBuffer vkCommandBuffer_transition_image_layout = VK_NULL_HANDLE;
	vkResult = vkAllocateCommandBuffers(vkDevice, &vkCommandBufferAllocateInfo_transition_image_layout, &vkCommandBuffer_transition_image_layout);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkAllocateCommandBuffers() Failed. (%d)\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkAllocateCommandBuffers() Successfull.\n");
	}

	VkCommandBufferBeginInfo vkCommandBufferBeginInfo_transition_image_layout;
	memset((void*)&vkCommandBufferBeginInfo_transition_image_layout, 0, sizeof(VkCommandBufferBeginInfo));

	vkCommandBufferBeginInfo_transition_image_layout.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	vkCommandBufferBeginInfo_transition_image_layout.pNext = NULL;
	vkCommandBufferBeginInfo_transition_image_layout.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

	vkResult = vkBeginCommandBuffer(vkCommandBuffer_transition_image_layout, &vkCommandBufferBeginInfo_transition_image_layout);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > >vkBeginCommandBuffer() for Buffer Copy Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkBeginCommandBuffer() for Buffer Copy Successfull.\n");
	}

	// ---
	VkPipelineStageFlags vkPipelineStageFlags_source = 0;
	VkPipelineStageFlags vkPipelineStageFlags_destination = 0;
	VkImageMemoryBarrier vkImageMemoryBarrier;
	memset((void*)&vkImageMemoryBarrier, 0, sizeof(VkImageMemoryBarrier));

	vkImageMemoryBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
	vkImageMemoryBarrier.pNext = NULL;
	vkImageMemoryBarrier.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	vkImageMemoryBarrier.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
	vkImageMemoryBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	vkImageMemoryBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	vkImageMemoryBarrier.image = vkImage_texture_FBO;
	vkImageMemoryBarrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	vkImageMemoryBarrier.subresourceRange.baseArrayLayer = 0;
	vkImageMemoryBarrier.subresourceRange.baseMipLevel = 0;
	vkImageMemoryBarrier.subresourceRange.layerCount = 1;
	vkImageMemoryBarrier.subresourceRange.levelCount = 1;

	if (vkImageMemoryBarrier.oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && vkImageMemoryBarrier.newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
	{
		vkImageMemoryBarrier.srcAccessMask = 0;
		vkImageMemoryBarrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		vkPipelineStageFlags_source = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		vkPipelineStageFlags_destination = VK_PIPELINE_STAGE_TRANSFER_BIT;
	}
	else if (vkImageMemoryBarrier.oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && vkImageMemoryBarrier.newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
	{
		vkImageMemoryBarrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;;
		vkImageMemoryBarrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
		vkPipelineStageFlags_source = VK_PIPELINE_STAGE_TRANSFER_BIT;
		vkPipelineStageFlags_destination = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	}
	else
	{
		fprintf(gpFile, "createTexture() Unsupported texture layout transition.\n");
		return(VK_ERROR_INITIALIZATION_FAILED);
	}

	vkCmdPipelineBarrier(vkCommandBuffer_transition_image_layout,
		vkPipelineStageFlags_source,
		vkPipelineStageFlags_destination,
		0,
		0,
		NULL,
		0,
		NULL,
		1,
		&vkImageMemoryBarrier);

	vkResult = vkEndCommandBuffer(vkCommandBuffer_transition_image_layout);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkEndCommandBuffer() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkEndCommandBuffer() Successfull.\n");
	}

	VkSubmitInfo vkSubmitInfo_transition_image_layout;
	memset((void*)&vkSubmitInfo_transition_image_layout, 0, sizeof(VkSubmitInfo));

	vkSubmitInfo_transition_image_layout.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	vkSubmitInfo_transition_image_layout.pNext = NULL;
	vkSubmitInfo_transition_image_layout.commandBufferCount = 1;
	vkSubmitInfo_transition_image_layout.pCommandBuffers = &vkCommandBuffer_transition_image_layout;

	vkResult = vkQueueSubmit(vkQueue,
		1,//how many
		&vkSubmitInfo_transition_image_layout,
		VK_NULL_HANDLE);

	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkQueueSubmit() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkQueueSubmit() Successfull.\n");
	}

	vkResult = vkQueueWaitIdle(vkQueue);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkQueueWaitIdle() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkQueueWaitIdle() Successfull.\n");
	}

	vkFreeCommandBuffers(vkDevice, vkCommandPool, 1, &vkCommandBuffer_transition_image_layout);
	vkCommandBuffer_transition_image_layout = VK_NULL_HANDLE;
	fprintf(gpFile, "createTexture() > vkFreeCommandBuffers() is done.\n");

	//05. Now actually copy the image data from stagin buffer to the empty VkImage.

	VkCommandBufferAllocateInfo vkCommandBufferAllocateInfo_buffer_to_image_copy;
	memset((void*)&vkCommandBufferAllocateInfo_buffer_to_image_copy, 0, sizeof(VkCommandBufferAllocateInfo));
	vkCommandBufferAllocateInfo_buffer_to_image_copy.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	vkCommandBufferAllocateInfo_buffer_to_image_copy.pNext = NULL;
	vkCommandBufferAllocateInfo_buffer_to_image_copy.commandPool = vkCommandPool;
	vkCommandBufferAllocateInfo_buffer_to_image_copy.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	vkCommandBufferAllocateInfo_buffer_to_image_copy.commandBufferCount = 1;

	VkCommandBuffer vkCommandBuffer_buffer_to_image_copy = VK_NULL_HANDLE;
	vkResult = vkAllocateCommandBuffers(vkDevice, &vkCommandBufferAllocateInfo_buffer_to_image_copy, &vkCommandBuffer_buffer_to_image_copy);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkAllocateCommandBuffers() to copy image data from staging buffer Failed. (%d)\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkAllocateCommandBuffers() to copy image data from staging buffer Successfull.\n");
	}

	VkCommandBufferBeginInfo vkCommandBufferBeginInfo_buffer_to_image_copy;
	memset((void*)&vkCommandBufferBeginInfo_buffer_to_image_copy, 0, sizeof(VkCommandBufferBeginInfo));

	vkCommandBufferBeginInfo_buffer_to_image_copy.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	vkCommandBufferBeginInfo_buffer_to_image_copy.pNext = NULL;
	vkCommandBufferBeginInfo_buffer_to_image_copy.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

	vkResult = vkBeginCommandBuffer(vkCommandBuffer_buffer_to_image_copy, &vkCommandBufferBeginInfo_buffer_to_image_copy);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > >vkBeginCommandBuffer() to copy image data from staging buffer Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkBeginCommandBuffer() to copy image data from staging buffer Successfull.\n");
	}

	VkBufferImageCopy vkBufferImageCopy;
	memset((void*)&vkBufferImageCopy, 0, sizeof(VkBufferImageCopy));
	vkBufferImageCopy.bufferOffset = 0;
	vkBufferImageCopy.bufferRowLength = 0;
	vkBufferImageCopy.bufferImageHeight = 0;
	vkBufferImageCopy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	vkBufferImageCopy.imageSubresource.mipLevel = 0;
	vkBufferImageCopy.imageSubresource.baseArrayLayer = 0;
	vkBufferImageCopy.imageSubresource.layerCount = 1;
	//vkBufferImageCopy.imageSubresource.levelCount = 1;
	vkBufferImageCopy.imageOffset.x = 0;
	vkBufferImageCopy.imageOffset.y = 0;
	vkBufferImageCopy.imageOffset.z = 0;
	vkBufferImageCopy.imageExtent.width = texture_width;
	vkBufferImageCopy.imageExtent.height = texture_height;
	vkBufferImageCopy.imageExtent.depth = 1;

	vkCmdCopyBufferToImage(vkCommandBuffer_buffer_to_image_copy,
		vkBuffer_stagingBuffer,
		vkImage_texture_FBO,
		VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
		1,
		&vkBufferImageCopy);

	vkResult = vkEndCommandBuffer(vkCommandBuffer_buffer_to_image_copy);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkEndCommandBuffer() to copy image data from staging buffer Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkEndCommandBuffer() to copy image data from staging buffer Successfull.\n");
	}

	VkSubmitInfo vkSubmitInfo_buffer_to_image_copy;
	memset((void*)&vkSubmitInfo_buffer_to_image_copy, 0, sizeof(VkSubmitInfo));

	vkSubmitInfo_buffer_to_image_copy.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	vkSubmitInfo_buffer_to_image_copy.pNext = NULL;
	vkSubmitInfo_buffer_to_image_copy.commandBufferCount = 1;
	vkSubmitInfo_buffer_to_image_copy.pCommandBuffers = &vkCommandBuffer_buffer_to_image_copy;

	vkResult = vkQueueSubmit(vkQueue,
		1,//how many
		&vkSubmitInfo_buffer_to_image_copy,
		VK_NULL_HANDLE);

	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkQueueSubmit() to copy image data from staging buffer Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkQueueSubmit() to copy image data from staging buffer Successfull.\n");
	}

	vkResult = vkQueueWaitIdle(vkQueue);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkQueueWaitIdle() to copy image data from staging buffer Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkQueueWaitIdle() to copy image data from staging buffer Successfull.\n");
	}

	vkFreeCommandBuffers(vkDevice, vkCommandPool, 1, &vkCommandBuffer_buffer_to_image_copy);
	vkCommandBuffer_buffer_to_image_copy = VK_NULL_HANDLE;
	fprintf(gpFile, "createTexture() > vkFreeCommandBuffers() to copy image data from staging buffer is done.\n");

	//06. Now again do image layout transition (similar to the 04.) for correct reading / writing 
	//(retrieval)of image data by the shaders.

	memset((void*)&vkCommandBufferAllocateInfo_transition_image_layout, 0, sizeof(VkCommandBufferAllocateInfo));
	vkCommandBufferAllocateInfo_transition_image_layout.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	vkCommandBufferAllocateInfo_transition_image_layout.pNext = NULL;
	vkCommandBufferAllocateInfo_transition_image_layout.commandPool = vkCommandPool;
	vkCommandBufferAllocateInfo_transition_image_layout.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	vkCommandBufferAllocateInfo_transition_image_layout.commandBufferCount = 1;

	vkCommandBuffer_transition_image_layout = VK_NULL_HANDLE;
	vkResult = vkAllocateCommandBuffers(vkDevice, &vkCommandBufferAllocateInfo_transition_image_layout, &vkCommandBuffer_transition_image_layout);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkAllocateCommandBuffers() FOR STAGE 06 Failed. (%d)\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkAllocateCommandBuffers() FOR STAGE 06 Successfull.\n");
	}

	memset((void*)&vkCommandBufferBeginInfo_transition_image_layout, 0, sizeof(VkCommandBufferBeginInfo));

	vkCommandBufferBeginInfo_transition_image_layout.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	vkCommandBufferBeginInfo_transition_image_layout.pNext = NULL;
	vkCommandBufferBeginInfo_transition_image_layout.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

	vkResult = vkBeginCommandBuffer(vkCommandBuffer_transition_image_layout, &vkCommandBufferBeginInfo_transition_image_layout);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > >vkBeginCommandBuffer() FOR STAGE 06 Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkBeginCommandBuffer() FOR STAGE 06 Successfull.\n");
	}

	// ---
	vkPipelineStageFlags_source = 0;
	vkPipelineStageFlags_destination = 0;

	memset((void*)&vkImageMemoryBarrier, 0, sizeof(VkImageMemoryBarrier));

	vkImageMemoryBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
	vkImageMemoryBarrier.pNext = NULL;
	vkImageMemoryBarrier.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
	vkImageMemoryBarrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	vkImageMemoryBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	vkImageMemoryBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	vkImageMemoryBarrier.image = vkImage_texture_FBO;
	vkImageMemoryBarrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	vkImageMemoryBarrier.subresourceRange.baseArrayLayer = 0;
	vkImageMemoryBarrier.subresourceRange.baseMipLevel = 0;
	vkImageMemoryBarrier.subresourceRange.layerCount = 1;
	vkImageMemoryBarrier.subresourceRange.levelCount = 1;

	if (vkImageMemoryBarrier.oldLayout == VK_IMAGE_LAYOUT_UNDEFINED && vkImageMemoryBarrier.newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
	{
		vkImageMemoryBarrier.srcAccessMask = 0;
		vkImageMemoryBarrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		vkPipelineStageFlags_source = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		vkPipelineStageFlags_destination = VK_PIPELINE_STAGE_TRANSFER_BIT;
	}
	else if (vkImageMemoryBarrier.oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && vkImageMemoryBarrier.newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
	{
		vkImageMemoryBarrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;;
		vkImageMemoryBarrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
		vkPipelineStageFlags_source = VK_PIPELINE_STAGE_TRANSFER_BIT;
		vkPipelineStageFlags_destination = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	}
	else
	{
		fprintf(gpFile, "createTexture() Unsupported texture layout transition.\n");
		return(VK_ERROR_INITIALIZATION_FAILED);
	}

	vkCmdPipelineBarrier(vkCommandBuffer_transition_image_layout,
		vkPipelineStageFlags_source,
		vkPipelineStageFlags_destination,
		0,
		0,
		NULL,
		0,
		NULL,
		1,
		&vkImageMemoryBarrier);

	vkResult = vkEndCommandBuffer(vkCommandBuffer_transition_image_layout);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkEndCommandBuffer() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkEndCommandBuffer() Successfull.\n");
	}

	memset((void*)&vkSubmitInfo_transition_image_layout, 0, sizeof(VkSubmitInfo));

	vkSubmitInfo_transition_image_layout.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	vkSubmitInfo_transition_image_layout.pNext = NULL;
	vkSubmitInfo_transition_image_layout.commandBufferCount = 1;
	vkSubmitInfo_transition_image_layout.pCommandBuffers = &vkCommandBuffer_transition_image_layout;

	vkResult = vkQueueSubmit(vkQueue,
		1,//how many
		&vkSubmitInfo_transition_image_layout,
		VK_NULL_HANDLE);

	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkQueueSubmit() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkQueueSubmit() Successfull.\n");
	}

	vkResult = vkQueueWaitIdle(vkQueue);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkQueueWaitIdle() Failed.\n");
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() >vkQueueWaitIdle() Successfull.\n");
	}

	vkFreeCommandBuffers(vkDevice, vkCommandPool, 1, &vkCommandBuffer_transition_image_layout);
	vkCommandBuffer_transition_image_layout = VK_NULL_HANDLE;
	fprintf(gpFile, "createTexture() > vkFreeCommandBuffers() is done.\n");

	//07. Now staging buffer is not needed any more. Hence, release its memory and data.

	if (vkDeviceMemory_stagingBuffer)
	{
		vkFreeMemory(vkDevice, vkDeviceMemory_stagingBuffer, NULL);
		vkDeviceMemory_stagingBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "createTexture() > vkDeviceMemory_stagingBuffer is Freed.\n");
	}

	if (vkBuffer_stagingBuffer)
	{
		vkDestroyBuffer(vkDevice, vkBuffer_stagingBuffer, NULL);
		vkBuffer_stagingBuffer = VK_NULL_HANDLE;
		fprintf(gpFile, "createTexture() > vkBuffer_stagingBuffer is Freed.\n");
	}

	//08. Create image view for above texture.
	VkImageViewCreateInfo vkImageViewCreateInfo;

	memset((void*)&vkImageViewCreateInfo, 0, sizeof(VkImageViewCreateInfo));
	vkImageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	vkImageViewCreateInfo.pNext = NULL;
	vkImageViewCreateInfo.flags = 0;
	vkImageViewCreateInfo.format = VK_FORMAT_R8G8B8A8_UNORM;
	vkImageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	vkImageViewCreateInfo.subresourceRange.baseMipLevel = 0;
	vkImageViewCreateInfo.subresourceRange.levelCount = 1;
	vkImageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
	vkImageViewCreateInfo.subresourceRange.layerCount = 1;
	vkImageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	vkImageViewCreateInfo.image = vkImage_texture_FBO;

	vkResult = vkCreateImageView(vkDevice, &vkImageViewCreateInfo, NULL, &vkImageView_texture_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() > vkCreateImageView() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkCreateImageView() Successfull.\n");
	}

	//09. Create texture sampler for above image.
	VkSamplerCreateInfo vkSamplerCreateInfo;
	memset((void*)&vkSamplerCreateInfo, 0, sizeof(VkSamplerCreateInfo));

	vkSamplerCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	vkSamplerCreateInfo.pNext = NULL;
	vkSamplerCreateInfo.magFilter = VK_FILTER_LINEAR;
	vkSamplerCreateInfo.minFilter = VK_FILTER_LINEAR;
	vkSamplerCreateInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
	vkSamplerCreateInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
	vkSamplerCreateInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
	vkSamplerCreateInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
	vkSamplerCreateInfo.anisotropyEnable = VK_FALSE;
	vkSamplerCreateInfo.maxAnisotropy = 16;
	vkSamplerCreateInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
	vkSamplerCreateInfo.unnormalizedCoordinates = VK_FALSE;
	vkSamplerCreateInfo.compareEnable = VK_FALSE;
	vkSamplerCreateInfo.compareOp = VK_COMPARE_OP_ALWAYS;

	vkResult = vkCreateSampler(vkDevice, &vkSamplerCreateInfo, NULL, &vkSampler_texture_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createTexture() >vkCreateSampler() Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createTexture() > vkCreateSampler() Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createUniformBuffer_FBO(void)
{
	//Function prototypes
	VkResult updateUniformBuffer(void);

	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Memset our global vertexData_position
	memset((void*)&uniformData_FBO, 0, sizeof(UniformData));
	VkBufferCreateInfo vkBufferCreateInfo;
	memset((void*)&vkBufferCreateInfo, 0, sizeof(VkBufferCreateInfo));
	vkBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	vkBufferCreateInfo.pNext = NULL;
	vkBufferCreateInfo.flags = 0;//valid flags are used in scattered buffer - sparse buffer.
	vkBufferCreateInfo.size = sizeof(MyUniformData_FBO);
	vkBufferCreateInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;

	//06. Call vkCreateBuffer() vulkan API, in the .vkBuffer member of our global structure.
	vkResult = vkCreateBuffer(vkDevice, &vkBufferCreateInfo, NULL, &uniformData_FBO.vkBuffer);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createUniformBuffer() > vkCreateBuffer() for FBO Failed %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createUniformBuffer() > vkCreateBuffer() for FBO Successfull.\n");
	}

	//07. Declare and memset struct VkMemoryRequirements, and then call vkGetBufferMemoryRequirements() to get the memory requirements.
	VkMemoryRequirements vkMemoryRequirements;
	memset((void*)&vkMemoryRequirements, 0, sizeof(VkMemoryRequirements));

	vkGetBufferMemoryRequirements(vkDevice, uniformData_FBO.vkBuffer, &vkMemoryRequirements);

	//08- To actually allocate the required memory, we need to call vkAllocateMemory(), but before
	//that, we need to Declare and memset struct VkMemoryAllocateInfo.
	VkMemoryAllocateInfo vkMemoryAllocateInfo;
	memset((void*)&vkMemoryAllocateInfo, 0, sizeof(VkMemoryAllocateInfo));
	vkMemoryAllocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vkMemoryAllocateInfo.pNext = NULL;
	vkMemoryAllocateInfo.allocationSize = vkMemoryRequirements.size;
	vkMemoryAllocateInfo.memoryTypeIndex = 0;
	for (uint32_t i = 0; i < vkPhysicalDeviceMemoryProperties.memoryTypeCount; i++)
	{
		if ((vkMemoryRequirements.memoryTypeBits & 1) == 1)
		{
			if (vkPhysicalDeviceMemoryProperties.memoryTypes[i].propertyFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
			{
				vkMemoryAllocateInfo.memoryTypeIndex = i;
				break;
			}
		}
		vkMemoryRequirements.memoryTypeBits >>= 1;
	}

	//09.call vkAllocateMemory(), get the required vulkan memory object's handle into the .vkDeviceMemory member of our global structure.
	vkResult = vkAllocateMemory(vkDevice, &vkMemoryAllocateInfo, NULL, &uniformData_FBO.vkDeviceMemory);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createUniformBuffer() > vkAllocateMemory() for FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createUniformBuffer() > vkAllocateMemory() for FBO Successfull.\n");
	}

	//10. Now we have our required device memory handle, as well as our VkBuffer handle. Bind this
	//device memory to this vulkan buffer handle, by using vkBindBufferMemory().
	vkResult = vkBindBufferMemory(vkDevice, uniformData_FBO.vkBuffer, uniformData_FBO.vkDeviceMemory, 0);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createUniformBuffer() > vkBindBufferMemory() for FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createUniformBuffer() > vkBindBufferMemory() for FBO Successfull.\n");
	}

	//Call update uniform buffer
	vkResult = updateUniformBuffer();
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createUniformBuffer() > updateUniformBuffer() for FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createUniformBuffer() > updateUniformBuffer() for FBO Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult updateUniformBuffer_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	MyUniformData_FBO myUniformData;
	memset((void*)&myUniformData, 0, sizeof(MyUniformData_FBO));

	//update matrices
	myUniformData.modelMatrix = glm::mat4(1.0f);

	//translation
	glm::mat4 translationMatrix = glm::mat4(1.0f);
	translationMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -1.5f));

	//rotation
	glm::mat4 rotationMatrix = glm::mat4(1.0f);
	rotationMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(angleTeapot), glm::vec3(0.0f, 1.0f, 0.0f));

	myUniformData.modelMatrix = translationMatrix * rotationMatrix;


	myUniformData.viewMatrix = glm::mat4(1.0f);

	glm::mat4 perspectiveProjectionMatrix = glm::mat4(1.0f);

	perspectiveProjectionMatrix = glm::perspective(glm::radians(45.0f), (float)fboWidth / (float)fboHeight, 0.1f, 100.0f);

	perspectiveProjectionMatrix[1][1] = perspectiveProjectionMatrix[1][1] * (-1.0f);

	myUniformData.projectionMatrix = perspectiveProjectionMatrix;

	//================================ Update Lighting-related uniforms
	// ********** LIGHTS
	//Ambient
	myUniformData.lightAmbient[0] = 0.4f;
	myUniformData.lightAmbient[1] = 0.4f;
	myUniformData.lightAmbient[2] = 0.4f;
	myUniformData.lightAmbient[3] = 1.0f;

	//Diffuse
	myUniformData.lightDiffuse[0] = 1.0f;
	myUniformData.lightDiffuse[1] = 1.0f;
	myUniformData.lightDiffuse[2] = 1.0f;
	myUniformData.lightDiffuse[3] = 1.0f;

	//Specular	
	myUniformData.lightSpecular[0] = 1.0f;
	myUniformData.lightSpecular[1] = 1.0f;
	myUniformData.lightSpecular[2] = 1.0f;
	myUniformData.lightSpecular[3] = 1.0f;

	myUniformData.lightPosition[0] = 100.0f;
	myUniformData.lightPosition[1] = 100.0f;
	myUniformData.lightPosition[2] = 100.0f;
	myUniformData.lightPosition[3] = 1.0f;


	// ********** MATERIAL
	//Ambient
	myUniformData.materialAmbient[0] = 0.9f;
	myUniformData.materialAmbient[1] = 0.5f;
	myUniformData.materialAmbient[2] = 0.3f;
	myUniformData.materialAmbient[3] = 1.0f;

	//Diffuse
	myUniformData.materialDiffuse[0] = 0.9f;
	myUniformData.materialDiffuse[1] = 0.5f;
	myUniformData.materialDiffuse[2] = 0.3f;
	myUniformData.materialDiffuse[3] = 1.0f;

	//Specular
	myUniformData.materialSpecular[0] = 0.8f;
	myUniformData.materialSpecular[1] = 0.8f;
	myUniformData.materialSpecular[2] = 0.8f;
	myUniformData.materialSpecular[3] = 1.0f;

	//MaterialShininess
	myUniformData.materialShininess = 128.0f;

	//update Keypress-related uniform
	//Texture toggling
	if (bTexture == TRUE)
		myUniformData.tKeyIsPressed = 1;
	else
		myUniformData.tKeyIsPressed = 0;

	//Light toggling
	if (bLight == TRUE)
		myUniformData.lKeyIsPressed = 1;
	else
		myUniformData.lKeyIsPressed = 0;

	//map uniformBuffer
	void* data = NULL;
	vkResult = vkMapMemory(vkDevice, uniformData_FBO.vkDeviceMemory, 0, sizeof(MyUniformData_FBO), 0, &data);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "updateUniformBuffer() >vkMapMemory() For FBO Failed %d\n", vkResult);
		return(vkResult);
	}

	//Copy the data to the mapped buffer
	memcpy(data, &myUniformData, sizeof(MyUniformData_FBO));

	//unmap the memory
	vkUnmapMemory(vkDevice, uniformData_FBO.vkDeviceMemory);


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createShaders_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//************************************ VERTEX SHADER
	//06 -a
	const char* szFileName = "Shader_TeaPot.vert.spv";
	FILE* fp = NULL;
	size_t size;

	fp = fopen(szFileName, "rb");
	if (fp == NULL)
	{
		fprintf(gpFile, "createShader() For FBO failed to open SPIR-V Vertex Shader file\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShader() For FBO Successful to open SPIR-V Vertex Shader file\n");
	}

	//06-b
	fseek(fp, 0L, SEEK_END);
	size = ftell(fp);
	if (size == 0)
	{
		fprintf(gpFile, "createShader() For FBO gave SPIR-V file size 0\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}

	fseek(fp, 0L, SEEK_SET);

	//06-c
	char* shaderData = (char*)malloc(sizeof(char) * size);

	//06-d
	size_t retVal = fread(shaderData, size, 1, fp);
	if (retVal != 1)
	{
		fprintf(gpFile, "createShader() For FBO failed to read SPIR-V shader file\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShader() For FBO Successful to read SPIR-V shader file\n");
	}

	//06-e
	fclose(fp);

	//07-Declare and memset struct VkShaderModuleCreateInfo, & specify above file size and buffer while initializing it.
	VkShaderModuleCreateInfo vkShaderModuleCreateInfo;
	memset((void*)&vkShaderModuleCreateInfo, 0, sizeof(VkShaderModuleCreateInfo));

	vkShaderModuleCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	vkShaderModuleCreateInfo.pNext = NULL;
	vkShaderModuleCreateInfo.flags = 0;//Reserved, hence must be 0
	vkShaderModuleCreateInfo.codeSize = size;
	vkShaderModuleCreateInfo.pCode = (uint32_t*)shaderData;

	//08-
	vkResult = vkCreateShaderModule(vkDevice, &vkShaderModuleCreateInfo, NULL, &vkShaderModule_vertex_shader_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createShaders() > vkCreateShaderModule() For FBO for Vertex Shader Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShaders() > vkCreateShaderModule() For FBO for Vertex Shader Successfull.\n");
	}

	//09-
	if (shaderData)
	{
		free(shaderData);
		shaderData = NULL;
	}

	fprintf(gpFile, "createShaders() > Vertex Shader Module For FBO Created Successfully.\n");

	//************************************ FRAGMENT SHADER
	szFileName = "Shader_TeaPot.frag.spv";
	fp = NULL;
	size = 0;

	fp = fopen(szFileName, "rb");
	if (fp == NULL)
	{
		fprintf(gpFile, "createShader() For FBO failed to open SPIR-V Fragment Shader file\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShader() For FBO Successful to open SPIR-V Fragment Shader file\n");
	}

	//06-b
	fseek(fp, 0L, SEEK_END);
	size = ftell(fp);
	if (size == 0)
	{
		fprintf(gpFile, "createShader() For FBO gave SPIR-V Fragment Shader file size 0\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}

	fseek(fp, 0L, SEEK_SET);

	//06-c
	shaderData = (char*)malloc(sizeof(char) * size);

	//06-d
	retVal = fread(shaderData, size, 1, fp);
	if (retVal != 1)
	{
		fprintf(gpFile, "createShader() For FBO failed to read SPIR-V Fragment Shader file\n");
		vkResult = VK_ERROR_INITIALIZATION_FAILED;
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShader() For FBO Successful to read SPIR-V Fragment shader file\n");
	}

	//06-e
	fclose(fp);

	//07-Declare and memset struct VkShaderModuleCreateInfo, & specify above file size and buffer while initializing it.
	memset((void*)&vkShaderModuleCreateInfo, 0, sizeof(VkShaderModuleCreateInfo));

	vkShaderModuleCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	vkShaderModuleCreateInfo.pNext = NULL;
	vkShaderModuleCreateInfo.flags = 0;//Reserved, hence must be 0
	vkShaderModuleCreateInfo.codeSize = size;
	vkShaderModuleCreateInfo.pCode = (uint32_t*)shaderData;

	//08-
	vkResult = vkCreateShaderModule(vkDevice, &vkShaderModuleCreateInfo, NULL, &vkShaderModule_fragment_shader_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createShaders() > vkCreateShaderModule() For FBO for Fragment Shader Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createShaders() > vkCreateShaderModule() For FBO for Fragment Shader Successfull.\n");
	}

	//09-
	if (shaderData)
	{
		free(shaderData);
		shaderData = NULL;
	}

	fprintf(gpFile, "createShaders() > Fragment Shader Module For FBO Created Successfully.\n");


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createDescriptorSetLayout_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Initialize descriptorSet binding
	VkDescriptorSetLayoutBinding vkDescriptorSetLayoutBinding_array[2];//0'th index for uniform, 1'st index for texture image
	memset((void*)&vkDescriptorSetLayoutBinding_array, 0, sizeof(VkDescriptorSetLayoutBinding) * _ARRAYSIZE(vkDescriptorSetLayoutBinding_array));

	//For Uniform
	vkDescriptorSetLayoutBinding_array[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	vkDescriptorSetLayoutBinding_array[0].binding = 0;//relates with the 0 binding in vertex shader
	vkDescriptorSetLayoutBinding_array[0].descriptorCount = 1;//Descriptor sets
	vkDescriptorSetLayoutBinding_array[0].stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;//stage = Vertex shader
	vkDescriptorSetLayoutBinding_array[0].pImmutableSamplers = NULL;

	//For Texture image and sampler
	vkDescriptorSetLayoutBinding_array[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vkDescriptorSetLayoutBinding_array[1].binding = 1;//relates with the 1'st binding in vertex shader
	vkDescriptorSetLayoutBinding_array[1].descriptorCount = 1;
	vkDescriptorSetLayoutBinding_array[1].stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;//stage = Fragment shader
	vkDescriptorSetLayoutBinding_array[1].pImmutableSamplers = NULL;


	VkDescriptorSetLayoutCreateInfo vkDescriptorSetLayoutCreateInfo;
	memset((void*)&vkDescriptorSetLayoutCreateInfo, 0, sizeof(VkDescriptorSetLayoutCreateInfo));
	vkDescriptorSetLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
	vkDescriptorSetLayoutCreateInfo.pNext = NULL;
	vkDescriptorSetLayoutCreateInfo.flags = 0;//Reserved, hence 0
	vkDescriptorSetLayoutCreateInfo.bindingCount = _ARRAYSIZE(vkDescriptorSetLayoutBinding_array);
	vkDescriptorSetLayoutCreateInfo.pBindings = vkDescriptorSetLayoutBinding_array;

	vkResult = vkCreateDescriptorSetLayout(vkDevice, &vkDescriptorSetLayoutCreateInfo, NULL, &vkDescriptorSetLayout_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createDescriptorSetLayout() > vkCreateDescriptorSetLayout() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createDescriptorSetLayout() > vkCreateDescriptorSetLayout() For FBO Successfull.\n");
	}


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createPipelineLayout_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	VkPipelineLayoutCreateInfo vkPipelineLayoutCreateInfo;
	memset((void*)&vkPipelineLayoutCreateInfo, 0, sizeof(VkPipelineLayoutCreateInfo));
	vkPipelineLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	vkPipelineLayoutCreateInfo.pNext = NULL;
	vkPipelineLayoutCreateInfo.flags = 0;//Reserved, hence 0
	vkPipelineLayoutCreateInfo.setLayoutCount = 1;
	vkPipelineLayoutCreateInfo.pSetLayouts = &vkDescriptorSetLayout_FBO;
	vkPipelineLayoutCreateInfo.pushConstantRangeCount = 0;
	vkPipelineLayoutCreateInfo.pPushConstantRanges = NULL;

	vkResult = vkCreatePipelineLayout(vkDevice, &vkPipelineLayoutCreateInfo, NULL, &vkPipelineLayout_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createDescriptorSetLayout() > vkCreatePiplineLayout() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createDescriptorSetLayout() > vkCreatePiplineLayout() For FBO Successfull.\n");
	}


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createDescriptorPool_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Before creating actual descriptor pool, Vulkan expects descriptor pool size
	VkDescriptorPoolSize vkDescriptorPoolSize_array[2]; //1. mvpUniform and 2. Texture sampler
	memset((void*)&vkDescriptorPoolSize_array, 0, sizeof(VkDescriptorPoolSize) * _ARRAYSIZE(vkDescriptorPoolSize_array));

	//For mvpUniform
	vkDescriptorPoolSize_array[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	vkDescriptorPoolSize_array[0].descriptorCount = 1;

	//For Texture sampler
	vkDescriptorPoolSize_array[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vkDescriptorPoolSize_array[1].descriptorCount = 1;

	//Create the pool
	VkDescriptorPoolCreateInfo vkDescriptorPoolCreateInfo;
	memset((void*)&vkDescriptorPoolCreateInfo, 0, sizeof(VkDescriptorPoolCreateInfo));
	vkDescriptorPoolCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	vkDescriptorPoolCreateInfo.pNext = NULL;
	vkDescriptorPoolCreateInfo.flags = 0;
	vkDescriptorPoolCreateInfo.poolSizeCount = _ARRAYSIZE(vkDescriptorPoolSize_array);
	vkDescriptorPoolCreateInfo.pPoolSizes = vkDescriptorPoolSize_array;
	vkDescriptorPoolCreateInfo.maxSets = 2;

	vkResult = vkCreateDescriptorPool(vkDevice, &vkDescriptorPoolCreateInfo, NULL, &vkDescriptorPool_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createDescriptorPool() > vkCreateDescriptorPool() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createDescriptorPool() > vkCreateDescriptorPool() For FBO Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createDescriptorSet_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Initialize descriptorSetAllocationInfo
	VkDescriptorSetAllocateInfo vkDescriptorSetAllocateInfo;
	memset((void*)&vkDescriptorSetAllocateInfo, 0, sizeof(VkDescriptorSetAllocateInfo));
	vkDescriptorSetAllocateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	vkDescriptorSetAllocateInfo.pNext = NULL;
	vkDescriptorSetAllocateInfo.descriptorPool = vkDescriptorPool;
	vkDescriptorSetAllocateInfo.descriptorSetCount = 1;
	//Though we have 2 descriptors, 1 for mvpUniform, and 1 for texture sampler, both are in one same descriptor set.
	vkDescriptorSetAllocateInfo.pSetLayouts = &vkDescriptorSetLayout;

	vkResult = vkAllocateDescriptorSets(vkDevice, &vkDescriptorSetAllocateInfo, &vkDescriptorSet_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createDescriptorSet() > vkAllocateDescriptorSets() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createDescriptorSet() > vkAllocateDescriptorSets() For FBO Successfull.\n");
	}

	//Describe whether we want buffer as uniform or Image as uniform

	//This is for Uniform Buffer
	VkDescriptorBufferInfo vkDescriptorBufferInfo;
	memset((void*)&vkDescriptorBufferInfo, 0, sizeof(VkDescriptorBufferInfo));
	vkDescriptorBufferInfo.buffer = uniformData_FBO.vkBuffer;
	vkDescriptorBufferInfo.offset = 0;
	vkDescriptorBufferInfo.range = sizeof(MyUniformData_FBO);

	//This is for Texture image and sampler
	VkDescriptorImageInfo vkDescriptorImageInfo;
	memset((void*)&vkDescriptorImageInfo, 0, sizeof(VkDescriptorImageInfo));
	vkDescriptorImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
	vkDescriptorImageInfo.imageView = vkImageView_texture_FBO;
	vkDescriptorImageInfo.sampler = vkSampler_texture_FBO;

	//Now Update the above descriptor set directly to the shader
	//There are tw0 ways to update : 1)Writing directly to shader and 2) copying from
	//One shader to another shader. We will prefer directly writing to shader. For this
	//Initialization of following structure is required.

	VkWriteDescriptorSet vkWriteDescriptorSet_array[2];//For above two structures
	memset((void*)&vkWriteDescriptorSet_array, 0, sizeof(VkWriteDescriptorSet) * _ARRAYSIZE(vkWriteDescriptorSet_array));

	//For BufferInfo
	vkWriteDescriptorSet_array[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	vkWriteDescriptorSet_array[0].dstSet = vkDescriptorSet_FBO;//dst = destination
	vkWriteDescriptorSet_array[0].dstArrayElement = 0;
	vkWriteDescriptorSet_array[0].descriptorCount = 1;
	vkWriteDescriptorSet_array[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	vkWriteDescriptorSet_array[0].pBufferInfo = &vkDescriptorBufferInfo;
	vkWriteDescriptorSet_array[0].pImageInfo = NULL;
	vkWriteDescriptorSet_array[0].pTexelBufferView = NULL;
	vkWriteDescriptorSet_array[0].dstBinding = 0;//As our uniform is at binding 0 index

	//For BufferInfo
	vkWriteDescriptorSet_array[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	vkWriteDescriptorSet_array[1].dstSet = vkDescriptorSet_FBO;//dst = destination
	vkWriteDescriptorSet_array[1].dstArrayElement = 0;
	vkWriteDescriptorSet_array[1].descriptorCount = 1;
	vkWriteDescriptorSet_array[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vkWriteDescriptorSet_array[1].pBufferInfo = NULL;
	vkWriteDescriptorSet_array[1].pImageInfo = &vkDescriptorImageInfo;
	vkWriteDescriptorSet_array[1].pTexelBufferView = NULL;
	vkWriteDescriptorSet_array[1].dstBinding = 1;//As our uniform is at binding 0 index

	vkUpdateDescriptorSets(vkDevice, _ARRAYSIZE(vkWriteDescriptorSet_array), vkWriteDescriptorSet_array, 0, NULL);
	fprintf(gpFile, "createDescriptorSet() > vkUpdateDescriptorSets() For FBO Successfull.\n");

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createRenderPass_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01. Declare and initialize VkAttachmentDescription structure array.No. of elements in the array
	//depend on attachments.Although we have only one attachment, i.e.color, we will consider as array.
	VkAttachmentDescription vkAttachmentDescription_array[2];//Now we are considering depth along with color, & so it is of 2 members.
	memset((void*)vkAttachmentDescription_array, 0, sizeof(VkAttachmentDescription) * _ARRAYSIZE(vkAttachmentDescription_array));

	// for color
	vkAttachmentDescription_array[0].flags = 0;
	vkAttachmentDescription_array[0].format = vkFormat_color;
	vkAttachmentDescription_array[0].samples = VK_SAMPLE_COUNT_1_BIT;
	vkAttachmentDescription_array[0].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	vkAttachmentDescription_array[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	vkAttachmentDescription_array[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;//For both, depth and stensil.
	vkAttachmentDescription_array[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	vkAttachmentDescription_array[0].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;//Nothing specific for now.
	vkAttachmentDescription_array[0].finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

	// for depth
	vkAttachmentDescription_array[1].flags = 0;
	vkAttachmentDescription_array[1].format = vkFormat_depth;
	vkAttachmentDescription_array[1].samples = VK_SAMPLE_COUNT_1_BIT;
	vkAttachmentDescription_array[1].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	vkAttachmentDescription_array[1].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	vkAttachmentDescription_array[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;//For both, depth and stensil.
	vkAttachmentDescription_array[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	vkAttachmentDescription_array[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;//Nothing specific for now.
	vkAttachmentDescription_array[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

	//02. Declare and initialize VkAttachmentReference structure which will have information about the 
	//attachment we described above.

	//For color attachment
	VkAttachmentReference vkAttachmentReference_color;
	memset((void*)&vkAttachmentReference_color, 0, sizeof(VkAttachmentReference));

	vkAttachmentReference_color.attachment = 0;//0'th index in above array, i.e. color attachment
	vkAttachmentReference_color.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

	//For depth attachment
	VkAttachmentReference vkAttachmentReference_depth;
	memset((void*)&vkAttachmentReference_depth, 0, sizeof(VkAttachmentReference));

	vkAttachmentReference_depth.attachment = 1;//1'st index in above array, i.e. depth attachment
	vkAttachmentReference_depth.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

	//03. Declare and initialize VkSubpassDescription structure and keep reference about above
	//VkAttachmentReference structure.
	VkSubpassDescription vkSubpassDescription;
	memset((void*)&vkSubpassDescription, 0, sizeof(VkSubpassDescription));

	vkSubpassDescription.flags = 0;
	vkSubpassDescription.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	vkSubpassDescription.inputAttachmentCount = 0;
	vkSubpassDescription.pInputAttachments = NULL;
	vkSubpassDescription.colorAttachmentCount = 1;//Recommended for depth. This count should be the count of VkAttachmentReference for color.
	vkSubpassDescription.pColorAttachments = &vkAttachmentReference_color;
	vkSubpassDescription.pResolveAttachments = NULL;
	vkSubpassDescription.pDepthStencilAttachment = &vkAttachmentReference_depth;
	vkSubpassDescription.preserveAttachmentCount = 0;
	vkSubpassDescription.pPreserveAttachments = NULL;

	//04. Declare and initialize VkRenderPassCreateInfo structure and refer above VkAttachmentDescription
	//and VkSubpassDescription into it.
	VkRenderPassCreateInfo vkRenderPassCreateInfo;
	memset((void*)&vkRenderPassCreateInfo, 0, sizeof(VkRenderPassCreateInfo));
	vkRenderPassCreateInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	vkRenderPassCreateInfo.pNext = NULL;
	vkRenderPassCreateInfo.flags = 0;
	vkRenderPassCreateInfo.attachmentCount = _ARRAYSIZE(vkAttachmentDescription_array);
	vkRenderPassCreateInfo.pAttachments = vkAttachmentDescription_array;
	vkRenderPassCreateInfo.subpassCount = 1;
	vkRenderPassCreateInfo.pSubpasses = &vkSubpassDescription;
	vkRenderPassCreateInfo.dependencyCount = 0;
	vkRenderPassCreateInfo.pDependencies = NULL;

	//05. Now call vkCreateRenderPass() to create the actual renderpass.
	vkResult = vkCreateRenderPass(vkDevice, &vkRenderPassCreateInfo, NULL, &vkRenderPass_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createRenderPass() >vkCreateRenderPass() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createRenderPass() >vkCreateRenderPass() For FBO Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");

	return(vkResult);
}

VkResult createPipeline_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//01-Vertex Input State
	VkVertexInputBindingDescription vkVertexInputBindingDescription_array[3];//Position, Normal, Texcoord
	memset((void*)vkVertexInputBindingDescription_array, 0, sizeof(VkVertexInputBindingDescription) * _ARRAYSIZE(vkVertexInputBindingDescription_array));

	//--- Position
	vkVertexInputBindingDescription_array[0].binding = 0;
	vkVertexInputBindingDescription_array[0].stride = sizeof(float) * 3;
	vkVertexInputBindingDescription_array[0].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;//Rate is value, NOT time unit

	//--- Normal
	vkVertexInputBindingDescription_array[1].binding = 1;
	vkVertexInputBindingDescription_array[1].stride = sizeof(float) * 3;
	vkVertexInputBindingDescription_array[1].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;//Rate is value, NOT time unit

	//--- Texcoord
	vkVertexInputBindingDescription_array[2].binding = 2;
	vkVertexInputBindingDescription_array[2].stride = sizeof(float) * 2;
	vkVertexInputBindingDescription_array[2].inputRate = VK_VERTEX_INPUT_RATE_VERTEX;//Rate is value, NOT time unit

	//========================================

	VkVertexInputAttributeDescription vkVertexInputAttributeDescription_array[3];//Position, Normal, Texcoord
	memset((void*)vkVertexInputAttributeDescription_array, 0, sizeof(VkVertexInputAttributeDescription) * _ARRAYSIZE(vkVertexInputAttributeDescription_array));

	//--- Position
	vkVertexInputAttributeDescription_array[0].binding = 0;
	vkVertexInputAttributeDescription_array[0].location = 0;
	vkVertexInputAttributeDescription_array[0].format = VK_FORMAT_R32G32B32_SFLOAT;
	vkVertexInputAttributeDescription_array[0].offset = 0;

	//--- Normal
	vkVertexInputAttributeDescription_array[1].binding = 1;
	vkVertexInputAttributeDescription_array[1].location = 1;
	vkVertexInputAttributeDescription_array[1].format = VK_FORMAT_R32G32B32_SFLOAT;
	vkVertexInputAttributeDescription_array[1].offset = 0;

	//--- Texcoord
	vkVertexInputAttributeDescription_array[2].binding = 2;
	vkVertexInputAttributeDescription_array[2].location = 2;
	vkVertexInputAttributeDescription_array[2].format = VK_FORMAT_R32G32_SFLOAT;
	vkVertexInputAttributeDescription_array[2].offset = 0;

	//========================================

	VkPipelineVertexInputStateCreateInfo vkPipelineVertexInputStateCreateInfo;
	memset((void*)&vkPipelineVertexInputStateCreateInfo, 0, sizeof(VkPipelineVertexInputStateCreateInfo));

	vkPipelineVertexInputStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	vkPipelineVertexInputStateCreateInfo.pNext = NULL;
	vkPipelineVertexInputStateCreateInfo.flags = 0;
	vkPipelineVertexInputStateCreateInfo.vertexBindingDescriptionCount = _ARRAYSIZE(vkVertexInputBindingDescription_array);
	vkPipelineVertexInputStateCreateInfo.pVertexBindingDescriptions = vkVertexInputBindingDescription_array;
	vkPipelineVertexInputStateCreateInfo.vertexAttributeDescriptionCount = _ARRAYSIZE(vkVertexInputAttributeDescription_array);
	vkPipelineVertexInputStateCreateInfo.pVertexAttributeDescriptions = vkVertexInputAttributeDescription_array;

	//02-InputAssembly State
	VkPipelineInputAssemblyStateCreateInfo vkPipelineInputAssemblyStateCreateInfo;
	memset((void*)&vkPipelineInputAssemblyStateCreateInfo, 0, sizeof(VkPipelineInputAssemblyStateCreateInfo));

	vkPipelineInputAssemblyStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	vkPipelineInputAssemblyStateCreateInfo.pNext = NULL;
	vkPipelineInputAssemblyStateCreateInfo.flags = 0;
	vkPipelineInputAssemblyStateCreateInfo.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

	//03-Rasterizer State
	VkPipelineRasterizationStateCreateInfo vkPipelineRasterizationStateCreateInfo;
	memset((void*)&vkPipelineRasterizationStateCreateInfo, 0, sizeof(VkPipelineRasterizationStateCreateInfo));

	vkPipelineRasterizationStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	vkPipelineRasterizationStateCreateInfo.pNext = NULL;
	vkPipelineRasterizationStateCreateInfo.flags = 0;
	vkPipelineRasterizationStateCreateInfo.polygonMode = VK_POLYGON_MODE_FILL;
	vkPipelineRasterizationStateCreateInfo.cullMode = VK_CULL_MODE_NONE;
	vkPipelineRasterizationStateCreateInfo.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;//winding order for vertex placement
	vkPipelineRasterizationStateCreateInfo.lineWidth = 1.0f;//It is implementation dependant

	//04-Color-Blend State

	VkPipelineColorBlendAttachmentState vkPipelineColorBlendAttachmentState_array[1];
	memset((void*)vkPipelineColorBlendAttachmentState_array, 0, sizeof(VkPipelineColorBlendAttachmentState) * _ARRAYSIZE(vkPipelineColorBlendAttachmentState_array));

	//	vkPipelineColorBlendAttachmentState_array[0].colorWriteMask = 0xf;
	vkPipelineColorBlendAttachmentState_array[0].colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
	vkPipelineColorBlendAttachmentState_array[0].blendEnable = VK_FALSE;

	VkPipelineColorBlendStateCreateInfo vkPipelineColorBlendStateCreateInfo;
	memset((void*)&vkPipelineColorBlendStateCreateInfo, 0, sizeof(VkPipelineColorBlendStateCreateInfo));

	vkPipelineColorBlendStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	vkPipelineColorBlendStateCreateInfo.pNext = NULL;
	vkPipelineColorBlendStateCreateInfo.flags = 0;
	vkPipelineColorBlendStateCreateInfo.attachmentCount = _ARRAYSIZE(vkPipelineColorBlendAttachmentState_array);
	vkPipelineColorBlendStateCreateInfo.pAttachments = vkPipelineColorBlendAttachmentState_array;

	//05-Viewport / scissor State
	VkPipelineViewportStateCreateInfo vkPipelineViewportStateCreateInfo;
	memset((void*)&vkPipelineViewportStateCreateInfo, 0, sizeof(VkPipelineViewportStateCreateInfo));

	vkPipelineViewportStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	vkPipelineViewportStateCreateInfo.pNext = NULL;
	vkPipelineViewportStateCreateInfo.flags = 0;
	vkPipelineViewportStateCreateInfo.viewportCount = 1; //means we can specify multiple count as array

	memset((void*)&vkViewport_FBO, 0, sizeof(VkViewport));
	vkViewport_FBO.x = 0;
	vkViewport_FBO.y = 0;
	vkViewport_FBO.width = (float)fboWidth;
	vkViewport_FBO.height = (float)fboHeight;
	vkViewport_FBO.minDepth = 0.0f;
	vkViewport_FBO.maxDepth = 1.0f;

	vkPipelineViewportStateCreateInfo.pViewports = &vkViewport;
	vkPipelineViewportStateCreateInfo.scissorCount = 1;

	memset((void*)&vkRect2D_scissor_FBO, 0, sizeof(VkRect2D));
	vkRect2D_scissor_FBO.offset.x = 0;
	vkRect2D_scissor_FBO.offset.y = 0;
	vkRect2D_scissor_FBO.extent.width = fboWidth;
	vkRect2D_scissor_FBO.extent.height = fboHeight;

	vkPipelineViewportStateCreateInfo.pScissors = &vkRect2D_scissor_FBO;

	//06. Depth-Stencil State 
	VkPipelineDepthStencilStateCreateInfo vkPipelineDepthStencilStateCreateInfo;
	memset((void*)&vkPipelineDepthStencilStateCreateInfo, 0, sizeof(VkPipelineDepthStencilStateCreateInfo));

	vkPipelineDepthStencilStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
	vkPipelineDepthStencilStateCreateInfo.depthTestEnable = VK_TRUE;
	vkPipelineDepthStencilStateCreateInfo.depthWriteEnable = VK_TRUE;
	vkPipelineDepthStencilStateCreateInfo.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
	vkPipelineDepthStencilStateCreateInfo.depthBoundsTestEnable = VK_FALSE;
	vkPipelineDepthStencilStateCreateInfo.back.failOp = VK_STENCIL_OP_KEEP;
	vkPipelineDepthStencilStateCreateInfo.back.passOp = VK_STENCIL_OP_KEEP;
	vkPipelineDepthStencilStateCreateInfo.back.compareOp = VK_COMPARE_OP_ALWAYS;
	vkPipelineDepthStencilStateCreateInfo.stencilTestEnable = VK_FALSE;
	vkPipelineDepthStencilStateCreateInfo.front = vkPipelineDepthStencilStateCreateInfo.back;

	//07. Dynamic State - AS WE DO NOT HAVE DYNAMICS YET, WE CAN OMIT THIS STATE FOR NOW

	//08. MultiSample State

	VkPipelineMultisampleStateCreateInfo vkPipelineMultisampleStateCreateInfo;
	memset((void*)&vkPipelineMultisampleStateCreateInfo, 0, sizeof(VkPipelineMultisampleStateCreateInfo));

	vkPipelineMultisampleStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	vkPipelineMultisampleStateCreateInfo.pNext = NULL;
	vkPipelineMultisampleStateCreateInfo.flags = 0;
	vkPipelineMultisampleStateCreateInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;//This if not explicitly given, raises validation error

	//09. Shader State
	VkPipelineShaderStageCreateInfo vkPipelineShaderStageCreateInfo_array[2];
	memset((void*)vkPipelineShaderStageCreateInfo_array, 0, sizeof(VkPipelineShaderStageCreateInfo) * _ARRAYSIZE(vkPipelineShaderStageCreateInfo_array));
	//Vertex Shader
	vkPipelineShaderStageCreateInfo_array[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	vkPipelineShaderStageCreateInfo_array[0].pNext = NULL;
	vkPipelineShaderStageCreateInfo_array[0].flags = 0;
	vkPipelineShaderStageCreateInfo_array[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
	vkPipelineShaderStageCreateInfo_array[0].module = vkShaderModule_vertex_shader_FBO;
	vkPipelineShaderStageCreateInfo_array[0].pName = "main";
	vkPipelineShaderStageCreateInfo_array[0].pSpecializationInfo = NULL;

	//Fragment Shader
	vkPipelineShaderStageCreateInfo_array[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	vkPipelineShaderStageCreateInfo_array[1].pNext = NULL;
	vkPipelineShaderStageCreateInfo_array[1].flags = 0;
	vkPipelineShaderStageCreateInfo_array[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
	vkPipelineShaderStageCreateInfo_array[1].module = vkShaderModule_fragment_shader_FBO;
	vkPipelineShaderStageCreateInfo_array[1].pName = "main";
	vkPipelineShaderStageCreateInfo_array[1].pSpecializationInfo = NULL;

	//10.Tessellator State - WE DO NOT HAVE TESSELLATION SHADER YET, SO WE CAN OMIT THIS STATE FOR NOW

	//As pipelines are created from pipeline cache, we need to create pipeline cache object
	VkPipelineCacheCreateInfo vkPipelineCacheCreateInfo;
	memset((void*)&vkPipelineCacheCreateInfo, 0, sizeof(VkPipelineCacheCreateInfo));

	vkPipelineCacheCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
	vkPipelineCacheCreateInfo.pNext = NULL;
	vkPipelineCacheCreateInfo.flags = 0;

	VkPipelineCache vkPipelineCache = VK_NULL_HANDLE;

	vkResult = vkCreatePipelineCache(vkDevice, &vkPipelineCacheCreateInfo, NULL, &vkPipelineCache);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createPipeline() >vkCreatePipelineCache() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createPipeline() >vkCreatePipelineCache() For FBO Successfull.\n");
	}

	//CREATE THE ACTUAL GRAPHICS PIPELINE
	VkGraphicsPipelineCreateInfo vkGraphicsPipelineCreateInfo;
	memset((void*)&vkGraphicsPipelineCreateInfo, 0, sizeof(VkGraphicsPipelineCreateInfo));

	vkGraphicsPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	vkGraphicsPipelineCreateInfo.pNext = NULL;
	vkGraphicsPipelineCreateInfo.flags = 0;
	vkGraphicsPipelineCreateInfo.pVertexInputState = &vkPipelineVertexInputStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pInputAssemblyState = &vkPipelineInputAssemblyStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pRasterizationState = &vkPipelineRasterizationStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pColorBlendState = &vkPipelineColorBlendStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pViewportState = &vkPipelineViewportStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pDepthStencilState = &vkPipelineDepthStencilStateCreateInfo;
	vkGraphicsPipelineCreateInfo.pDynamicState = NULL;
	vkGraphicsPipelineCreateInfo.pMultisampleState = &vkPipelineMultisampleStateCreateInfo;
	vkGraphicsPipelineCreateInfo.stageCount = _ARRAYSIZE(vkPipelineShaderStageCreateInfo_array);
	vkGraphicsPipelineCreateInfo.pStages = vkPipelineShaderStageCreateInfo_array;
	vkGraphicsPipelineCreateInfo.pTessellationState = NULL;
	vkGraphicsPipelineCreateInfo.layout = vkPipelineLayout_FBO;
	vkGraphicsPipelineCreateInfo.renderPass = vkRenderPass_FBO;
	vkGraphicsPipelineCreateInfo.subpass = 0;
	vkGraphicsPipelineCreateInfo.basePipelineHandle = VK_NULL_HANDLE;
	vkGraphicsPipelineCreateInfo.basePipelineIndex = 0;

	//FINALLY ************* CREATE THE PIPELINE
	vkResult = vkCreateGraphicsPipelines(vkDevice, vkPipelineCache, 1, &vkGraphicsPipelineCreateInfo, NULL, &vkPipeline_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createPipeline() >vkCreateGraphicsPipelines() For FBO Failed. %d\n", vkResult);
		//Free the pipeline cache
		vkDestroyPipelineCache(vkDevice, vkPipelineCache, NULL);
		vkPipelineCache = VK_NULL_HANDLE;
		fprintf(gpFile, "createPipeline() >vkDestroyPipelineCache() For FBO Done. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createPipeline() >vkCreateGraphicsPipelines() For FBO Successfull.\n");
	}

	//Free the pipeline cache
	vkDestroyPipelineCache(vkDevice, vkPipelineCache, NULL);
	vkPipelineCache = VK_NULL_HANDLE;

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult createFramebuffer_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//	04. Start loop for swapchain image count, and call vkCreateFramebuffer() API to create framebuffers.
	VkImageView vkImageView_attachments_array[2];//Color and depth, so 2
	memset((void*)vkImageView_attachments_array, 0, sizeof(VkImageView) * _ARRAYSIZE(vkImageView_attachments_array));

	//	02. Declare and initialize VkFramebufferCreateInfo structure
	VkFramebufferCreateInfo vkFramebufferCreateInfo;
	memset((void*)&vkFramebufferCreateInfo, 0, sizeof(VkFramebufferCreateInfo));
	vkFramebufferCreateInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
	vkFramebufferCreateInfo.pNext = NULL;
	vkFramebufferCreateInfo.flags = 0;
	vkFramebufferCreateInfo.renderPass = vkRenderPass_FBO;
	vkFramebufferCreateInfo.attachmentCount = _ARRAYSIZE(vkImageView_attachments_array);
	vkFramebufferCreateInfo.pAttachments = vkImageView_attachments_array;
	vkFramebufferCreateInfo.width = fboWidth;
	vkFramebufferCreateInfo.height = fboHeight;
	vkFramebufferCreateInfo.layers = 1;

	vkImageView_attachments_array[0] = vkImageView_FBO;
	vkImageView_attachments_array[1] = vkImageView_depth_FBO;

	vkResult = vkCreateFramebuffer(vkDevice, &vkFramebufferCreateInfo, NULL, &vkFramebuffer_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createFramebuffers() >vkCreateFramebuffer() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createFramebuffers() >vkCreateFramebuffer() For FBO Successfull.\n");
	}


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}
/*
VkResult createFramebuffer_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//	04. Start loop for swapchain image count, and call vkCreateFramebuffer() API to create framebuffers.
	VkImageView vkImageView_attachments;//Color and depth, so 2
	memset((void*)vkImageView_attachments, 0, sizeof(VkImageView));

	//	02. Declare and initialize VkFramebufferCreateInfo structure
	VkFramebufferCreateInfo vkFramebufferCreateInfo;
	memset((void*)&vkFramebufferCreateInfo, 0, sizeof(VkFramebufferCreateInfo));
	vkFramebufferCreateInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
	vkFramebufferCreateInfo.pNext = NULL;
	vkFramebufferCreateInfo.flags = 0;
	vkFramebufferCreateInfo.renderPass = vkRenderPass_FBO;
	vkFramebufferCreateInfo.attachmentCount = _ARRAYSIZE(vkImageView_attachments_array);
	vkFramebufferCreateInfo.pAttachments = vkImageView_attachments_array;
	vkFramebufferCreateInfo.width = fboWidth;
	vkFramebufferCreateInfo.height = fboHeight;
	vkFramebufferCreateInfo.layers = 1;

	vkResult = vkCreateFramebuffer(vkDevice, &vkFramebufferCreateInfo, NULL, &vkFramebuffer_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createFramebuffers() >vkCreateFramebuffer() For FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createFramebuffers() >vkCreateFramebuffer() For FBO Successfull.\n");
	}


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}
*/
VkResult createSemaphore_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//	02. In CreateSempaphore user defined function, declare, memset, and initialize VkSemaphoreCreateInfo structure.
	VkSemaphoreCreateInfo vkSemaphoreCreateInfo;
	memset((void*)&vkSemaphoreCreateInfo, 0, sizeof(VkSemaphoreCreateInfo));

	vkSemaphoreCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
	vkSemaphoreCreateInfo.pNext = NULL;
	vkSemaphoreCreateInfo.flags = 0;//MUST BE 0

	//	03. Now Call vkCreateSemaphore() API two times, to create our two semaphore objects.
	vkResult = vkCreateSemaphore(vkDevice, &vkSemaphoreCreateInfo, NULL, &vkSemaphore_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "createSemaphore() >vkCreateSemaphore() for vkSemaphore_FBO Failed. %d\n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "createSemaphore() >vkCreateSemaphore() for vkSemaphore_FBO  Successfull.\n");
	}

	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}

VkResult buildCommandBuffer_FBO(void)
{
	//Variable declarations
	VkResult vkResult = VK_SUCCESS;

	//code
	//Loop per swapchainImageCount
	//Reset Command Buffers
	vkResult = vkResetCommandBuffer(vkCommandBuffer_FBO, 0); // 0 = Do not release the resources created by these command buffers.
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "buildCommandBuffers() >vkResetCommandBuffer() For FBO Failed. \n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "buildCommandBuffers() >vkResetCommandBuffer() For FBO Successfull.\n");
	}

	VkCommandBufferBeginInfo vkCommandBufferBeginInfo;
	memset((void*)&vkCommandBufferBeginInfo, 0, sizeof(VkCommandBufferBeginInfo));
	vkCommandBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	vkCommandBufferBeginInfo.pNext = NULL;
	vkCommandBufferBeginInfo.flags = 0;
	//This 0 indicates, we will use only "Primary command buffers", and we are not going to use it simultaneously between multiple threads.

	vkResult = vkBeginCommandBuffer(vkCommandBuffer_FBO, &vkCommandBufferBeginInfo);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "buildCommandBuffers() >vkBeginCommandBuffer() For FBO Failed. \n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "buildCommandBuffers() >vkBeginCommandBuffer() For FBO Successfull.\n");
	}

	//Set clear values
	VkClearValue vkClearValue_array[2];
	memset((void*)vkClearValue_array, 0, sizeof(VkClearValue) * _ARRAYSIZE(vkClearValue_array));
	vkClearValue_array[0].color = vkClearColorValue_FBO;
	vkClearValue_array[1].depthStencil = vkClearDepthStencilValue;

	VkRenderPassBeginInfo vkRenderPassBeginInfo;
	memset((void*)&vkRenderPassBeginInfo, 0, sizeof(VkRenderPassBeginInfo));
	vkRenderPassBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	vkRenderPassBeginInfo.pNext = NULL;
	vkRenderPassBeginInfo.renderPass = vkRenderPass_FBO;
	vkRenderPassBeginInfo.renderArea.offset.x = 0;
	vkRenderPassBeginInfo.renderArea.offset.y = 0;
	vkRenderPassBeginInfo.renderArea.extent.width = fboWidth;
	vkRenderPassBeginInfo.renderArea.extent.height = fboHeight;
	vkRenderPassBeginInfo.clearValueCount = _ARRAYSIZE(vkClearValue_array);
	vkRenderPassBeginInfo.pClearValues = vkClearValue_array;
	vkRenderPassBeginInfo.framebuffer = vkFramebuffer_FBO;

	//Begin the renderpass
	vkCmdBeginRenderPass(vkCommandBuffer_FBO, &vkRenderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);

	//Bind with the pipeline
	vkCmdBindPipeline(vkCommandBuffer_FBO, VK_PIPELINE_BIND_POINT_GRAPHICS, vkPipeline_FBO);

	//Bind descriptor Set with the pipeline
	vkCmdBindDescriptorSets(vkCommandBuffer_FBO,
		VK_PIPELINE_BIND_POINT_GRAPHICS,
		vkPipelineLayout_FBO,
		0,
		1,
		&vkDescriptorSet_FBO,
		0,
		NULL);

	// ==================================================

	//Bind with the vertex buffer --- Position
	VkDeviceSize vkDeviceSize_offset_position[1];
	memset((void*)vkDeviceSize_offset_position, 0, sizeof(VkDeviceSize) * _ARRAYSIZE(vkDeviceSize_offset_position));

	vkCmdBindVertexBuffers(vkCommandBuffer_FBO, 0, 1, &vertexData_position_FBO.vkBuffer, vkDeviceSize_offset_position);

	//Bind with the vertex buffer --- Normal
	VkDeviceSize vkDeviceSize_offset_normal[1];
	memset((void*)vkDeviceSize_offset_normal, 0, sizeof(VkDeviceSize) * _ARRAYSIZE(vkDeviceSize_offset_normal));

	vkCmdBindVertexBuffers(vkCommandBuffer_FBO, 1, 1, &vertexData_normal_FBO.vkBuffer, vkDeviceSize_offset_normal);

	//Bind with the vertex buffer --- Texcoord
	VkDeviceSize vkDeviceSize_offset_texcoord[1];
	memset((void*)vkDeviceSize_offset_texcoord, 0, sizeof(VkDeviceSize) * _ARRAYSIZE(vkDeviceSize_offset_texcoord));

	vkCmdBindVertexBuffers(vkCommandBuffer_FBO, 2, 1, &vertexData_texcoord_FBO.vkBuffer, vkDeviceSize_offset_texcoord);

	//Bind our index buffer
	vkCmdBindIndexBuffer(vkCommandBuffer_FBO, vertexData_index_FBO.vkBuffer, 0, VK_INDEX_TYPE_UINT32);

	// ==================================================

	//Here we should call Vulkan Drawing Functions.
	vkCmdDrawIndexed(vkCommandBuffer_FBO, numElements, 1, 0, 0, 0);


	//End Renderpass
	vkCmdEndRenderPass(vkCommandBuffer_FBO);

	//End Command Buffer recording
	vkResult = vkEndCommandBuffer(vkCommandBuffer_FBO);
	if (vkResult != VK_SUCCESS)
	{
		fprintf(gpFile, "buildCommandBuffers() >vkEndCommandBuffer() For FBO Failed. \n", vkResult);
		return(vkResult);
	}
	else
	{
		fprintf(gpFile, "buildCommandBuffers() >vkEndCommandBuffer() For FBO Successfull.\n");
	}


	fprintf(gpFile, "\n\n***************************************************************************************\n\n");
	return(vkResult);
}


//******************************************************************
// For teapot model loading
//******************************************************************

void addTriangle(float single_vertex[3][3], float single_normal[3][3], float single_texCoord[3][2])
{
	// function declarations
	BOOL closeEnough(const float, const float, const float);
	void normalizeVector(float[3]);

	// code
	unsigned int maxElements = numFaceIndices * 3;
	const float e = 0.00001f; // How small a difference to equate

	// First thing we do is make sure the normals are unit length!
	// It's almost always a good idea to work with pre-normalized normals
	normalizeVector(single_normal[0]);
	normalizeVector(single_normal[1]);
	normalizeVector(single_normal[2]);

	// Search for match - triangle consists of three verts
	for (unsigned int i = 0; i < 3; i++)
	{
		unsigned int j = 0;
		for (j = 0; j < numVerts; j++)
		{
			// If the vertex positions are the same
			if (closeEnough(pPositions[j * 3], single_vertex[i][0], e) &&
				closeEnough(pPositions[(j * 3) + 1], single_vertex[i][1], e) &&
				closeEnough(pPositions[(j * 3) + 2], single_vertex[i][2], e) &&

				// AND the Normal is the same...
				closeEnough(pNormals[j * 3], single_normal[i][0], e) &&
				closeEnough(pNormals[(j * 3) + 1], single_normal[i][1], e) &&
				closeEnough(pNormals[(j * 3) + 2], single_normal[i][2], e) &&

				// And Texture is the same...
				closeEnough(pTexcoords[j * 2], single_texCoord[i][0], e) &&
				closeEnough(pTexcoords[(j * 2) + 1], single_texCoord[i][1], e))
			{
				// Then add the index only
				pElements[numElements] = j;
				numElements++;
				break;
			}
		}

		// No match for this vertex, add to end of list
		if (j == numVerts && numVerts < maxElements && numElements < maxElements)
		{
			pPositions[numVerts * 3] = single_vertex[i][0];
			pPositions[(numVerts * 3) + 1] = single_vertex[i][1];
			pPositions[(numVerts * 3) + 2] = single_vertex[i][2];

			pNormals[numVerts * 3] = single_normal[i][0];
			pNormals[(numVerts * 3) + 1] = single_normal[i][1];
			pNormals[(numVerts * 3) + 2] = single_normal[i][2];

			pTexcoords[numVerts * 2] = single_texCoord[i][0];
			pTexcoords[(numVerts * 2) + 1] = single_texCoord[i][1];

			pElements[numElements] = numVerts;
			numElements++;
			numVerts++;
		}
	}
}

void normalizeVector(float u[3])
{
	// function declarations
	void scaleVector(float[3], const float);
	float getVectorLength(const float[3]);

	// code
	scaleVector(u, 1.0f / getVectorLength(u));
}

void scaleVector(float v[3], const float scale)
{
	// code
	v[0] *= scale;
	v[1] *= scale;
	v[2] *= scale;
}

float getVectorLength(const float u[3])
{
	// function declarations
	float getVectorLengthSquared(const float[3]);

	// code
	return(sqrtf(getVectorLengthSquared(u)));
}

float getVectorLengthSquared(const float u[3])
{
	// code
	return((u[0] * u[0]) + (u[1] * u[1]) + (u[2] * u[2]));
}

BOOL closeEnough(const float fCandidate, const float fCompare, const float fEpsilon)
{
	// code
	return((fabs(fCandidate - fCompare) < fEpsilon));
}


//******************************************************************
// END OF PROJECT
//******************************************************************

