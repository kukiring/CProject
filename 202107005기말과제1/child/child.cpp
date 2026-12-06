// child.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "child.h"
#include <ctime>

#define MAX_LOADSTRING 100

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 보드 및 화면 표시 상태 변수 (WndProc에서도 접근할 수 있도록 전역 선언)
const int grid_size = 9;
int cell_size = 50;
int board_x = 50;
int board_y = 50;

COLORREF board[grid_size][grid_size] = { 0 };
int score = 0;
int time_left = 30;

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_CHILD, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CHILD));

    MSG msg;

    // 기본 메시지 루프입니다:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CHILD));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_CHILD);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        // 자식 창은 자체 타이머나 블록 생성을 하지 않고 메인의 메시지만 수신합니다.
        break;

    case WM_ERASEBKGND:
        return 1;

    case WM_USER + 1:
    {
        int r = LOWORD(wParam);
        int c = HIWORD(wParam);
        if (r >= 0 && r < grid_size && c >= 0 && c < grid_size) {
            board[r][c] = (COLORREF)lParam;
            InvalidateRect(hWnd, nullptr, FALSE);
        }
    }
    break;

    case WM_USER + 2:
        score = (int)wParam;
        InvalidateRect(hWnd, nullptr, FALSE);
        break;

    case WM_USER + 3:
        time_left = (int)wParam;
        InvalidateRect(hWnd, nullptr, FALSE);
        break;

    case WM_USER + 4:
        for (int r = 0; r < grid_size; ++r) {
            for (int c = 0; c < grid_size; ++c) {
                board[r][c] = 0;
            }
        }
        score = 0;
        time_left = 30;
        InvalidateRect(hWnd, nullptr, FALSE);
        break;

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId)
        {
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC screen_dc = BeginPaint(hWnd, &ps);

        RECT rect;
        GetClientRect(hWnd, &rect);
        int w = rect.right - rect.left;
        int h = rect.bottom - rect.top;

        HDC hdc = CreateCompatibleDC(screen_dc);
        HBITMAP mem_bmp = CreateCompatibleBitmap(screen_dc, w, h);
        HBITMAP old_bmp = (HBITMAP)SelectObject(hdc, mem_bmp);
        FillRect(hdc, &rect, (HBRUSH)(COLOR_WINDOW + 1));

        HBRUSH empty_brush = CreateSolidBrush(RGB(255, 255, 255));
        HBRUSH os_brush = (HBRUSH)SelectObject(hdc, empty_brush);

        // 9x9 보드 그리기
        for (int r = 0; r < grid_size; ++r) {
            for (int c = 0; c < grid_size; ++c) {
                int left = board_x + c * cell_size;
                int top = board_y + r * cell_size;
                int right = left + cell_size;
                int bottom = top + cell_size;

                if (board[r][c] != 0) {
                    HBRUSH cell_brush = CreateSolidBrush(board[r][c]);
                    SelectObject(hdc, cell_brush);
                    Rectangle(hdc, left, top, right, bottom);
                    SelectObject(hdc, os_brush);
                    DeleteObject(cell_brush);
                }
                else {
                    SelectObject(hdc, empty_brush);
                    Rectangle(hdc, left, top, right, bottom);
                }
            }
        }

        SelectObject(hdc, os_brush);
        DeleteObject(empty_brush);

        // 점수 및 남은 시간 출력
        /*
        WCHAR score_text[64];
        wsprintfW(score_text, L"SCORE : %d", score);
        SetTextColor(hdc, RGB(0, 0, 0));
        TextOutW(hdc, board_x, 12, score_text, lstrlenW(score_text));

        WCHAR time_text[64];
        wsprintfW(time_text, L"TIME : %d초", time_left);
        SetTextColor(hdc, time_left <= 5 ? RGB(220, 40, 40) : RGB(0, 0, 0));
        TextOutW(hdc, board_x + 300, 12, time_text, lstrlenW(time_text));
        */
        BitBlt(screen_dc, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        SelectObject(hdc, old_bmp);
        DeleteObject(mem_bmp);
        DeleteDC(hdc);

        EndPaint(hWnd, &ps);
    }
    break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// 정보 대화 상자의 메시지 처리기입니다.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}