@echo off
rem Builds and runs the ConvictionDesyncFix test harness (tests\test.cpp, 32-bit).
rem   tests\run.bat [path\to\Conviction_game.exe]   (default: the usual install; read only)
rem The exe's build (retail 1.04 / Ubisoft Connect 2015) picks the tables it is checked against.
rem Compiled with the ASI's code generation (root build.bat defaults + mods\DesyncFix\mod.cfg),
rem so the math under test is built the way it ships. Regenerate the tables with
rem   py -3.14 tools\gen_x87_sites.py [exe]  and  py -3.14 tools\gen_crt_sites.py [exe]
rem (the exe's build picks the output files, see tools\exeimg.py)
setlocal
for %%I in ("%~dp0..\..\..") do set "ROOT=%%~fI"
call "%ROOT%\common\msvc.bat"
if errorlevel 1 exit /b 1
set "OBJ=%ROOT%\out\obj\DesyncFix-tests"
if not exist "%OBJ%" mkdir "%OBJ%"
cl /nologo /std:c++17 /O1 /Oi /GS- /Gy /Gw /MT /W4 /EHs-c- /GR- /DNDEBUG /D_CRT_SECURE_NO_WARNINGS ^
   /arch:SSE2 /fp:precise /wd4100 /wd4740 /I"%ROOT%\common" "%~dp0test.cpp" /Fo"%OBJ%\\" /Fe"%OBJ%\test.exe" ^
   /link /MACHINE:X86 /SAFESEH:NO /INCREMENTAL:NO
if errorlevel 1 exit /b 1
"%OBJ%\test.exe" %*
