#include <windows.h>
#include <stdio.h>
#include <math.h>

#define MY_MAX_MONITORS 10
#define MAX_RESOLUTIONS 300
#define PI 3.14159265358979323846

typedef struct {
    char name[32];
    char title[128];
} Monitor;

typedef struct {
    DWORD width;
    DWORD height;
    DWORD refreshRate;
} Resolution;

float EaseInOut(float t) {
    return (1.0f - cosf(t * (float)PI)) / 2.0f;
}

LRESULT CALLBACK BlackOverlayProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        HBRUSH blackBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &ps.rcPaint, blackBrush);
        DeleteObject(blackBrush);
        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void ChangeResolutionWithFadeOut(const char* devName, DEVMODE* newSettings) {
    HINSTANCE hInstance = GetModuleHandle(NULL);

    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = BlackOverlayProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "FullscreenBlackOverlay";
    RegisterClass(&wc);

    int screenW = GetSystemMetrics(SM_CXSCREEN);
    int screenH = GetSystemMetrics(SM_CYSCREEN);

    HWND overlayHwnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        "FullscreenBlackOverlay",
        NULL,
        WS_POPUP | WS_VISIBLE,
        0, 0, screenW, screenH,
        NULL, NULL, hInstance, NULL
    );

    SetLayeredWindowAttributes(overlayHwnd, 0, 0, LWA_ALPHA);
    UpdateWindow(overlayHwnd);

    int steps = 30;
    int sleepTime = 12;

    for (int i = 0; i <= steps; i++) {
        float t = (float)i / steps;
        BYTE alpha = (BYTE)(EaseInOut(t) * 255.0f);
        SetLayeredWindowAttributes(overlayHwnd, 0, alpha, LWA_ALPHA);
        Sleep(sleepTime);
    }

    ChangeDisplaySettingsEx(devName, newSettings, NULL, CDS_UPDATEREGISTRY, NULL);

    DestroyWindow(overlayHwnd);
    UnregisterClass("FullscreenBlackOverlay", hInstance);
}

int main() {
    Monitor monitors[MY_MAX_MONITORS];
    int monitorCount = 0;

    DISPLAY_DEVICE dd;
    ZeroMemory(&dd, sizeof(dd));
    dd.cb = sizeof(dd);

    for (int i = 0; EnumDisplayDevices(NULL, i, &dd, 0); i++) {
        if (dd.StateFlags & DISPLAY_DEVICE_ATTACHED_TO_DESKTOP) {
            if (monitorCount < MY_MAX_MONITORS) {
                strcpy_s(monitors[monitorCount].name, sizeof(monitors[monitorCount].name), dd.DeviceName);
                strcpy_s(monitors[monitorCount].title, sizeof(monitors[monitorCount].title), dd.DeviceString);
                monitorCount++;
            }
        }
    }

    if (monitorCount == 0) {
        printf("No active monitors found!\n");
        system("pause");
        return 0;
    }

    printf("=== AVAILABLE MONITORS ===\n");
    for (int i = 0; i < monitorCount; i++) {
        printf("%d) %s (%s)\n", i + 1, monitors[i].title, monitors[i].name);
    }

    int monChoice = 0;
    printf("\nSelect monitor number: ");
    scanf_s("%d", &monChoice);
    while (getchar() != '\n');

    int monIndex = monChoice - 1;
    if (monIndex < 0 || monIndex >= monitorCount) {
        printf("Invalid monitor selection!\n");
        system("pause");
        return 0;
    }

    Resolution resList[MAX_RESOLUTIONS];
    int resCount = 0;

    DEVMODE dm;
    ZeroMemory(&dm, sizeof(dm));
    dm.dmSize = sizeof(dm);

    for (int i = 0; EnumDisplaySettings(monitors[monIndex].name, i, &dm); i++) {
        if (dm.dmPelsWidth < 800 || dm.dmPelsHeight < 600) continue;

        BOOL isDuplicate = FALSE;
        for (int j = 0; j < resCount; j++) {
            if (resList[j].width == dm.dmPelsWidth && 
                resList[j].height == dm.dmPelsHeight && 
                abs((int)resList[j].refreshRate - (int)dm.dmDisplayFrequency) <= 1) {
                isDuplicate = TRUE;
                break;
            }
        }

        if (!isDuplicate && resCount < MAX_RESOLUTIONS) {
            resList[resCount].width = dm.dmPelsWidth;
            resList[resCount].height = dm.dmPelsHeight;
            resList[resCount].refreshRate = dm.dmDisplayFrequency;
            resCount++;
        }
    }

    printf("\n=== AVAILABLE RESOLUTIONS FOR %s ===\n", monitors[monIndex].name);
    for (int i = 0; i < resCount; i++) {
        printf("%d) %ld x %ld (%ld Hz)\n", 
               i + 1, resList[i].width, resList[i].height, resList[i].refreshRate);
    }

    int resChoice = 0;
    printf("\nSelect resolution number: ");
    scanf_s("%d", &resChoice);
    while (getchar() != '\n');

    int resIndex = resChoice - 1;
    if (resIndex < 0 || resIndex >= resCount) {
        printf("Invalid resolution selection!\n");
        system("pause");
        return 0;
    }

    DEVMODE newSettings;
    ZeroMemory(&newSettings, sizeof(newSettings));
    newSettings.dmSize = sizeof(newSettings);

    newSettings.dmPelsWidth = resList[resIndex].width;
    newSettings.dmPelsHeight = resList[resIndex].height;
    newSettings.dmDisplayFrequency = resList[resIndex].refreshRate;
    newSettings.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT | DM_DISPLAYFREQUENCY;

    printf("\nApplying new resolution...\n");

    ChangeResolutionWithFadeOut(monitors[monIndex].name, &newSettings);

    printf("\nSuccessfully set to: %ldx%ld (%ld Hz)\n", 
           resList[resIndex].width, resList[resIndex].height, resList[resIndex].refreshRate);

    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}