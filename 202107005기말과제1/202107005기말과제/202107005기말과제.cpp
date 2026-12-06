// 202107005기말과제.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//
#include "framework.h"
#include "202107005기말과제.h"
#include <ctime> // 난수 시드(srand)에 현재 시간(time)을 쓰기 위해 포함
#define MAX_LOADSTRING 100

// 전역 변수:
HINSTANCE hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

// 프로그램 진입점
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: 여기에 코드를 입력합니다.

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MY202107005, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MY202107005));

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
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MY202107005));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_MY202107005);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   함수: InitInstance(HINSTANCE, int)
//
//   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
//
//   주석:
//
//        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
//        주 프로그램 창을 만든 다음 표시합니다.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    const int client_w = 780;  // 우측 버튼 영역까지 보이도록 가로 크기 확장
    const int client_h = 1000; // 클라이언트 영역 세로 크기
    hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.
    RECT win_rect = { 0, 0, client_w, client_h };

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, win_rect.right - win_rect.left, win_rect.bottom - win_rect.top, nullptr, nullptr, hInstance, nullptr);

    //  창 생성에 실패하면 FALSE를 반환해 초기화 중단
    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

// 전역 변수 선언부
const int grid_size = 9; // 보드 가로/세로 칸 수 (9x9)
int cell_size = 50;      // 보드 한 칸의 크기(픽셀)
int board_x = 50;        // 보드 시작 X 좌표
int board_y = 50;        // 보드 시작 Y 좌표

// 게임 시작 및 진행 상태 변수
bool is_game_started = false; // false면 시작 버튼 대기 화면, true면 게임 진행 중
bool is_game_over = false;    // 게임 종료 상태 여부

// 새로운 블럭 받기 재사용 대기 시간(초)
int new_block_cooldown = 0;

// 버튼 영역 좌표
RECT start_btn_rect = { 175, 240, 375, 315 };     // 게임 시작 버튼
RECT settle_btn_rect = { 525, 60, 745, 125 };     // 자동 결산 버튼
RECT new_block_btn_rect = { 525, 145, 745, 210 }; // 새로운 블럭 받기 버튼

// 게임 시간 변수 (0이면 빈칸, 0이 아니면 채워진 칸의 색상 저장)
int time_left = 1000;
COLORREF board[grid_size][grid_size] = { 0 };

//--------------------------------------------------블럭 관련 함수.
const int block_size = 5;      // 블록 모양 배열 크기 (5x5)
const int block_count = 11;    // 블록 모양 종류 수
// 블록 모양 데이터 1: 블록 칸 0: 빈 칸
const int block[block_count][block_size][block_size] = {
    { {1, 0, 0}}, // 1칸 블럭
    { {1, 0, 0}, {1, 0, 0}},  // 1x2 가로
    { { 1, 1, 1 }, {0, 0, 0}, {0, 0, 0} },  // 1x3 가로
    { { 1, 1, 0 }, {1, 1, 0}, {0, 0, 0} }, // 2x2 정사각형
    { { 0, 1, 0 }, {0, 1, 0}, {1, 1, 0} }, // L자 역방향
    { { 1, 0, 0 }, {1, 0, 0}, {1, 1, 0} },// L자
    { { 0, 0, 1 }, {0, 0, 1}, {1, 1, 1} }, // 긴 L자 역방향
    { { 1, 0, 0 }, {1, 0, 0}, {1, 1, 1} },// 긴 L자
    { { 1, 1, 1 }, {0, 1, 0}, {0, 0, 0} },// T자
    { { 1, 1, 1 }, {1, 1, 1}, {1, 1, 1} },// 3x3 정사각형
    { { 1, 0, 0, 0, 0 }, {1, 0, 0, 0, 0}, {1, 0, 0,0,0},{1, 0, 0,0,0},{1, 0, 0,0,0} }// 1*5 정사각형
};

// 블록 색상 배열
const COLORREF colors[block_count] = {
    RGB(47, 128, 237),  // 파랑
    RGB(235, 87, 87),   // 빨강
    RGB(242, 153, 74),  // 주황
    RGB(242, 201, 76),  // 노랑
    RGB(39, 174, 96),   // 초록
    RGB(47, 128, 237),  // 파랑
    RGB(155, 81, 224),  // 보라
    RGB(47, 128, 237),  // 파랑
    RGB(155, 81, 224),  // 보라
    RGB(45, 156, 219),   // 하늘
    RGB(235, 87, 87)   // 빨강
};

// 대기 슬롯 블록 정보 구조체
struct block_info {
    int s_block[block_size][block_size]; // 블록 모양
    COLORREF color;                      // 블록 색상
    bool used;                           // 배치 완료 여부
};
block_info box[3]; // 하단 대기 블록 3개

// 대기 블록 3개를 랜덤으로 새로 뽑는 함수
void generate_blocks()
{
    //  하단 대기 블록 슬롯 0, 1, 2번(총 3개)을 차례로 채움
    for (int i = 0; i < 3; ++i) {
        int rn = rand() % block_count;

        //  5x5 모양 배열의 행(r)과 열(c)을 돌며 블록 모양을 복사
        for (int r = 0; r < block_size; ++r) {
            for (int c = 0; c < block_size; ++c) {
                box[i].s_block[r][c] = block[rn][r][c];
            }
        }
        box[i].color = colors[rn];
        box[i].used = false;
    }
}

// 하단부 윈도우 페인트에서 사용할 변수 
int box_cell_size = 50; // 대기 블록 한 칸 크기
int box_x = 60;         // 첫 번째 대기 블록 시작 X 좌표
int box_y = 600;        // 대기 블록 시작 Y 좌표
int box_spacing = 170;  // 대기 블록 간 가로 간격

//----------------------------------------------- 마우스 관련 함수.
// 드래그 상태 관리 변수
int mouse_flag = -1; // -1: 드래그 안 함, 0~2: 현재 들고 있는 box 번호
int mouse_x = 0;     // 현재 마우스 X 좌표
int mouse_y = 0;     // 현재 마우스 Y 좌표
int grab_r = 0;      // 잡은 블록 내부의 행
int grab_c = 0;      // 잡은 블록 내부의 열

// 마우스 좌표(x, y)를 보드의 (행, 열)로 변환
bool get_board_cell(int x, int y, int& out_r, int& out_c)
{
    //  보드 좌측/상단 시작점보다 왼쪽이나 위에 있으면 보드 밖으로 처리
    if (x < board_x || y < board_y) {
        return false;
    }
    out_c = (x - board_x) / cell_size;
    out_r = (y - board_y) / cell_size;
    return (out_r >= 0 && out_r < grid_size && out_c >= 0 && out_c < grid_size);
}

// 좌표 (x, y)가 지정된 RECT 영역 안에 있는지 판별
bool is_point_in_rect(int x, int y, const RECT& rc)
{
    //  좌표가 사각형(rc) 경계 안에 있으면 true, 아니면 false 반환
    if (x >= rc.left && x < rc.right &&
        y >= rc.top && y < rc.bottom) {
        return true;
    }
    return false;
}

// 현재 점수
int score = 0;

// 해당 위치(start_r, start_c)에 블록을 놓을 수 있는지 검사
bool can_place(int i, int start_r, int start_c)
{
    //  블록 모양(5x5)의 모든 칸을 순회하며 배치 가능 여부 확인
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            //  블록 칸(0이 아님)인 경우에만 실제 보드 위치 검사
            if (box[i].s_block[r][c] != 0) {
                int nr = start_r + r;
                int nc = start_c + c;

                //  보드 9x9 범위를 벗어나면 배치 불가
                if (nr < 0 || nr >= grid_size || nc < 0 || nc >= grid_size) {
                    return false;
                }
                //  보드의 해당 칸이 이미 채워져(0이 아님) 있으면 겹치므로 배치 불가
                if (board[nr][nc] != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

//--------------------------------------------------------------------- 타임 오버, 리셋 체크 부분
#define TIMER_ID 1 // 1초 타이머 ID

// 보드, 점수, 시간을 처음 상태로 되돌리는 함수
void reset_game(HWND hWnd)
{
    //  9x9 보드 배열 전체를 0(빈칸)으로 초기화
    for (int r = 0; r < grid_size; ++r) {
        for (int c = 0; c < grid_size; ++c) {
            board[r][c] = 0;
        }
    }
    score = 0;
    time_left = 30;
    new_block_cooldown = 0;
    is_game_over = false;
    mouse_flag = -1;
    grab_r = 0;
    grab_c = 0;

    generate_blocks();
    //  게임 시작 상태면 1초 타이머를 켜고, 대기 화면 상태면 타이머를 멈춤
    if (is_game_started) {
        SetTimer(hWnd, TIMER_ID, 1000, nullptr);
    }
    else {
        KillTimer(hWnd, TIMER_ID);
    }
    InvalidateRect(hWnd, nullptr, FALSE);
}

// 시작 버튼을 눌렀을 때 게임을 시작하는 함수
void start_game(HWND hWnd)
{
    is_game_started = true;
    reset_game(hWnd);
}



//----------------------------------------------------------- 점수 매커니즘
// 가로/세로 꽉 찬 줄을 동시에 검사하고 지우며 점수를 결산하는 함수
void clear_lines()
{
    bool full_row[grid_size] = { false }; // 꽉 찬 가로줄 표시
    bool full_col[grid_size] = { false }; // 꽉 찬 세로줄 표시
    int cleared_lines = 0;                // 지워진 줄 수

    //  가로줄(행 r)을 하나씩 돌며 빈칸(0)이 없는지 검사
    for (int r = 0; r < grid_size; ++r) {
        bool is_full = true;
        for (int c = 0; c < grid_size; ++c) {
            //  한 칸이라도 비어 있으면 가로줄 완성 실패
            if (board[r][c] == 0) {
                is_full = false;
                break;
            }
        }
        //  가로줄 9칸이 모두 채워졌을 때만 삭제 대상으로 표시하고 줄 수 증가
        if (is_full) {
            full_row[r] = true;
            cleared_lines++;
        }
    }

    //  세로줄(열 c)을 하나씩 돌며 빈칸(0)이 없는지 검사
    for (int c = 0; c < grid_size; ++c) {
        bool is_full = true;
        for (int r = 0; r < grid_size; ++r) {
            //  한 칸이라도 비어 있으면 세로줄 완성 실패
            if (board[r][c] == 0) {
                is_full = false;
                break;
            }
        }
        //  세로줄 9칸이 모두 채워졌을 때만 삭제 대상으로 표시하고 줄 수 증가
        if (is_full) {
            full_col[c] = true;
            cleared_lines++;
        }
    }

    //  완성 판정된 가로줄의 칸들을 0(빈칸)으로 지움
    for (int r = 0; r < grid_size; ++r) {
        //  r번째 가로줄이 꽉 찬 줄일 때만 비움
        if (full_row[r]) {
            for (int c = 0; c < grid_size; ++c) {
                board[r][c] = 0;
            }
        }
    }
    //  완성 판정된 세로줄의 칸들을 0(빈칸)으로 지움
    for (int c = 0; c < grid_size; ++c) {
        //  c번째 세로줄이 꽉 찬 줄일 때만 비움
        if (full_col[c]) {
            for (int r = 0; r < grid_size; ++r) {
                board[r][c] = 0;
            }
        }
    }

    //  한 줄 이상 지워졌을 때만 지운 줄 수의 제곱 * 100점을 점수에 합산
    //  한 줄 이상 지워졌을 때만 남은 시간 추가(최대 30초)
    if (cleared_lines > 0) {
        score += cleared_lines * cleared_lines * 100;
        time_left += cleared_lines * cleared_lines;
        if (time_left > 30) {
            time_left = 30;
        }
    }
}



// 자동 결산 버튼 처리: 결산 후 점수를 보여주고 다시 할지 물어봄
void settle_board(HWND hWnd)
{
    int settled_cells = 0;

    //  9x9 보드를 돌며 채워진 칸(0이 아님)을 비우고 개수 집계
    for (int r = 0; r < grid_size; ++r) {
        for (int c = 0; c < grid_size; ++c) {
            //  블록이 놓인 칸이면 0으로 비우고 정산 칸 수 증가
            if (board[r][c] != 0) {
                board[r][c] = 0;
                settled_cells++;
            }
        }
    }

    //  정산할 칸이 하나 이상 있으면 칸당 10점씩 점수 추가
    if (settled_cells > 0) {
        score += settled_cells * 10;
    }

    //  드래그 중이었다면 마우스 캡처를 해제하고 드래그 상태 초기화
    if (mouse_flag != -1) {
        ReleaseCapture();
        mouse_flag = -1;
    }

    InvalidateRect(hWnd, nullptr, FALSE);
    UpdateWindow(hWnd);

    WCHAR msg[128];
    wsprintfW(msg, L"결산 완료!\n현재 점수: %d점\n\n다시 할까요?", score);

    //  메시지 박스에서 '예(IDYES)'를 누르면 게임을 다시 시작
    if (MessageBoxW(hWnd, msg, L"자동 결산", MB_YESNO | MB_ICONINFORMATION) == IDYES) {
        reset_game(hWnd);
    }
}



// 새로운 블럭 받기 버튼 처리: 쿨다운이 0일 때만 새 블록 생성 후 10초 쿨다운 시작
void request_new_blocks(HWND hWnd)
{
    //  10초 쿨다운이 아직 남아 있으면 새 블록을 받지 않고 종료
    if (new_block_cooldown > 0) {
        return;
    }
    //  드래그 중이었다면 마우스 캡처를 풀고 드래그 상태 초기화
    if (mouse_flag != -1) {
        ReleaseCapture();
        mouse_flag = -1;
    }
    generate_blocks();
    new_block_cooldown = 10;
    InvalidateRect(hWnd, nullptr, FALSE);
}

// 메인보드에 블록을 배치하고, 3개를 다 썼으면 새 블록 생성
void place_block(HWND hWnd, int idx, int start_r, int start_c)
{
    int placed_cells = 0;
    //  블록(5x5)의 채워진 칸을 메인 보드(board)에 복사
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            //  블록이 있는 칸(0이 아님)만 보드에 색상을 칠함
            if (box[idx].s_block[r][c] != 0) {
                board[start_r + r][start_c + c] = box[idx].color;
                placed_cells++;
            }
        }
    }
    box[idx].used = true;

    clear_lines();

    //  대기 블록 3개(0, 1, 2)를 모두 사용했을 때만 새 블록 3개를 생성
    if (box[0].used && box[1].used && box[2].used) {
        generate_blocks();
    }
}

//-------------------------------------------------------- 회전기능.
// i번 블록을 시계 방향으로 90도 회전 + 좌상단 정렬
void rotate_block(int i)
{
    int temp[block_size][block_size] = { 0 };

    //  시계 방향 90도 회전 공식 (r, c) -> (c, block_size - 1 - r) 적용
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            temp[c][block_size - 1 - r] = box[i].s_block[r][c];
        }
    }

    // 회전 후 블록의 최소 행/열 구하기
    int min_r = block_size;
    int min_c = block_size;
    //  회전된 블록이 차지하는 가장 작은 행(min_r)과 열(min_c) 탐색
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            //  회전된 배열에서 블록 칸이 있는 위치라면 최소 행/열 갱신
            if (temp[r][c] != 0) {
                if (r < min_r) min_r = r;
                if (c < min_c) min_c = c;
            }
        }
    }

    //  기존 블록 모양 배열을 0으로 초기화
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            box[i].s_block[r][c] = 0;
        }
    }
    //  최소 행/열만큼 왼쪽 위로 당겨 (0, 0) 좌상단 기준으로 정렬 복사
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            //  블록이 있는 칸만 좌상단 정렬 위치에 복사
            if (temp[r][c] != 0) {
                box[i].s_block[r - min_r][c - min_c] = temp[r][c];
            }
        }
    }

    //  현재 마우스로 들고 있는 블록을 회전한 경우 잡은 칸(grab_r, grab_c)도 함께 회전·정렬
    if (mouse_flag == i) {
        int rot_r = grab_c;
        int rot_c = block_size - 1 - grab_r;

        grab_r = rot_r - min_r;
        grab_c = rot_c - min_c;

        //  잡은 칸 인덱스가 배열 범위를 벗어나지 않도록 0 ~ block_size - 1로 보정
        if (grab_r < 0) grab_r = 0;
        if (grab_c < 0) grab_c = 0;
        if (grab_r >= block_size) grab_r = block_size - 1;
        if (grab_c >= block_size) grab_c = block_size - 1;
    }
}

// 윈도우 메시지 처리기
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE: {
        // 난수 시드 초기화 및 초기 대기 블록 준비 (타이머는 시작 버튼 클릭 시 시작)
        srand((unsigned int)time(nullptr));
        is_game_started = false;
        reset_game(hWnd);
        break;
    }
    case WM_ERASEBKGND: {
        // 더블 버퍼링으로 전체를 다시 그리므로 기본 배경 지우기 생략
        return 1;
    }
    case WM_LBUTTONDOWN:
    {
        //  게임 종료 상태면 좌클릭 입력 무시
        if (is_game_over) break;

        int x = LOWORD(lParam);
        int y = HIWORD(lParam);

        //  게임 시작 전 대기 화면일 때는 시작 버튼 클릭만 검사
        if (!is_game_started) {
            //  시작 버튼 영역을 눌렀으면 게임 시작
            if (is_point_in_rect(x, y, start_btn_rect)) {
                start_game(hWnd);
            }
            break;
        }

        //  우측 자동 결산 버튼을 눌렀으면 줄 결산 실행
        if (is_point_in_rect(x, y, settle_btn_rect)) {
            settle_board(hWnd);
            break;
        }

        //  우측 새로운 블럭 받기 버튼을 눌렀으면 쿨다운 검사 후 새 블록 생성
        if (is_point_in_rect(x, y, new_block_btn_rect)) {
            request_new_blocks(hWnd);
            break;
        }

        //  대기 블록 0, 1, 2번 중 클릭한 칸이 있는지 순서대로 탐색
        for (int i = 0; i < 3; ++i) {
            //  이미 사용한 슬롯이면 건너뜀
            if (box[i].used) continue;

            int left = box_x + i * box_spacing;
            int top = box_y;
            int right = left + block_size * box_cell_size;
            int bottom = top + block_size * box_cell_size;

            //  클릭 좌표가 i번 슬롯 영역 안에 있을 때 해당 칸 좌표 계산
            if (x >= left && x < right && y >= top && y < bottom) {
                int c = (x - left) / box_cell_size;
                int r = (y - top) / box_cell_size;

                //  클릭한 칸이 유효하고 실제 블록 칸(0이 아님)이면 드래그 시작
                if (r >= 0 && r < block_size && c >= 0 && c < block_size &&
                    box[i].s_block[r][c] != 0) {
                    mouse_flag = i;
                    mouse_x = x;
                    mouse_y = y;
                    grab_r = r;
                    grab_c = c;
                    SetCapture(hWnd);
                    InvalidateRect(hWnd, nullptr, FALSE);
                    break;
                }
            }
        }
    }
    break;

    case WM_MOUSEMOVE:
    {
        //  게임 진행 중이고 블록을 드래그 중일 때만 커서 좌표 갱신 및 화면 다시 그림
        if (is_game_started && !is_game_over && mouse_flag != -1) {
            mouse_x = LOWORD(lParam);
            mouse_y = HIWORD(lParam);
            InvalidateRect(hWnd, nullptr, FALSE);
            UpdateWindow(hWnd);
        }
    }
    break;

    case WM_LBUTTONUP:
    {
        //  블록을 드래그 중이었을 때 마우스 캡처를 해제하고 보드 배치 시도
        if (mouse_flag != -1) {
            //ReleaseCapture();

            //  게임 진행 중일 때만 보드 위 배치 가능 여부 검사 후 배치
            if (is_game_started && !is_game_over) {
                int x = LOWORD(lParam);
                int y = HIWORD(lParam);
                int hover_r, hover_c;


                //  마우스를 놓은 위치가 보드 안쪽이면 시작 행/열 계산
                if (get_board_cell(x, y, hover_r, hover_c)) {
                    int start_r = hover_r - grab_r;
                    int start_c = hover_c - grab_c;

                    //  놓을 수 있는 위치면 블록을 보드에 배치
                    if (can_place(mouse_flag, start_r, start_c)) {
                        place_block(hWnd, mouse_flag, start_r, start_c);
                    }
                }
            }

            mouse_flag = -1;
            InvalidateRect(hWnd, nullptr, FALSE);
        }
    }
    break;

    case WM_RBUTTONDOWN:
    {
        //  게임 시작 전이거나 게임 종료 상태면 우클릭 회전 무시
        if (!is_game_started || is_game_over) break;

        //  드래그 중이면 현재 들고 있는 블록을 바로 회전
        if (mouse_flag != -1) {
            rotate_block(mouse_flag);
            InvalidateRect(hWnd, nullptr, FALSE);
        }
        else {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);

            //  드래그 중이 아닐 때 우클릭한 대기 블록 슬롯을 찾아 회전
            for (int i = 0; i < 3; ++i) {
                //  이미 사용한 슬롯이면 건너뜀
                if (box[i].used) continue;

                int left = box_x + i * box_spacing;
                int top = box_y;
                int right = left + block_size * box_cell_size;
                int bottom = top + block_size * box_cell_size;

                //  우클릭 좌표가 i번 슬롯 영역 안에 있는지 확인
                if (x >= left && x < right && y >= top && y < bottom) {
                    int c = (x - left) / box_cell_size;
                    int r = (y - top) / box_cell_size;

                    //  블록 칸을 우클릭했으면 해당 블록 회전
                    if (r >= 0 && r < block_size && c >= 0 && c < block_size &&
                        box[i].s_block[r][c] != 0) {
                        rotate_block(i);
                        InvalidateRect(hWnd, nullptr, FALSE);
                        break;
                    }
                }
            }
        }
    }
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

        // 메모리 DC에 그린 뒤 화면으로 복사(더블 버퍼링)
        HDC hdc = CreateCompatibleDC(screen_dc);
        HBITMAP mem_bmp = CreateCompatibleBitmap(screen_dc, w, h);
        HBITMAP old_bmp = (HBITMAP)SelectObject(hdc, mem_bmp);
        FillRect(hdc, &rect, (HBRUSH)(COLOR_WINDOW + 1));

        HBRUSH empty_brush = CreateSolidBrush(RGB(255, 255, 255));
        HBRUSH os_brush = (HBRUSH)SelectObject(hdc, empty_brush);

        //  9x9 보드의 모든 행(r)과 열(c)을 돌며 격자 칸 그리기
        for (int r = 0; r < grid_size; ++r) {
            for (int c = 0; c < grid_size; ++c) {
                int left = board_x + c * cell_size;
                int top = board_y + r * cell_size;
                int right = left + cell_size;
                int bottom = top + cell_size;
                //  칸에 색상 값이 있으면 채워진 색으로, 0이면 빈칸 색으로 그리기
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

        //  쿨다운이 남아 있으면 남은 초를 버튼 문구에 표시하고, 아니면 기본 문구 표시
        WCHAR new_block_label[64];
        if (new_block_cooldown > 0) {
            wsprintfW(new_block_label, L"새로운 블럭 (%d초)", new_block_cooldown);
        }
        else {
            wsprintfW(new_block_label, L"새로운 블럭 받기");
        }

        // 자동 결산 버튼 그리기
        HBRUSH settle_brush = CreateSolidBrush(RGB(255, 255, 255));
        SelectObject(hdc, settle_brush);
        Rectangle(hdc, settle_btn_rect.left, settle_btn_rect.top, settle_btn_rect.right, settle_btn_rect.bottom);
        SelectObject(hdc, os_brush);
        DeleteObject(settle_brush);

        SetTextColor(hdc, RGB(0, 0, 0));
        const WCHAR* settle_label = L"자동 결산";
        TextOutW(hdc, settle_btn_rect.left + 25, settle_btn_rect.top + 24, settle_label, lstrlenW(settle_label));

        // 새로운 블럭 받기 버튼 그리기
        HBRUSH new_block_brush = CreateSolidBrush(RGB(255, 255, 255));
        SelectObject(hdc, new_block_brush);
        Rectangle(hdc, new_block_btn_rect.left, new_block_btn_rect.top, new_block_btn_rect.right, new_block_btn_rect.bottom);
        SelectObject(hdc, os_brush);
        DeleteObject(new_block_brush);

        SetTextColor(hdc, RGB(0, 0, 0));
        TextOutW(hdc, new_block_btn_rect.left + 20, new_block_btn_rect.top + 24, new_block_label, lstrlenW(new_block_label));

        //  게임 시작 전 대기 화면이면 시작 버튼 그리기
        if (!is_game_started) {
            HBRUSH start_brush = CreateSolidBrush(RGB(255, 255, 255));
            SelectObject(hdc, start_brush);
            Rectangle(hdc, start_btn_rect.left, start_btn_rect.top, start_btn_rect.right, start_btn_rect.bottom);
            SelectObject(hdc, os_brush);
            DeleteObject(start_brush);

            SetTextColor(hdc, RGB(0, 0, 0));
            const WCHAR* start_label = L"게임 시작";
            TextOutW(hdc, start_btn_rect.left + 25, start_btn_rect.top + 28, start_label, lstrlenW(start_label));
        }

        //  하단 대기 블록 0, 1, 2번을 순회하며 화면 하단에 그리기
        for (int i = 0; i < 3; ++i) {
            //  이미 배치한 블록이거나 현재 마우스로 끌고 있는 블록은 슬롯에 그리지 않음
            if (box[i].used || i == mouse_flag) {
                continue;
            }

            HBRUSH block_brush = CreateSolidBrush(box[i].color);
            SelectObject(hdc, block_brush);

            int base_x = box_x + i * box_spacing;
            int base_y = box_y;

            //  5x5 모양 배열에서 블록이 있는 칸(0이 아님)만 사각형으로 그림
            for (int r = 0; r < block_size; ++r) {
                for (int c = 0; c < block_size; ++c) {
                    //  블록 칸이 존재할 때만 그리기
                    if (box[i].s_block[r][c] != 0) {
                        int left = base_x + c * box_cell_size;
                        int top = base_y + r * box_cell_size;
                        int right = left + box_cell_size;
                        int bottom = top + box_cell_size;
                        Rectangle(hdc, left, top, right, bottom);
                    }
                }
            }

            SelectObject(hdc, os_brush);
            DeleteObject(block_brush);
        }

        //  현재 마우스로 드래그 중인 블록이 있으면 커서 위치에 따라 그림
        if (mouse_flag != -1) {
            HBRUSH drag_brush = CreateSolidBrush(box[mouse_flag].color);
            SelectObject(hdc, drag_brush);

            int grab_left = mouse_x - cell_size / 2;
            int grab_top = mouse_y - cell_size / 2;
            int base_x = grab_left - grab_c * cell_size;
            int base_y = grab_top - grab_r * cell_size;

            //  드래그 중인 블록(5x5)의 채워진 칸들을 화면에 그림
            for (int r = 0; r < block_size; ++r) {
                for (int c = 0; c < block_size; ++c) {
                    //  블록 칸이 존재할 때만 그리기
                    if (box[mouse_flag].s_block[r][c] != 0) {
                        int left = base_x + c * cell_size;
                        int top = base_y + r * cell_size;
                        int right = left + cell_size;
                        int bottom = top + cell_size;
                        Rectangle(hdc, left, top, right, bottom);
                    }
                }
            }

            SelectObject(hdc, os_brush);
            DeleteObject(drag_brush);
        }

        SelectObject(hdc, os_brush);
        DeleteObject(empty_brush);

        // 점수 출력
        WCHAR score_text[64];
        wsprintfW(score_text, L"SCORE : %d", score);
        SetTextColor(hdc, RGB(0, 0, 0));
        TextOutW(hdc, board_x, 12, score_text, lstrlenW(score_text));

        // 남은 시간 출력 (5초 이하일 때 빨간색 강조)
        WCHAR time_text[64];
        wsprintfW(time_text, L"TIME : %d초", time_left);
        //  남은 시간이 5초 이하이면 빨간색 글씨, 아니면 검정색 글씨로 출력
        if (time_left <= 5) {
            SetTextColor(hdc, RGB(220, 40, 40));
        }
        else {
            SetTextColor(hdc, RGB(0, 0, 0));
        }
        TextOutW(hdc, board_x + 300, 12, time_text, lstrlenW(time_text));

        // 메모리 DC 내용을 화면 DC로 복사
        BitBlt(screen_dc, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        SelectObject(hdc, old_bmp);
        DeleteObject(mem_bmp);
        DeleteDC(hdc);

        EndPaint(hWnd, &ps);
    }
    break;

    case WM_TIMER: {
        //  1초 타이머이고 게임이 시작된 진행 중 상태일 때만 시간 및 쿨다운 갱신
        if (wParam == TIMER_ID && is_game_started && !is_game_over) {
            time_left--;
            //  새 블록 쿨다운이 0보다 크면 1초 감소
            if (new_block_cooldown > 0) {
                new_block_cooldown--;
            }

            //  남은 시간이 0 이하가 되면 타임오버 처리 및 재시작 여부 확인
            if (time_left <= 0) {
                time_left = 0;
                is_game_over = true;
                KillTimer(hWnd, TIMER_ID);

                //  타임오버 시점에 드래그 중이었으면 마우스 캡처 해제 및 초기화
                if (mouse_flag != -1) {
                    ReleaseCapture();
                    mouse_flag = -1;
                }
                InvalidateRect(hWnd, nullptr, FALSE);
                UpdateWindow(hWnd);

                WCHAR msg[128];
                wsprintfW(msg, L"시간 종료!\n최종 점수: %d점\n\n다시 시작할까요?", score);
                //  메시지 박스에서 '예(IDYES)'를 누르면 게임 초기화
                if (MessageBoxW(hWnd, msg, L"TIME OVER", MB_YESNO | MB_ICONINFORMATION) == IDYES) {
                    reset_game(hWnd);
                }
            }
            else {
                InvalidateRect(hWnd, nullptr, FALSE);
            }
        }
        break;
    }

    case WM_KEYDOWN:
    {
        //  'R' 키를 누르면 게임 초기화
        if (wParam == 'R') {
            reset_game(hWnd);
        }
    }
    break;

    case WM_DESTROY:
        // 종료 시 타이머 해제
        KillTimer(hWnd, TIMER_ID);
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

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