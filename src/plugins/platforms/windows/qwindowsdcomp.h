// Copyright (C) 2026 my_dock contributors.
// SPDX-License-Identifier: LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only
//
// my_dock fork 增加：用 DirectComposition 承载 Qt 的 raster 内容。
//
// 背景：Qt 的透明窗口在 Windows 上走 UpdateLayeredWindowIndirect（CPU 位图 → DWM），
// 4K 全屏每帧要拷整窗位图。这里改成把 backing store 的位图上传进一张 DYNAMIC 纹理，
// 用 flip-model composition swapchain + 预乘 alpha 交给 DWM 在 GPU 上合成。
// 窗口本身必须带 WS_EX_NOREDIRECTIONBITMAP（没有 redirection surface），否则 DWM 会用
// 窗口自己的表面盖住 visual —— 见 qwindowswindow.cpp 里的窗口创建分支。

#ifndef QWINDOWSDCOMP_H
#define QWINDOWSDCOMP_H

#include <QtCore/qsize.h>
#include <QtGui/qimage.h>

QT_BEGIN_NAMESPACE

// 前置声明，避免把 d3d11/dcomp 头带进 Qt 的公共头
struct MyDockDcompPrivate;

class MyDockDcomp
{
public:
    MyDockDcomp();
    ~MyDockDcomp();

    MyDockDcomp(const MyDockDcomp &) = delete;
    MyDockDcomp &operator=(const MyDockDcomp &) = delete;

    // 把整窗位图的 dirtyRect 区域送到屏幕上；targetSize 是该位图的像素尺寸。
    // 返回 false 表示这张窗口用不了 DComp（调用方回退到 ULW/BitBlt 路径）。
    bool present(HWND hwnd, const QImage &image, const QSize &targetSize, const QRect &dirtyRect);

    void release();

private:
    bool ensureDevice();
    bool ensureTarget(HWND hwnd, const QSize &size);
    bool ensureStaging(const QSize &size);

    MyDockDcompPrivate *d = nullptr;
};

QT_END_NAMESPACE

#endif // QWINDOWSDCOMP_H
