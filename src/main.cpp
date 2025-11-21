#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <wchar.h>

// --- 控件ID定义 ---
#define ID_BTN_BROWSE    101
#define ID_BTN_CONVERT   102
#define ID_EDIT_INPUT    103
#define ID_EDIT_WIDTH    104
#define ID_EDIT_FPS      105
#define ID_EDIT_COLORS   106
#define ID_CMB_DITHER    107
#define ID_CHK_GIFSICLE  108
#define ID_CMB_LEVEL     109
#define ID_EDIT_LOSSY    110
// 新增：用于链接的只读输入框ID
#define ID_LINK_FFMPEG   201
#define ID_LINK_GIFSICLE 202

// --- 全局变量 ---
HWND hEditInput, hEditWidth, hEditFps, hEditColors, hCmbDither;
HWND hChkGifsicle, hCmbLevel, hEditLossy;
HWND hLinkFFmpeg, hLinkGifsicle;
HFONT hFontUI, hFontLink;

// --- 辅助: 替换扩展名 ---
void ChangeExtension(const wchar_t* src, wchar_t* dest, const wchar_t* newExt) {
    lstrcpy(dest, src);
    wchar_t* dot = wcsrchr(dest, L'.');
    if (dot) *dot = L'\0';
    lstrcat(dest, newExt);
}

// --- 窗口过程 ---
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        {
            // 1. 通用大字体
            hFontUI = CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                                     DEFAULT_PITCH | FF_SWISS, L"Microsoft YaHei UI");
            // 2. 链接字体 (带下划线，稍小)
            hFontLink = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, TRUE, FALSE, DEFAULT_CHARSET,
                                     OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                                     DEFAULT_PITCH | FF_SWISS, L"Consolas");

            // --- 布局配置 (1024宽度) ---
            int winW = 1024;
            int margin = 40;
            int contentW = winW - (margin * 2);

            int y = 30;
            int lineH = 45;

            // 按钮宽度加大，输入框相应减小
            int btnBrowseW = 180;
            int gap = 15;
            int editInputW = contentW - btnBrowseW - gap;

            // 列坐标
            int col1_label = 60;
            int col1_input = 220;
            int col2_label = 550;
            int col2_input = 700;

            // ==============================
            // 1. 输入文件区域
            // ==============================
            CreateWindow(L"STATIC", L"Input MP4 File / 输入视频文件:", WS_VISIBLE | WS_CHILD, margin, y, 400, 25, hwnd, NULL, NULL, NULL);
            y += 30;
            // 输入框
            hEditInput = CreateWindow(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, margin, y, editInputW, 32, hwnd, (HMENU)ID_EDIT_INPUT, NULL, NULL);
            // 浏览按钮 (加宽)
            CreateWindow(L"BUTTON", L"Browse / 浏览...", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, margin + editInputW + gap, y, btnBrowseW, 32, hwnd, (HMENU)ID_BTN_BROWSE, NULL, NULL);

            y += 50;

            // ==============================
            // 2. FFmpeg 设置组
            // ==============================
            // 标题单独放，不再压线
            CreateWindow(L"STATIC", L"FFmpeg Settings / 转换参数", WS_VISIBLE | WS_CHILD, margin, y, 400, 25, hwnd, NULL, NULL, NULL);
            y += 25; // 标题高度

            int groupH_FF = 140;
            // 空白标题的 GroupBox，只作为边框
            CreateWindow(L"BUTTON", L"", WS_VISIBLE | WS_CHILD | BS_GROUPBOX, margin, y, contentW, groupH_FF, hwnd, NULL, NULL, NULL);

            int fy = y + 30; // 内部起始Y

            // 第一行
            CreateWindow(L"STATIC", L"Width / 宽度 (px):", WS_VISIBLE | WS_CHILD, col1_label, fy, 150, 25, hwnd, NULL, NULL, NULL);
            hEditWidth = CreateWindow(L"EDIT", L"600", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, col1_input, fy-2, 120, 28, hwnd, (HMENU)ID_EDIT_WIDTH, NULL, NULL);

            CreateWindow(L"STATIC", L"FPS / 帧率:", WS_VISIBLE | WS_CHILD, col2_label, fy, 120, 25, hwnd, NULL, NULL, NULL);
            hEditFps = CreateWindow(L"EDIT", L"15", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, col2_input, fy-2, 120, 28, hwnd, (HMENU)ID_EDIT_FPS, NULL, NULL);

            fy += lineH;

            // 第二行
            CreateWindow(L"STATIC", L"Colors / 色彩数:", WS_VISIBLE | WS_CHILD, col1_label, fy, 150, 25, hwnd, NULL, NULL, NULL);
            hEditColors = CreateWindow(L"EDIT", L"256", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, col1_input, fy-2, 120, 28, hwnd, (HMENU)ID_EDIT_COLORS, NULL, NULL);

            CreateWindow(L"STATIC", L"Dither / 抖动算法:", WS_VISIBLE | WS_CHILD, col2_label, fy, 140, 25, hwnd, NULL, NULL, NULL);
            hCmbDither = CreateWindow(L"COMBOBOX", L"", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST, col2_input, fy-2, 200, 200, hwnd, (HMENU)ID_CMB_DITHER, NULL, NULL);
            SendMessage(hCmbDither, CB_ADDSTRING, 0, (LPARAM)L"bayer (Small File)");
            SendMessage(hCmbDither, CB_ADDSTRING, 0, (LPARAM)L"heckbert");
            SendMessage(hCmbDither, CB_ADDSTRING, 0, (LPARAM)L"floyd_steinberg (Quality)");
            SendMessage(hCmbDither, CB_ADDSTRING, 0, (LPARAM)L"sierra2_4a");
            SendMessage(hCmbDither, CB_SETCURSEL, 0, 0);

            y += groupH_FF + 20; // 移动到下一区域

            // ==============================
            // 3. Gifsicle 设置组
            // ==============================
            // 标题独立
            CreateWindow(L"STATIC", L"Gifsicle Optimization / 压缩优化 (Post-Processing)", WS_VISIBLE | WS_CHILD, margin, y, 500, 25, hwnd, NULL, NULL, NULL);
            y += 25;

            int groupH_Gif = 120;
            CreateWindow(L"BUTTON", L"", WS_VISIBLE | WS_CHILD | BS_GROUPBOX, margin, y, contentW, groupH_Gif, hwnd, NULL, NULL, NULL);

            fy = y + 30;
            hChkGifsicle = CreateWindow(L"BUTTON", L"Enable Optimization / 启用优化", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX, col1_label, fy, 300, 25, hwnd, (HMENU)ID_CHK_GIFSICLE, NULL, NULL);
            CheckDlgButton(hwnd, ID_CHK_GIFSICLE, BST_CHECKED);

            fy += lineH;
            CreateWindow(L"STATIC", L"Level / 压缩等级:", WS_VISIBLE | WS_CHILD, col1_label, fy, 150, 25, hwnd, NULL, NULL, NULL);
            hCmbLevel = CreateWindow(L"COMBOBOX", L"", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST, col1_input, fy-2, 120, 100, hwnd, (HMENU)ID_CMB_LEVEL, NULL, NULL);
            SendMessage(hCmbLevel, CB_ADDSTRING, 0, (LPARAM)L"-O1");
            SendMessage(hCmbLevel, CB_ADDSTRING, 0, (LPARAM)L"-O2");
            SendMessage(hCmbLevel, CB_ADDSTRING, 0, (LPARAM)L"-O3");
            SendMessage(hCmbLevel, CB_SETCURSEL, 2, 0);

            CreateWindow(L"STATIC", L"Lossy / 损耗值:", WS_VISIBLE | WS_CHILD, col2_label, fy, 140, 25, hwnd, NULL, NULL, NULL);
            hEditLossy = CreateWindow(L"EDIT", L"80", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, col2_input, fy-2, 120, 28, hwnd, (HMENU)ID_EDIT_LOSSY, NULL, NULL);

            y += groupH_Gif + 30;

            // ==============================
            // 4. 转换按钮
            // ==============================
            CreateWindow(L"BUTTON", L"START CONVERSION / 开始转换", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, margin, y, contentW, 50, hwnd, (HMENU)ID_BTN_CONVERT, NULL, NULL);

            y += 60;
            // ==============================
            // 5. 底部链接 (可复制)
            // ==============================
            CreateWindow(L"STATIC", L"Download Tools / 工具下载 (Select to Copy / 选中可复制):", WS_VISIBLE | WS_CHILD, margin, y, 600, 25, hwnd, NULL, NULL, NULL);
            y += 25;

            // 使用只读的 Edit 控件代替 Static，这样就可以选中复制了
            // 去掉边框 (WS_BORDER)，背景色需要设为和窗口一致(在 WM_CTLCOLORSTATIC 处理)
            hLinkFFmpeg = CreateWindow(L"EDIT", L"FFmpeg: https://ffmpeg.org/download.html",
                WS_VISIBLE | WS_CHILD | ES_READONLY, margin, y, 600, 25, hwnd, (HMENU)ID_LINK_FFMPEG, NULL, NULL);

            // 简单的模拟点击打开按钮
            CreateWindow(L"BUTTON", L"Open", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, margin + 610, y-2, 60, 25, hwnd, (HMENU)ID_LINK_FFMPEG, NULL, NULL);

            y += 30;
            hLinkGifsicle = CreateWindow(L"EDIT", L"Gifsicle: https://gifsicle.github.io/",
                WS_VISIBLE | WS_CHILD | ES_READONLY, margin, y, 600, 25, hwnd, (HMENU)ID_LINK_GIFSICLE, NULL, NULL);
             CreateWindow(L"BUTTON", L"Open", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, margin + 610, y-2, 60, 25, hwnd, (HMENU)ID_LINK_GIFSICLE, NULL, NULL);

            // --- 字体应用 ---
            EnumChildWindows(hwnd, [](HWND hChild, LPARAM lParam) -> BOOL {
                int id = GetDlgCtrlID(hChild);
                // 给链接框设置特殊字体
                if (id == ID_LINK_FFMPEG || id == ID_LINK_GIFSICLE) {
                     SendMessage(hChild, WM_SETFONT, (WPARAM)hFontLink, TRUE);
                } else {
                     SendMessage(hChild, WM_SETFONT, (WPARAM)hFontUI, TRUE);
                }
                return TRUE;
            }, 0);

            DragAcceptFiles(hwnd, TRUE);
        }
        break;

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT: // 处理只读Edit的背景色
        {
            HDC hdc = (HDC)wParam;
            HWND hCtl = (HWND)lParam;
            int id = GetDlgCtrlID(hCtl);

            // 如果是底部的链接框，让它看起来像透明背景的文本
            if (id == ID_LINK_FFMPEG || id == ID_LINK_GIFSICLE) {
                SetBkMode(hdc, TRANSPARENT);
                return (LRESULT)GetStockObject(NULL_BRUSH); // 透明背景
            }

            // 其他静态文本
            if (uMsg == WM_CTLCOLORSTATIC) {
                SetBkMode(hdc, TRANSPARENT);
                return (LRESULT)GetStockObject(NULL_BRUSH);
            }
        }
        break;

    case WM_DROPFILES:
        {
            HDROP hDrop = (HDROP)wParam;
            wchar_t filePath[MAX_PATH];
            DragQueryFile(hDrop, 0, filePath, MAX_PATH);
            SetWindowText(hEditInput, filePath);
            DragFinish(hDrop);
        }
        break;

    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // 点击 Open 按钮或 链接框 (模拟)
            if (wmId == ID_LINK_FFMPEG) {
                if (HIWORD(wParam) == BN_CLICKED)
                    ShellExecute(NULL, L"open", L"https://ffmpeg.org/download.html", NULL, NULL, SW_SHOWNORMAL);
            }
            else if (wmId == ID_LINK_GIFSICLE) {
                if (HIWORD(wParam) == BN_CLICKED)
                    ShellExecute(NULL, L"open", L"https://gifsicle.github.io/", NULL, NULL, SW_SHOWNORMAL);
            }
            else if (wmId == ID_BTN_BROWSE) {
                OPENFILENAME ofn = {0};
                wchar_t szFile[260] = { 0 };
                ofn.lStructSize = sizeof(ofn);
                ofn.hwndOwner = hwnd;
                ofn.lpstrFile = szFile;
                ofn.nMaxFile = sizeof(szFile);
                ofn.lpstrFilter = L"Video Files\0*.mp4;*.mov;*.avi;*.mkv\0All Files\0*.*\0";
                ofn.nFilterIndex = 1;
                ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

                if (GetOpenFileName(&ofn)) {
                    SetWindowText(hEditInput, ofn.lpstrFile);
                }
            }
            else if (wmId == ID_BTN_CONVERT) {
                wchar_t inputPath[MAX_PATH], width[10], fps[10], colors[10], dither[50];
                wchar_t lossy[10], level[10];

                GetWindowText(hEditInput, inputPath, MAX_PATH);
                GetWindowText(hEditWidth, width, 10);
                GetWindowText(hEditFps, fps, 10);
                GetWindowText(hEditColors, colors, 10);
                GetWindowText(hEditLossy, lossy, 10);

                int idxLvl = SendMessage(hCmbLevel, CB_GETCURSEL, 0, 0);
                SendMessage(hCmbLevel, CB_GETLBTEXT, idxLvl, (LPARAM)level);

                int idxDither = SendMessage(hCmbDither, CB_GETCURSEL, 0, 0);
                wchar_t fullDitherText[100];
                SendMessage(hCmbDither, CB_GETLBTEXT, idxDither, (LPARAM)fullDitherText);
                wchar_t cleanDither[50];
                lstrcpy(cleanDither, fullDitherText);
                wchar_t* space = wcschr(cleanDither, L' ');
                if (space) *space = L'\0';

                if (lstrlen(inputPath) == 0) {
                    MessageBox(hwnd, L"Please select a video file first!\n请先选择视频文件！", L"Error", MB_OK | MB_ICONERROR);
                    return 0;
                }

                wchar_t outputPath[MAX_PATH];
                ChangeExtension(inputPath, outputPath, L".gif");

                static wchar_t cmdBuffer[4096];

                wchar_t filter[1024];
                wsprintf(filter, L"fps=%s,scale=%s:-1:flags=lanczos,split[s0][s1];[s0]palettegen=max_colors=%s[p];[s1][p]paletteuse=dither=%s",
                    fps, width, colors, cleanDither);

                wsprintf(cmdBuffer, L"ffmpeg -i \"%s\" -vf \"%s\" -y \"%s\"",
                    inputPath, filter, outputPath);

                if (IsDlgButtonChecked(hwnd, ID_CHK_GIFSICLE)) {
                    wchar_t tempGif[MAX_PATH];
                    ChangeExtension(inputPath, tempGif, L"_temp.gif");

                    wchar_t appendCmd[1024];
                    wsprintf(appendCmd, L" && gifsicle %s --lossy=%s \"%s\" -o \"%s\" && move /Y \"%s\" \"%s\"",
                        level, lossy, outputPath, tempGif, tempGif, outputPath);

                    lstrcat(cmdBuffer, appendCmd);
                }

                lstrcat(cmdBuffer, L" && echo. && echo ========================================== && echo      CONVERSION FINISHED / 转换完成 && echo ========================================== && pause");

                wchar_t systemCmd[5000];
                wsprintf(systemCmd, L"/c \"%s\"", cmdBuffer);
                ShellExecute(NULL, L"open", L"cmd.exe", systemCmd, NULL, SW_SHOWNORMAL);
            }
        }
        break;

    case WM_DESTROY:
        DeleteObject(hFontUI);
        DeleteObject(hFontLink);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"GifToolFinal";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassW(&wc);

    int w = 1024, h = 720; // 稍微增加一点高度
    int x = (GetSystemMetrics(SM_CXSCREEN) - w) / 2;
    int y = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;

    HWND hwnd = CreateWindowW(L"GifToolFinal", L"FFmpeg to GIF Ultimate Mp4转Gif转换器 拖入文件运行",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME,
        x, y, w, h, NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
