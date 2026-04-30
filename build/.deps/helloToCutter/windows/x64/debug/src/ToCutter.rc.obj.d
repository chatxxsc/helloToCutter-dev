{
    values = {
        "G:/Program Files (x86)/Windows Kits/10/bin/10.0.28000.0/x64/rc.exe",
        {
            "-nologo",
            "-D_WINDOWS",
            "-D_AFXDLL",
            "-D_UNICODE",
            "-DUNICODE",
            "-IG:/MSVC/VC/Tools/MSVC/14.44.35207/atlmfc/include",
            "-IG:/Program Files (x86)/Windows Kits/10/include/10.0.28000.0/um",
            "-IG:/Program Files (x86)/Windows Kits/10/include/10.0.28000.0/ucrt",
            "-IG:/Program Files (x86)/Windows Kits/10/include/10.0.28000.0/shared"
        }
    },
    files = {
        [[src\ToCutter.rc]],
        [[build\.objs\helloToCutter\windows\x64\debug\gens\src\cxx\pch.h_v143.pch]]
    },
    depfiles = "\
src\\resource.h",
    depfiles_format = "rc"
}