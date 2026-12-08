<#
.SYNOPSIS
    The launchers SiN Gold VR puts beside sin.exe - shared by deploy.ps1 and package.ps1, so that
    an install from a build and one from the release zip start the game the same way.
#>

# Name of each launcher, and the lines of its .bat. logfile 2 keeps sinvr\qconsole.log (or
# sinvr2015\qconsole.log) written as it goes, which is what to send with a bug report.
function Get-SinVrLaunchers {
    $common = "+set vid_ref vr +set logfile 2"

    # Wages of Sin's menus, dialogue and their pictures are found in <game folder>\locale by the
    # folder's own name; without them the expansion shows SiN's menus, whose New Game starts SiN.
    # sinvr2015\locale is the mod's own folder: each language in it links (a junction, no
    # administrator needed, nothing of the game's copied or changed) to 2015\locale's dialogue and
    # pictures, and its menus are written by ref_vr.dll, with the VR settings added (vr_menu.c).
    # 1.0.3 and before linked the whole of locale, which is taken back first - rmdir on a junction
    # takes the link alone.
    $link = @(
        'for %%A in ("sinvr2015\locale") do set "sinvr_attr=%%~aA"',
        'if defined sinvr_attr if "%sinvr_attr:~8,1%"=="l" rmdir "sinvr2015\locale"',
        'set "sinvr_attr="',
        'for /d %%L in ("2015\locale\*") do (',
        '  if not exist "sinvr2015\locale\%%~nxL\" mkdir "sinvr2015\locale\%%~nxL"',
        '  for /d %%S in ("%%L\*") do if /i not "%%~nxS"=="menus" if not exist "sinvr2015\locale\%%~nxL\%%~nxS" mklink /J "sinvr2015\locale\%%~nxL\%%~nxS" "%%S" >nul',
        ')'
    )

    $games = [ordered]@{
        "SiN VR.bat"                             = @{ Game = "sinvr";     Vr = 1 }
        "SiN VR (flatscreen).bat"                = @{ Game = "sinvr";     Vr = 0 }
        "SiN VR - Wages of Sin.bat"              = @{ Game = "sinvr2015"; Vr = 1 }
        "SiN VR - Wages of Sin (flatscreen).bat" = @{ Game = "sinvr2015"; Vr = 0 }
    }

    $launchers = [ordered]@{}
    foreach ($name in $games.Keys) {
        $g = $games[$name]
        $lines = @(
            "@echo off",
            "rem SiN Gold VR: starts SiN through the VR renderer and mod.",
            "cd /d `"%~dp0`""
        )
        if ($g.Game -eq "sinvr2015") {
            $lines += $link
        }
        $lines += "start `"`" sin.exe +set game $($g.Game) $common +set vr_enable $($g.Vr) %*"
        $launchers[$name] = $lines
    }
    return $launchers
}
