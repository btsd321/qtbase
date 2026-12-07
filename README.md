# my_dock 的 Qt Windows 平台插件 fork（`my_dock` 分支）

本仓库是 [qt/qtbase](https://github.com/qt/qtbase) 的一个 fork。`my_dock` 分支只保留 my_dock
需要的 Windows 平台插件（QPA）源码与许可文本，作为 vcpkg overlay port 的源码包使用
（`https://github.com/btsd321/qtbase/archive/<commit>.tar.gz`），不携带 qtbase 的完整历史与其它模块。

## 来源

| 项 | 值 |
|---|---|
| 上游仓库 | https://github.com/qt/qtbase |
| 上游标签 | `v6.11.2` |
| 上游提交 | `ef55f427f2c8b410d34f8a7681020a3000cf6866` |
| 对应 Qt 二进制 | vcpkg `x64-windows` 的 `qtbase` 6.11.2（动态链接） |

## 包含内容

```
src/plugins/platforms/windows/   Qt 的 Windows 平台插件（QWindowsIntegrationPlugin）源码与资源
  images/                        拖动光标图片（Qt 资源）
  openglblacklists/default.json  OpenGL 驱动黑名单（Qt 资源）
  uiautomation/                  UI Automation 提供者
  windows.json                   插件元数据（本 fork 已把 Keys 改为 windowsdcomp）
src/3rdparty/wintab/             平板支持需要的 wintab.h（上游同路径）
LICENSES/                        上游许可文本（LGPL/GPL/BSD 等）
```

## 本 fork 的改动

1. `windows.json`：`Keys` 从 `["windows"]` 改为 `["windowsdcomp"]`，让本插件与 Qt 自带的
   `windows` 插件并存，可用 `-platform windowsdcomp` 显式选择。
2. DirectComposition 承载（进行中）会在本分支继续提交；改动尽量集中在新文件里，便于与上游比对。

## 构建方式

不在本仓库里构建。使用方（my_dock 仓库）通过 vcpkg overlay port
`overlay_ports/mydock-qwindows-dcomp` 把它编成 `qwindowsdcomp.dll`：

```powershell
vcpkg install --triplet x64-windows
# 产物：vcpkg_installed/x64-windows/plugins/platforms/qwindowsdcomp.dll
```

上游按特性条件编译的源（`qwindowsglcontext` / `qwindowsvulkaninstance` /
`qwindowssessionmanager`）没有纳入：它们依赖 vcpkg 版 Qt 未安装的私有头，
且对应 `QT_CONFIG` 在该构建里是关闭的。

## 许可

上游代码为 Qt 的多许可（LGPL-3.0-only / GPL-2.0-only / GPL-3.0-only，部分 BSD-3-Clause），
每个文件头部保留原始许可声明，完整文本见 `LICENSES/`。my_dock 以 LGPL-3.0 允许的方式使用
（动态链接、不修改上游二进制、插件独立分发）。
