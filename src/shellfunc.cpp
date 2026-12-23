#include <iostream>
#include <windows.h>
#include <shellapi.h>
#include "shellfunc.h"

LPWSTR * CommandLineArgs() {
	int argc = 2;
	LPWSTR* args = CommandLineToArgvW(GetCommandLineW(), &argc);

	return args;
}