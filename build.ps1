param([switch]$Test)
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$env:Path = "$(Resolve-Path ../mingw64/bin);$env:Path"
$sf = '../SFML-2.6.2'
New-Item -Force -ItemType Directory build | Out-Null
foreach ($lib in 'graphics','window','system') {
    Copy-Item "$sf/bin/sfml-$lib-2.dll" build
}
foreach ($dll in 'libgcc_s_seh-1','libstdc++-6','libwinpthread-1') {
    Copy-Item "../mingw64/bin/$dll.dll" build
}
$flags = @('-std=c++17','-Wall','-Wextra','-O1','-Isrc',"-I$sf/include")
$paths = @('-L../mingw64/lib','-B../mingw64/lib/gcc/x86_64-w64-mingw32/13.1.0/','-B../mingw64/x86_64-w64-mingw32/lib/')
$libs = @("-L$sf/lib",'-lsfml-graphics','-lsfml-window','-lsfml-system','-lwinmm','-limm32')
$objects = @()
foreach ($file in Get-ChildItem src/*.cpp) {
    $obj = "build/$($file.BaseName).o"
    $inputs = @($file) + @(Get-ChildItem src/*.h)
    if (!(Test-Path $obj) -or ($inputs | Where-Object LastWriteTime -gt (Get-Item $obj).LastWriteTime)) {
        g++ @paths @flags -c "src/$($file.Name)" -o $obj
        if ($LASTEXITCODE) { throw "Compile failed in $file" }
    }
    if ($file.BaseName -ne 'main') { $objects += $obj }
}
g++ @paths build/main.o @objects @libs -mwindows -o build/DungeonQuest.exe
if ($LASTEXITCODE) { throw 'Link failed' }
if ($Test) {
    g++ @paths @flags tests/test.cpp @objects @libs -o build/tests.exe
    if ($LASTEXITCODE) { throw 'Test build failed' }
    & ./build/tests.exe
    if ($LASTEXITCODE) { throw 'Tests failed' }
    Write-Host 'Tests passed'
}
