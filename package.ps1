$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
& ./build.ps1 -Test -Preview
$dest = 'build/portable'
New-Item -ItemType Directory -Force $dest | Out-Null
$files = @('DungeonQuest.exe','libgcc_s_seh-1.dll','libstdc++-6.dll','libwinpthread-1.dll',
           'openal32.dll','sfml-audio-2.dll','sfml-graphics-2.dll','sfml-system-2.dll','sfml-window-2.dll')
foreach ($file in $files) { Copy-Item "build/preview/$file" $dest }
Copy-Item README.md $dest
Copy-Item ../SFML-2.6.2/license.md "$dest/SFML-license.md"
$paths = ($files + @('README.md','SFML-license.md')) | ForEach-Object { "$dest/$_" }
Compress-Archive -LiteralPath $paths -DestinationPath DungeonQuest-Windows-x64.zip -Force
