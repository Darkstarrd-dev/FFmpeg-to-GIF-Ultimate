# FFmpeg to GIF Ultimate (GUI)

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Platform](https://img.shields.io/badge/Platform-Windows-blue.svg)](https://www.microsoft.com/windows/)
[![Build](https://img.shields.io/badge/Build-MinGW-green.svg)]()

A lightweight, native Windows GUI wrapper for **FFmpeg** and **Gifsicle**.  
Developed with pure C++ and WinAPI, creating an ultra-small executable (< 60KB) with no external runtime dependencies.

这是一个基于纯 C++ 和 WinAPI 开发的轻量级 FFmpeg 与 Gifsicle 图形化工具。
体积极小（小于 60KB），无任何运行时依赖，专为生成高质量、高压缩率的 GIF 而生。

![Software Screenshot](screenshots/demo.png)

## ✨ Features / 功能特点

*   **High Quality**: Uses FFmpeg's `palettegen` and `paletteuse` filters to generate a custom palette for every video, eliminating color banding.
    *   **高质量**: 使用 FFmpeg 的调色板生成技术，杜绝 GIF 常见的噪点和色带。
*   **Extreme Compression**: Integrated **Gifsicle** optimization with adjustable lossy compression levels (-O3 + Lossy).
    *   **极致压缩**: 集成 Gifsicle 优化引擎，支持有损压缩调节，大幅减小文件体积。
*   **Tiny Footprint**: Compiled with MinGW static linking. No .NET Framework or VC++ Redistributable required.
    *   **极小体积**: 纯静态编译，无需安装任何运行库。
*   **User Friendly**:
    *   Drag & Drop support (支持文件拖拽).
    *   Bilingual UI (English/Chinese) (中英双语界面).
    *   Adjustable FPS, Width, Colors, and Dithering algorithms (支持调节帧率、宽度、色彩数及抖动算法).

## 🛠 Prerequisites / 前置要求

Since this is a GUI wrapper, you must have the core tools installed and added to your system's **PATH**.
由于这是一个 GUI 外壳程序，你需要下载核心工具并将其添加到系统的 **环境变量 (PATH)** 中。

1.  **FFmpeg**: [Download](https://ffmpeg.org/download.html)
2.  **Gifsicle**: [Download](https://gifsicle.github.io/)

> **Test**: Open `cmd` and type `ffmpeg -version` and `gifsicle --version`. If they output version info, you are good to go.
> **测试**: 打开命令行输入上述命令，如果有版本输出说明配置成功。

## 🚀 Usage / 使用方法

1.  **Input**: Click "Browse" or drag a video file (`.mp4`, `.avi`, `.mov`) into the window.
2.  **Settings**:
    *   **Width**: Target width (height is calculated automatically).
    *   **Dither**:
        *   `bayer`: Smaller file size, ordered pattern.
        *   `floyd_steinberg`: Higher quality, error diffusion.
    *   **Colors**: Reduce colors (e.g., to 128 or 64) for retro style and smaller size.
3.  **Optimization**: Check "Enable Optimization" to use Gifsicle. Set "Lossy" to ~80 for a good balance.
4.  **Convert**: Click start. A command window will show the progress.

## 🔨 Build from Source / 源码编译

Ensure you have **MinGW-w64** (G++) installed.
确保你安装了 MinGW-w64 编译器。

Run the following command in the `src` directory:
在源码目录运行以下命令：

```bash
g++ main.cpp -o ../bin/Converter.exe -mwindows -municode -lcomdlg32 -static -Os -s -fno-exceptions -fno-rtti

-Os: Optimize for size (针对体积优化).
-s: Strip symbols (去除符号表，减小体积).
-static: Static linking (静态链接，单文件运行).
