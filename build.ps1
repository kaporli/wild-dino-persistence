#Requires -Version 7.0
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force .deps,out | Out-Null
function Get-PinnedSource($Name, $Repo, $Tag, $Commit) {
    $dir = ".deps/$Name"
    if (!(Test-Path $dir)) {
        git clone --quiet --depth 1 --branch $Tag "https://github.com/$Repo.git" $dir
        if ($LASTEXITCODE) { throw "Clone failed for $Name" }
    }
    if ((git -C $dir rev-parse HEAD) -ne $Commit -or (git -C $dir status --porcelain)) {
        throw "Expected a clean checkout of $Name at $Commit"
    }
}
Get-PinnedSource api ArkServerApi/AsaApi 2.11 bd376a0422291b0b1bf15a0b7868e7e275605da9
Get-PinnedSource fmt fmtlib/fmt 11.2.0 40626af88bd7df9a5fb80be7b25ac85b122d6c21
$archive = '.deps/AsaApi.zip'
if (!(Test-Path $archive)) {
    Invoke-WebRequest 'https://github.com/ArkServerApi/AsaApi/releases/download/2.11/AsaApi_2.11.zip' -OutFile $archive
}
if ((Get-FileHash $archive).Hash -ne '64f5f1165ef73f3439bba3794e77e379489167cc385c0ac5c4717ca60ad3e88a') {
    throw 'AsaApi release checksum mismatch'
}
tar -xf $archive -C .deps Lib/AsaApi.lib
if ($LASTEXITCODE) { throw 'Failed to extract AsaApi.lib' }
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products '*' -version '[17,18)' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (!$vs) { throw 'Install Visual Studio 2022 with Desktop development with C++' }
$env:WDP_VS = $vs
& .\compile.cmd
if ($LASTEXITCODE) { throw 'Compilation or tests failed' }
Get-FileHash .\out\WildDinoPersistence.dll
