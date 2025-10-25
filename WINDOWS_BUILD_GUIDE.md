# FSearch Windows 构建指南

## 概述

本指南详细说明如何在 Windows 环境下从源代码构建 FSearch。

## 系统要求

### 操作系统
- Windows 10 版本 1903 或更高版本
- Windows 11（推荐）

### 必需工具
- MSYS2 环境
- MinGW-w64 64位工具链
- 至少 2GB 可用磁盘空间
- 网络连接（下载依赖）

## 安装步骤

### 第一步：安装 MSYS2

1. **下载 MSYS2**
   - 访问 [https://www.msys2.org/](https://www.msys2.org/)
   - 下载 `msys2-x86_64-*.exe` 安装程序

2. **运行安装程序**
   - 右键选择"以管理员身份运行"
   - 选择安装路径（建议：`C:\msys64`）
   - 完成安装

3. **首次更新**
   - 从开始菜单启动 "MSYS2 MINGW64"
   ```bash
   pacman -Syu
   ```
   - 如果提示关闭终端窗口，请关闭并重新打开
   - 再次运行更新：`pacman -Syu`

### 第二步：安装构建工具链

在 "MSYS2 MINGW64" 终端中执行：

```bash
# 安装基础开发工具
pacman -S --needed base-devel mingw-w64-x86_64-toolchain

# 安装 GTK 和相关库
pacman -S mingw-w64-x86_64-gtk3
pacman -S mingw-w64-x86_64-glib2
pacman -S mingw-w64-x86_64-pcre2
pacman -S mingw-w64-x86_64-icu

# 安装构建系统
pacman -S mingw-w64-x86_64-meson
pacman -S mingw-w64-x86_64-ninja
pacman -S mingw-w64-x86_64-pkg-config

# 安装额外工具
pacman -S mingw-w64-x86_64-intltool
pacman -S mingw-w64-x86_64-itstool
pacman -S mingw-w64-x86_64-appstream-glib
```

### 第三步：获取源代码

```bash
# 如果使用 Git
git clone https://github.com/cboxdoerfer/fsearch.git
cd fsearch

# 或者解压源代码包后进入目录
cd /path/to/fsearch
```

## 构建步骤

### 第一步：配置构建环境

```bash
# 创建构建目录
meson setup build --buildtype release
```

**可选配置选项：**

```bash
# 指定安装路径
meson setup build --buildtype release --prefix=/c/fsearch-install

# 启用调试信息
meson setup build --buildtype debug

# 查看所有配置选项
meson configure build
```

### 第二步：编译项目

```bash
# 编译
ninja -C build

# 或者使用 make 风格（如果已配置）
make -C build
```

### 第三步：测试构建

```bash
# 检查可执行文件
ls -la build/src/fsearch.exe

# 测试版本信息
./build/src/fsearch.exe --version

# 测试帮助信息
./build/src/fsearch.exe --help
```

### 第四步：运行程序

```bash
# 直接运行
./build/src/fsearch.exe

# 或者使用特定搜索模式
./build/src/fsearch.exe -s "*.txt"
```

## 构建选项

### 构建类型

- **release**: 优化版本，发布用（默认）
- **debug**: 调试版本，包含调试信息
- **debugoptimized**: 优化的调试版本

### 常用 Meson 选项

```bash
# 禁用某些功能
meson setup build -Dauto-completion=false

# 自定义安装前缀
meson setup build --prefix=/usr/local

# 启用详细输出
meson setup build --buildtype debug -Db_sanitize=address
```

## 故障排除

### 常见编译错误

#### 1. 找不到依赖库
```
error: Dependency glib-2.0 not found
```
**解决方案：**
```bash
pacman -S mingw-w64-x86_64-glib2
```

#### 2. Meson 版本过低
```
meson: ERROR: Meson version is too old
```
**解决方案：**
```bash
pacman -S mingw-w64-x86_64-meson
```

#### 3. 路径问题
```
fatal error: 'gio/gio.h': No such file or directory
```
**解决方案：**
确保使用 "MSYS2 MINGW64" 终端，而不是普通的 "MSYS2" 终端。

### 运行时错误

#### 1. DLL 找不到
```
错误：找不到 libgtk-3-0.dll
```
**解决方案：**
确保 MinGW-w64 的 bin 目录在 PATH 中：
```bash
export PATH="/c/msys64/mingw64/bin:$PATH"
```

#### 2. ICU 库问题
```
ERROR: fsearch_utf.c:25: assertion failed: (U_SUCCESS(status))
```
**解决方案：**
此问题已通过兼容性修复解决，使用最新的源代码。

#### 3. 中文乱码
**解决方案：**
确保设置了正确的 locale：
```bash
export LANG=zh_CN.UTF-8
export LC_ALL=zh_CN.UTF-8
```

## 性能优化

### 编译优化

```bash
# 使用本地 CPU 优化
meson setup build --buildtype release -Db_lto=true

# 使用更多编译线程
ninja -C build -j$(nproc)
```

### 运行时优化

- 使用 SSD 存储数据库
- 定期清理不需要的搜索目录
- 避免扫描过大的系统目录

## 开发环境设置

### IDE 配置

#### VS Code
1. 安装 C/C++ 扩展
2. 配置 `c_cpp_properties.json`:
```json
{
    "configurations": [
        {
            "name": "Win32",
            "includePath": [
                "${workspaceFolder}/**",
                "C:/msys64/mingw64/include/gtk-3.0",
                "C:/msys64/mingw64/include/glib-2.0"
            ],
            "defines": ["_WIN32"],
            "compilerPath": "C:/msys64/mingw64/bin/gcc.exe"
        }
    ]
}
```

#### 调试配置
```json
{
    "type": "cppdbg",
    "program": "${workspaceFolder}/build/src/fsearch.exe",
    "cwd": "${workspaceFolder}",
    "environment": [
        {
            "name": "PATH",
            "value": "C:/msys64/mingw64/bin;${env:PATH}"
        }
    ]
}
```

### 调试技巧

#### 启用详细日志
```bash
G_MESSAGES_DEBUG=fsearch-database ./build/src/fsearch.exe -u
```

#### 内存检查
```bash
meson setup build --buildtype debug -Db_sanitize=address
ninja -C build
./build/src/fsearch.exe
```

## 打包和分发

### 创建便携版本
```bash
# 复制必要的 DLL
ldd build/src/fsearch.exe | grep "mingw64" | awk '{print $3}' | xargs -I {} cp {} build/src/

# 创建便携包
mkdir fsearch-portable
cp build/src/fsearch.exe fsearch-portable/
cp build/src/*.dll fsearch-portable/
```

### 创建安装程序
可以使用 NSIS 或 Inno Setup 创建 Windows 安装程序。

## 更新和维护

### 更新源代码
```bash
git pull origin master
meson setup build --reconfigure
ninja -C build
```

### 清理构建
```bash
# 完全清理
rm -rf build

# 重新配置
meson setup build --buildtype release
ninja -C build
```

## 贡献指南

### 提交前的检查
1. 确保代码编译无警告
2. 运行基本测试
3. 遵循项目代码风格
4. 更新相关文档

### 报告问题
请在 GitHub 上报告问题时包含：
- Windows 版本
- MSYS2 版本
- 错误信息和日志
- 重现步骤

## 相关资源

- [FSearch 官方网站](https://github.com/cboxdoerfer/fsearch)
- [MSYS2 官方网站](https://www.msys2.org/)
- [Meson 构建系统](https://mesonbuild.com/)
- [GTK Windows 指南](https://www.gtk.org/docs/installations/windows)