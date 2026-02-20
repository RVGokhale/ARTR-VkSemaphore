//Header files
#include<windows.h> 
#include<stdio.h> //for file input output (fileI/O) functions
#include<stdlib.h>//for exit()

#include "VK.h" //created by me

#define WIN_WIDTH 500
#define WIN_HEIGHT 500


//Global Function Declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

//Global Variable declarations
HWND ghwnd = NULL;//g = global
BOOL gbActiveWindow = FALSE;
BOOL gbFullScreen = FALSE;
BOOL gbEscapeKeyIsPressed = FALSE;

DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

char gszLogFileName[] = "Log.txt";
FILE *gpFile = NULL;

//Entry-Point Function
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	//functions prototypes
	int initialize(void);
	void display(void);
	void update(void);
	void uninitialize(void);

	//variable declarations
	WNDCLASSEX wndclass; 
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[255];
	BOOL bDone = FALSE;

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
	int result = initialize();
	if(result != 0)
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
			display();

			//update the scende
			update();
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
	void resize(int, int);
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
		resize(LOWORD(lParam), HIWORD(lParam));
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

int initialize(void)
{
	//functions prototypes
	
	//variable declarations

	//code

	return(0);
}

void resize(int width, int height)
{
	//code
}

void display(void)
{
	//variable declarations

	//code
}

void update(void)
{
	//code
}

void uninitialize(void)
{
	//function declarations
	void ToggleFullScreenVoid(void);
	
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

	if (gpFile)
	{
		fprintf(gpFile, "Uninitialize() > Program Terminated Successfully.\n");
		fclose(gpFile);
		gpFile = NULL;
	}
}


