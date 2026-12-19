param([string]$Zig = "zig", [switch]$Test, [switch]$Preview)
$ErrorActionPreference = 'Stop'
Push-Location -LiteralPath $PSScriptRoot
try {
    New-Item -ItemType Directory -Path build -Force | Out-Null
    $flags = @("cc", "-target", "x86_64-windows-gnu", "-O2", "-fno-fast-math", "-Wl,--stack,8388608")
    & $Zig rc /fo build/MC.res src/game.rc
    if ($LASTEXITCODE) { throw "Resource compiler failed" }
    & $Zig @flags -DNDEBUG -s '-Wl,--subsystem,windows' src/windows.c src/game.c src/pack.S src/qrcodegen.c build/MC.res -lgdi32 -luser32 -lwinmm -o build/MidnightCashier.exe
    if ($LASTEXITCODE) { throw "Windows build failed" }
    if ($Test) {
        $check = Start-Process -FilePath (Resolve-Path build/MidnightCashier.exe).Path -ArgumentList '--check' -WindowStyle Hidden -Wait -PassThru
        if ($check.ExitCode) { throw "EXE startup test failed with code $($check.ExitCode)" }
        Write-Output 'Windows startup, Enter and first chapter passed.'
        & $Zig @flags tests/play.c src/pack.S src/qrcodegen.c -o build/play.exe
        if ($LASTEXITCODE) { throw "Test build failed" }
        & .\build\play.exe
        if ($LASTEXITCODE) { throw "Campaign test failed" }
    }
    if ($Preview) {
        & $Zig @flags tests/preview.c src/pack.S src/qrcodegen.c -o build/preview.exe
        if ($LASTEXITCODE) { throw "Preview build failed" }
        & .\build\preview.exe
        if ($LASTEXITCODE) { throw "Preview run failed" }
    }
    Get-Item -LiteralPath build/MidnightCashier.exe
} finally {
    Pop-Location
}
