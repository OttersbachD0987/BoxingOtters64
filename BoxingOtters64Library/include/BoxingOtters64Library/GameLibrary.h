#pragma once
#ifndef BOXING_OTTERS_64_LIBRARY__GAME_LIBRARY_H
#define BOXING_OTTERS_64_LIBRARY__GAME_LIBRARY_H
#include <cstdlib>
#include <cstdint>
#include <string>
#include <vector>

#if defined(_WIN32) || defined(_WIN64)
    #define GAME_FILE_EXTENSION ".dll"
    #ifdef DLL_EXPORTS
        #define GAME_API __declspec(dllexport)
    #else
        #define GAME_API __declspec(dllimport)
    #endif
    #include <Windows.h>
    #define GameLibraryHandle HINSTANCE
    #define GameLoadLibrary(a_libraryName) LoadLibraryW(a_libraryName.c_str())
    #define GameLoadFunction(a_libraryHandle, a_functionName) GetProcAddress(a_libraryHandle, a_functionName)
    #define GameCloseLibrary(a_libraryHandle) FreeLibrary(a_libraryHandle)
    #define GameCallPrefix __stdcall
#endif
#if defined(__linux__) || defined(__unix__) || defined(linux)
    #define GAME_FILE_EXTENSION ".so"
    #define GAME_API
    #include <dlfcn.h>
    #define GameLibraryHandle void *
    #define GameLoadLibrary(a_libraryName) dlopen(StringFromWString(a_libraryName).c_str(), RTLD_LAZY)
    #define GameLoadFunction(a_libraryHandle, a_functionName) dlsym(a_libraryHandle, a_functionName)
    #define GameCloseLibrary(a_libraryHandle) dlclose(a_libraryHandle)
    #define GameCallPrefix
#endif
#if defined(__APPLE__)
    #define GAME_FILE_EXTENSION ".dylib"
    #define GAME_API
    #include <dlfcn.h>
    #define GameLibraryHandle void *
    #define GameLoadLibrary(a_libraryName) dlopen(StringFromWString(a_libraryName).c_str(), RTLD_LAZY)
    #define GameLoadFunction(a_libraryHandle, a_functionName) dlsym(a_libraryHandle, a_functionName)
    #define GameCloseLibrary(a_libraryHandle) dlclose(a_libraryHandle)
    #define GameCallPrefix
#endif
#endif
