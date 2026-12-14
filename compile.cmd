@echo off
setlocal
cd /d "%~dp0"
set "PATH=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer;%PATH%"
call "%WDP_VS%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 >nul || exit /b 1
set "INC=.deps\api\AsaApi\Core\Public"
cl /nologo /std:c++20 /utf-8 /bigobj /EHs /MD /O1 /LD /DNDEBUG /I.deps\fmt\include /DFMT_HEADER_ONLY /DUNICODE /D_UNICODE /D_DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR /I%INC%\API\UE /I%INC% /I%INC%\API\ARK /Foout\plugin.obj src\WildDinoPersistence.cpp .deps\Lib\AsaApi.lib /link /OPT:REF /OPT:ICF /OUT:out\WildDinoPersistence.dll || exit /b 1
dumpbin /exports out\WildDinoPersistence.dll | findstr /C:"Plugin_Init" >nul || exit /b 1
dumpbin /exports out\WildDinoPersistence.dll | findstr /C:"Plugin_Unload" >nul || exit /b 1
cl /nologo /std:c++20 /EHs /Itests /Foout\test.obj /Feout\test.exe tests\test.cpp || exit /b 1
out\test.exe || exit /b 1
