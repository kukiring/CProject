// 202107005기말과제.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "202107005기말과제.h"
#include <ctime> 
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

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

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

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    // 우측 아이템 영역까지 보이도록 가로 폭 조정
    const int client_w = 780;
    const int client_h = 1000;
    hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.
    RECT win_rect = { 0, 0, client_w, client_h };

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, win_rect.right - win_rect.left, win_rect.bottom - win_rect.top, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

// 전역 변수 선언부
const int grid_size = 9;
int cell_size = 50;
int board_x = 50;
int board_y = 50;

// 게임 시간 변수 (총 3분 = 180초, 아이템 쿨다운 = 20초)
int time_left = 180;
int item_cooldown = 0;
COLORREF board[grid_size][grid_size] = { 0 };

//--------------------------------------------------블럭 관련 함수.
const int block_size = 5;      // 블록 모양 배열 크기 (5x5)
const int block_count = 10;
const int block[block_count][block_size][block_size] = {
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

// 색상 10가지
const COLORREF colors[block_count] = {
    RGB(235, 87, 87),   // 빨강
    RGB(242, 153, 74),  // 주황
    RGB(242, 201, 76),  // 노랑
    RGB(39, 174, 96),   // 초록
    RGB(47, 128, 237),  // 파랑
    RGB(155, 81, 224),  // 보라
    RGB(47, 128, 237),  // 파랑
    RGB(155, 81, 224),  // 보라
    RGB(45, 156, 219),  // 하늘
    RGB(235, 87, 87)    // 빨강
};

// 블록 종류 번호 (0: 일반블록, 1: 빈공간채우기(5x5), 2: 폭탄5x5, 3: 3줄지움폭탄, 4: 보너스블럭2x2)
const int type_normal = 0;
const int type_fill = 1;
const int type_bomb5 = 2;
const int type_line3 = 3;
const int type_bonus2 = 4;

struct block_info {
    int s_block[block_size][block_size];
    COLORREF color;
    bool used;
    int kind;          // 블록/아이템 종류 번호
    bool line_vertical; // type_line3일 때 false: 가로 3줄, true: 세로 3줄
};

// 0~2: 하단 일반 블록 3개, 3~6: 우측 아이템 4개
block_info box[7];

// 하단부 윈도우 페인트에서 사용할 변수
int box_cell_size = 50;
int box_x = 60;
int box_y = 600;
int box_spacing = 170;

// 우측 아이템 4종 위치 변수
int item_x = 530;
int item_y = 50;
int item_w = 210;
int item_h = 115;
int item_gap = 12;
int item_cell = 22;

//----------------------------------------------- 마우스 관련 함수.
// 드래그 상태 관리 변수
int mouse_flag = -1; // -1: 드래그 안 함, 0~6: 현재 들고 있는 box 번호
int mouse_x = 0;
int mouse_y = 0;
int grab_r = 0;      // 잡은 블록 내부의 행
int grab_c = 0;      // 잡은 블록 내부의 열

// 마우스 좌표(x, y)를 보드의 (행, 열)로 변환
bool get_board_cell(int x, int y, int& out_r, int& out_c)
{
    if (x < board_x || y < board_y) {
        return false;
    }
    out_c = (x - board_x) / cell_size;
    out_r = (y - board_y) / cell_size;
    return (out_r >= 0 && out_r < grid_size && out_c >= 0 && out_c < grid_size);
}

// 슬롯 i의 사각형 영역 계산 (0~2: 하단, 3~6: 우측)
RECT get_slot_rect(int i)
{
    RECT rc;
    if (i < 3) {
        rc.left = box_x + i * box_spacing;
        rc.top = box_y;
        rc.right = rc.left + block_size * box_cell_size;
        rc.bottom = rc.top + block_size * box_cell_size;
    }
    else {
        int idx = i - 3;
        rc.left = item_x;
        rc.top = item_y + idx * (item_h + item_gap);
        rc.right = rc.left + item_w;
        rc.bottom = rc.top + item_h;
    }
    return rc;
}

// 슬롯 i 내부 좌표 (x, y)를 블록 배열 인덱스 (r, c)로 변환
bool get_slot_cell(int i, int x, int y, int& out_r, int& out_c)
{
    RECT rc = get_slot_rect(i);
    if (x < rc.left || x >= rc.right || y < rc.top || y >= rc.bottom) {
        return false;
    }

    if (i < 3) {
        out_c = (x - rc.left) / box_cell_size;
        out_r = (y - rc.top) / box_cell_size;
    }
    else {
        int draw_x = rc.left + 14;
        int draw_y = rc.top + 32;
        out_c = (x - draw_x) / item_cell;
        out_r = (y - draw_y) / item_cell;
        if (out_r < 0) out_r = 0;
        if (out_c < 0) out_c = 0;
        if (out_r >= block_size) out_r = block_size - 1;
        if (out_c >= block_size) out_c = block_size - 1;
    }
    return (out_r >= 0 && out_r < block_size && out_c >= 0 && out_c < block_size);
}

//----------------------------------------------------- 특수 아이템 코드부분
// 슬롯 1개의 모양 배열 초기화
void clear_box_shape(int idx)
{
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            box[idx].s_block[r][c] = 0;
        }
    }
    box[idx].line_vertical = false;
    box[idx].used = false;
}

// 우측 아이템 4종 세팅 (쿨다운 종료 시 다시 활성화)
void setup_item_boxes()
{
    // 3번: 빈공간 채우기 (5x5 범위 내 빈칸 채움)
    clear_box_shape(3);
    box[3].kind = type_fill;
    box[3].color = RGB(45, 156, 219);
    box[3].s_block[0][0] = 1;

    // 4번: 폭탄 5x5 지움
    clear_box_shape(4);
    box[4].kind = type_bomb5;
    box[4].color = RGB(235, 87, 87);
    box[4].s_block[0][0] = 1;

    // 5번: 3줄 지움 폭탄
    clear_box_shape(5);
    box[5].kind = type_line3;
    box[5].color = RGB(242, 153, 74);
    box[5].s_block[0][0] = 1;

    // 6번: 보너스 블럭 (2x2)
    clear_box_shape(6);
    box[6].kind = type_bonus2;
    box[6].color = RGB(242, 201, 76);
    box[6].s_block[0][0] = 1;
    box[6].s_block[0][1] = 1;
    box[6].s_block[1][0] = 1;
    box[6].s_block[1][1] = 1;
}

// 대기 블록 3개를 랜덤으로 새로 뽑는 함수
void generate_blocks()
{
    for (int i = 0; i < 3; ++i) {
        int rn = rand() % block_count;
        clear_box_shape(i);

        for (int r = 0; r < block_size; ++r) {
            for (int c = 0; c < block_size; ++c) {
                box[i].s_block[r][c] = block[rn][r][c];
            }
        }
        box[i].color = colors[rn];
        box[i].kind = type_normal;
        box[i].used = false;
    }
}

// 빈공간 채우기: 기준 위치 (center_r, center_c) 주변 5x5 범위 내 빈칸 중 count개를 랜덤 채움
void fill_empty_cells(int center_r, int center_c, int count)
{
    int er[25];
    int ec[25];
    int empty_cnt = 0;

    for (int r = center_r - 2; r <= center_r + 2; ++r) {
        for (int c = center_c - 2; c <= center_c + 2; ++c) {
            if (r >= 0 && r < grid_size && c >= 0 && c < grid_size) {
                if (board[r][c] == 0) {
                    er[empty_cnt] = r;
                    ec[empty_cnt] = c;
                    empty_cnt++;
                }
            }
        }
    }

    if (empty_cnt == 0) return;

    int fill_cnt = (empty_cnt < count) ? empty_cnt : count;
    for (int i = empty_cnt - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int tr = er[i]; er[i] = er[j]; er[j] = tr;
        int tc = ec[i]; ec[i] = ec[j]; ec[j] = tc;
    }

    for (int i = 0; i < fill_cnt; ++i) {
        board[er[i]][ec[i]] = colors[rand() % block_count];
    }
}

// 해당 위치(start_r, start_c)에 블록을 놓을 수 있는지 검사
int score = 0;

bool can_place(int i, int start_r, int start_c)
{
    // 일반 블록과 2x2 보너스 블럭만 빈칸 검사, 폭탄/채우기 아이템은 보드 범위만 확인
    bool need_empty = (box[i].kind == type_normal || box[i].kind == type_bonus2);

    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            if (box[i].s_block[r][c] != 0) {
                int nr = start_r + r;
                int nc = start_c + c;

                // 보드 범위를 벗어나면 배치 불가
                if (nr < 0 || nr >= grid_size || nc < 0 || nc >= grid_size) {
                    return false;
                }
                if (need_empty && board[nr][nc] != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

//--------------------------------------------------------------------- 타임 오버, 리셋 체크 부분
#define TIMER_ID 1

bool is_game_over = false;

// 보드, 점수, 시간을 처음 상태로 되돌리는 함수
void reset_game(HWND hWnd)
{
    for (int r = 0; r < grid_size; ++r) {
        for (int c = 0; c < grid_size; ++c) {
            board[r][c] = 0;
        }
    }
    score = 0;
    time_left = 180;
    item_cooldown = 0;
    is_game_over = false;
    mouse_flag = -1;
    grab_r = 0;
    grab_c = 0;

    generate_blocks();
    setup_item_boxes();
    SetTimer(hWnd, TIMER_ID, 1000, nullptr);
    InvalidateRect(hWnd, nullptr, FALSE);
}

//----------------------------------------------------------- 점수 매커니즘
// 가로/세로 꽉 찬 줄을 동시에 검사하고 지우는 함수
void clear_lines()
{
    bool full_row[grid_size] = { false };
    bool full_col[grid_size] = { false };
    int cleared_lines = 0;

    for (int r = 0; r < grid_size; ++r) {
        bool is_full = true;
        for (int c = 0; c < grid_size; ++c) {
            if (board[r][c] == 0) {
                is_full = false;
                break;
            }
        }
        if (is_full) {
            full_row[r] = true;
            cleared_lines++;
        }
    }

    for (int c = 0; c < grid_size; ++c) {
        bool is_full = true;
        for (int r = 0; r < grid_size; ++r) {
            if (board[r][c] == 0) {
                is_full = false;
                break;
            }
        }
        if (is_full) {
            full_col[c] = true;
            cleared_lines++;
        }
    }

    for (int r = 0; r < grid_size; ++r) {
        if (full_row[r]) {
            for (int c = 0; c < grid_size; ++c) {
                board[r][c] = 0;
            }
        }
    }
    for (int c = 0; c < grid_size; ++c) {
        if (full_col[c]) {
            for (int r = 0; r < grid_size; ++r) {
                board[r][c] = 0;
            }
        }
    }

    if (cleared_lines > 0) {
        score += cleared_lines * cleared_lines * 100;
    }
}

// 메인보드에 블록 또는 아이템을 배치
void place_block(HWND hWnd, int idx, int start_r, int start_c)
{
    int placed_cells = 0;
    int removed_cells = 0;

    if (box[idx].kind == type_fill) {
        // 잡은 칸 기준 보드 위치 주변 5x5 안의 빈칸 중 최대 5칸 채움
        int target_r = start_r + grab_r;
        int target_c = start_c + grab_c;
        fill_empty_cells(target_r, target_c, 5);
        score += 50;
    }
    else if (box[idx].kind == type_bomb5) {
        // 폭탄 5x5: 기준 칸(start_r, start_c) 주변 5x5 영역 제거
        for (int r = start_r - 2; r <= start_r + 2; ++r) {
            for (int c = start_c - 2; c <= start_c + 2; ++c) {
                if (r >= 0 && r < grid_size && c >= 0 && c < grid_size && board[r][c] != 0) {
                    board[r][c] = 0;
                    removed_cells++;
                }
            }
        }
        score += removed_cells * 15;
    }
    else if (box[idx].kind == type_line3) {
        // 3줄 지움 폭탄: 우클릭 회전 상태에 따라 가로 3줄 또는 세로 3줄 제거
        if (!box[idx].line_vertical) {
            for (int r = start_r - 1; r <= start_r + 1; ++r) {
                if (r >= 0 && r < grid_size) {
                    for (int c = 0; c < grid_size; ++c) {
                        if (board[r][c] != 0) {
                            board[r][c] = 0;
                            removed_cells++;
                        }
                    }
                }
            }
        }
        else {
            for (int c = start_c - 1; c <= start_c + 1; ++c) {
                if (c >= 0 && c < grid_size) {
                    for (int r = 0; r < grid_size; ++r) {
                        if (board[r][c] != 0) {
                            board[r][c] = 0;
                            removed_cells++;
                        }
                    }
                }
            }
        }
        score += removed_cells * 15;
    }
    else if (box[idx].kind == type_bonus2) {
        // 보너스 블럭(2x2): 배치하고 추가 점수 부여
        for (int r = 0; r < block_size; ++r) {
            for (int c = 0; c < block_size; ++c) {
                if (box[idx].s_block[r][c] != 0) {
                    board[start_r + r][start_c + c] = box[idx].color;
                    placed_cells++;
                }
            }
        }
        score += placed_cells * 20 + 150;
    }
    else {
        // 일반 블록 배치
        for (int r = 0; r < block_size; ++r) {
            for (int c = 0; c < block_size; ++c) {
                if (box[idx].s_block[r][c] != 0) {
                    board[start_r + r][start_c + c] = box[idx].color;
                    placed_cells++;
                }
            }
        }
        score += placed_cells * 10;
    }

    box[idx].used = true;

    // 아이템 사용 시 20초 쿨다운 적용
    if (box[idx].kind != type_normal) {
        item_cooldown = 20;
    }

    clear_lines();

    if (box[0].used && box[1].used && box[2].used) {
        generate_blocks();
    }
}

//-------------------------------------------------------- 회전기능.
// i번 블록을 시계 방향으로 90도 회전 + 좌상단 정렬
void rotate_block(int i)
{
    if (box[i].kind == type_line3) {
        box[i].line_vertical = !box[i].line_vertical;
        return;
    }

    int temp[block_size][block_size] = { 0 };

    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            temp[c][block_size - 1 - r] = box[i].s_block[r][c];
        }
    }

    int min_r = block_size;
    int min_c = block_size;
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            if (temp[r][c] != 0) {
                if (r < min_r) min_r = r;
                if (c < min_c) min_c = c;
            }
        }
    }

    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            box[i].s_block[r][c] = 0;
        }
    }
    for (int r = 0; r < block_size; ++r) {
        for (int c = 0; c < block_size; ++c) {
            if (temp[r][c] != 0) {
                box[i].s_block[r - min_r][c - min_c] = temp[r][c];
            }
        }
    }
    // 현재 들고 있는 블록을 회전한 경우 잡은 칸(grab_r, grab_c)도 함께 이동
    if (mouse_flag == i) {
        int rot_r = grab_c;
        int rot_c = block_size - 1 - grab_r;

        grab_r = rot_r - min_r;
        grab_c = rot_c - min_c;

        if (grab_r < 0) grab_r = 0;
        if (grab_c < 0) grab_c = 0;
        if (grab_r >= block_size) grab_r = block_size - 1;
        if (grab_c >= block_size) grab_c = block_size - 1;
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE: {
        srand((unsigned int)time(nullptr));
        reset_game(hWnd);
        break;
    }
    case WM_ERASEBKGND: {
        return 1;
    }
    case WM_LBUTTONDOWN:
    {
        if (is_game_over) break;

        int x = LOWORD(lParam);
        int y = HIWORD(lParam);

        for (int i = 0; i < 7; ++i) {
            if (box[i].used) continue;
            // 아이템은 쿨다운 중일 때 선택 불가
            if (box[i].kind != type_normal && item_cooldown > 0) continue;

            int r = 0, c = 0;
            if (get_slot_cell(i, x, y, r, c)) {
                if (box[i].s_block[r][c] != 0) {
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
        if (mouse_flag != -1) {
            mouse_x = LOWORD(lParam);
            mouse_y = HIWORD(lParam);
            InvalidateRect(hWnd, nullptr, FALSE);
            UpdateWindow(hWnd);
        }
    }
    break;

    case WM_LBUTTONUP:
    {
        if (mouse_flag != -1) {
            ReleaseCapture();

            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            int hover_r, hover_c;

            if (get_board_cell(x, y, hover_r, hover_c)) {
                int start_r = hover_r - grab_r;
                int start_c = hover_c - grab_c;

                if (can_place(mouse_flag, start_r, start_c)) {
                    place_block(hWnd, mouse_flag, start_r, start_c);
                }
            }

            mouse_flag = -1;
            InvalidateRect(hWnd, nullptr, FALSE);
        }
    }
    break;

    case WM_RBUTTONDOWN:
    {
        if (is_game_over) break;

        if (mouse_flag != -1) {
            rotate_block(mouse_flag);
            InvalidateRect(hWnd, nullptr, FALSE);
        }
        else {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);

            for (int i = 0; i < 7; ++i) {
                if (box[i].used) continue;

                int r = 0, c = 0;
                if (get_slot_cell(i, x, y, r, c)) {
                    if (box[i].s_block[r][c] != 0) {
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

        HDC hdc = CreateCompatibleDC(screen_dc);
        HBITMAP mem_bmp = CreateCompatibleBitmap(screen_dc, w, h);
        HBITMAP old_bmp = (HBITMAP)SelectObject(hdc, mem_bmp);
        FillRect(hdc, &rect, (HBRUSH)(COLOR_WINDOW + 1));

        HBRUSH empty_brush = CreateSolidBrush(RGB(255, 255, 255));
        HBRUSH os_brush = (HBRUSH)SelectObject(hdc, empty_brush);

        // 보드 그리기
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

        // 하단 대기 블록(0~2) 그리기
        for (int i = 0; i < 3; ++i) {
            if (box[i].used || i == mouse_flag) {
                continue;
            }

            HBRUSH block_brush = CreateSolidBrush(box[i].color);
            SelectObject(hdc, block_brush);

            int base_x = box_x + i * box_spacing;
            int base_y = box_y;

            for (int r = 0; r < block_size; ++r) {
                for (int c = 0; c < block_size; ++c) {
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

        // 우측 아이템 4종(3~6) 그리기
        SetBkMode(hdc, TRANSPARENT);
        for (int i = 3; i < 7; ++i) {
            RECT rc = get_slot_rect(i);
            bool locked = (box[i].used || item_cooldown > 0 || i == mouse_flag);

            HBRUSH bg_brush = CreateSolidBrush(locked ? RGB(240, 240, 240) : RGB(248, 250, 252));
            SelectObject(hdc, bg_brush);
            Rectangle(hdc, rc.left, rc.top, rc.right, rc.bottom);
            SelectObject(hdc, os_brush);
            DeleteObject(bg_brush);

            WCHAR name_buf[64] = L"";
            WCHAR info_buf[64] = L"";

            if (i == 3) {
                wsprintfW(name_buf, L"빈공간 채우기");
                wsprintfW(info_buf, box[i].used ? L"사용 완료" : L"5x5 내 빈칸 채움");
            }
            else if (i == 4) {
                wsprintfW(name_buf, L"폭탄 5x5 지움");
                wsprintfW(info_buf, box[i].used ? L"사용 완료" : L"5x5 영역 제거");
            }
            else if (i == 5) {
                wsprintfW(name_buf, L"3줄 지움 폭탄");
                if (box[i].used) {
                    wsprintfW(info_buf, L"사용 완료");
                }
                else if (box[i].line_vertical) {
                    wsprintfW(info_buf, L"세로 3줄 (우클릭 전환)");
                }
                else {
                    wsprintfW(info_buf, L"가로 3줄 (우클릭 전환)");
                }
            }
            else if (i == 6) {
                wsprintfW(name_buf, L"보너스 블럭 (2x2)");
                wsprintfW(info_buf, box[i].used ? L"사용 완료" : L"배치 시 +점수");
            }

            SetTextColor(hdc, locked ? RGB(140, 140, 140) : RGB(0, 0, 0));
            TextOutW(hdc, rc.left + 10, rc.top + 8, name_buf, lstrlenW(name_buf));

            SetTextColor(hdc, locked ? RGB(150, 150, 150) : RGB(80, 80, 80));
            TextOutW(hdc, rc.left + 10, rc.bottom - 22, info_buf, lstrlenW(info_buf));

            if (!box[i].used && i != mouse_flag) {
                HBRUSH ib = CreateSolidBrush(locked ? RGB(190, 190, 190) : box[i].color);
                SelectObject(hdc, ib);

                int draw_x = rc.left + 14;
                int draw_y = rc.top + 32;
                for (int r = 0; r < block_size; ++r) {
                    for (int c = 0; c < block_size; ++c) {
                        if (box[i].s_block[r][c] != 0) {
                            Rectangle(hdc,
                                draw_x + c * item_cell,
                                draw_y + r * item_cell,
                                draw_x + (c + 1) * item_cell,
                                draw_y + (r + 1) * item_cell);
                        }
                    }
                }
                SelectObject(hdc, os_brush);
                DeleteObject(ib);
            }
        }

        // 드래그 중인 블록 그리기 (잡은 칸 (grab_r, grab_c)이 마우스 커서에 오도록 배치)
        if (mouse_flag != -1) {
            HBRUSH drag_brush = CreateSolidBrush(box[mouse_flag].color);
            SelectObject(hdc, drag_brush);

            int grab_left = mouse_x - cell_size / 2;
            int grab_top = mouse_y - cell_size / 2;
            int base_x = grab_left - grab_c * cell_size;
            int base_y = grab_top - grab_r * cell_size;

            for (int r = 0; r < block_size; ++r) {
                for (int c = 0; c < block_size; ++c) {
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

        WCHAR score_text[64];
        wsprintfW(score_text, L"SCORE : %d", score);
        SetTextColor(hdc, RGB(0, 0, 0));
        TextOutW(hdc, board_x, 12, score_text, lstrlenW(score_text));

        WCHAR time_text[64];
        wsprintfW(time_text, L"TIME : %d초", time_left);
        SetTextColor(hdc, time_left <= 10 ? RGB(220, 40, 40) : RGB(0, 0, 0));
        TextOutW(hdc, board_x + 220, 12, time_text, lstrlenW(time_text));

        WCHAR cd_text[64];
        if (item_cooldown > 0) {
            wsprintfW(cd_text, L"아이템 대기 : %d초", item_cooldown);
            SetTextColor(hdc, RGB(200, 60, 60));
        }
        else {
            wsprintfW(cd_text, L"아이템 : 사용 가능");
            SetTextColor(hdc, RGB(20, 110, 200));
        }
        TextOutW(hdc, item_x, 12, cd_text, lstrlenW(cd_text));

        BitBlt(screen_dc, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        SelectObject(hdc, old_bmp);
        DeleteObject(mem_bmp);
        DeleteDC(hdc);

        EndPaint(hWnd, &ps);
    }
    break;

    case WM_TIMER: {
        if (wParam == TIMER_ID && !is_game_over) {
            time_left--;
            // 20초 쿨다운 감소 및 만료 시 아이템 슬롯 재활성화
            if (item_cooldown > 0) {
                item_cooldown--;
                if (item_cooldown == 0) {
                    setup_item_boxes();
                }
            }

            if (time_left <= 0) {
                time_left = 0;
                is_game_over = true;
                KillTimer(hWnd, TIMER_ID);

                if (mouse_flag != -1) {
                    ReleaseCapture();
                    mouse_flag = -1;
                }
                InvalidateRect(hWnd, nullptr, FALSE);
                UpdateWindow(hWnd);

                WCHAR msg[128];
                wsprintfW(msg, L"시간 종료!\n최종 점수: %d점\n\n다시 시작할까요?", score);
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
        if (wParam == 'R') {
            reset_game(hWnd);
        }
    }
    break;

    case WM_DESTROY:
        KillTimer(hWnd, TIMER_ID);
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