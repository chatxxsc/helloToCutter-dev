add_rules("mode.debug", "mode.release")

-- MSVC with MFC
local msvc_root = "G:/MSVC/VC/Tools/MSVC/14.44.35207"
local mfc_include = msvc_root .. "/atlmfc/include"
local mfc_lib_x64 = msvc_root .. "/atlmfc/lib/x64"
local win10sdk_bin = "G:/Program Files (x86)/Windows Kits/10/bin/10.0.28000.0/x64"
local win10sdk_include = "G:/Program Files (x86)/Windows Kits/10/include/10.0.28000.0"

target("helloToCutter")
    set_kind("binary")
    add_files("src/*.cpp")
    add_files("src/*.rc")
    set_toolchains("msvc")
    set_symbols("debug")
    
    -- Resource compiler
    set_toolset("mrc", win10sdk_bin .. "/rc.exe")
    
    -- MFC settings
    add_defines("_WINDOWS", "_AFXDLL", "_UNICODE", "UNICODE")
    add_cxflags("/EHsc", "/W3", "/Zc:wchar_t", "/Zc:forScope", "/utf-8")
    add_rcflags("/c65001")
    add_ldflags("/SUBSYSTEM:WINDOWS", "/ENTRY:wWinMainCRTStartup", {force = true})
    
    -- Add MFC and Windows SDK include/lib paths
    add_includedirs(mfc_include)
    add_includedirs(win10sdk_include .. "/um")
    add_includedirs(win10sdk_include .. "/ucrt")
    add_includedirs(win10sdk_include .. "/shared")
    add_linkdirs(mfc_lib_x64)
    
    -- Link MFC libraries (debug)
    add_links("mfc140ud", "mfcs140ud")
    
    -- Ignore conflicting default libs
    add_ldflags("/NODEFAULTLIB:libcmt.lib", "/NODEFAULTLIB:libcmtd.lib")
    
    -- Precompiled header
    set_pcxxheader("src/pch.h")
