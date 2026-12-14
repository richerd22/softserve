@echo off
rem Builds Soft Serve for Windows (64-bit) with Visual Studio's C++ compiler.
rem Run from a "x64 Native Tools Command Prompt for VS" at the repository root:
rem
rem   plugin\build-win.bat [path to glew-2.1.0]
rem
rem GLEW is not in this repository. It is the copy the FFGL SDK ships, at
rem deps\glew-2.1.0 in https://github.com/resolume/ffgl (the commit in plugin\ffgl\PINNED.md).
rem Default: plugin\ffgl-deps\glew-2.1.0
rem
rem Output: build\Soft Serve\SoftServe.dll and an empty Flavours folder.
rem Put the "Soft Serve" folder in Documents\Resolume Arena\Extra Effects\.
setlocal
set GLEW=%~1
if "%GLEW%"=="" set GLEW=plugin\ffgl-deps\glew-2.1.0
if not exist "%GLEW%\lib\Release\x64\glew32s.lib" (
  echo GLEW not found at %GLEW% - see the top of this file.
  exit /b 1
)
if not exist "build\Soft Serve\Flavours" mkdir "build\Soft Serve\Flavours"
if not exist build\obj mkdir build\obj
cl /nologo /LD /std:c++17 /O2 /EHsc /MT /W3 /utf-8 /DGLEW_STATIC /DNOMINMAX ^
   /Iplugin\ffgl /I"%GLEW%\include" /Fobuild\obj\ ^
   plugin\sdk.cpp plugin\src\flavour.cpp plugin\src\engine.cpp plugin\src\store.cpp plugin\src\SoftServe.cpp ^
   /Fe"build\Soft Serve\SoftServe.dll" ^
   /link "%GLEW%\lib\Release\x64\glew32s.lib" opengl32.lib user32.lib gdi32.lib
if errorlevel 1 exit /b 1
copy /y plugin\ffgl\LICENSE.md "build\Soft Serve\FFGL licence.md" >nul
echo Built build\Soft Serve\SoftServe.dll
