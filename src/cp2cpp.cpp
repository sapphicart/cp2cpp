#include <iostream>
#include <windows.h>
#include <fileapi.h>
#include <heapapi.h>
#include <processthreadsapi.h>
#include "shellfunc.h"
#include <winbase.h>

void GetSrcFile(HANDLE src, HANDLE dest);
void CopyDestToSrc(HANDLE src, HANDLE dest, char* mallocPtr, __int64 filSize);

int main() {
	LPWSTR* args = CommandLineArgs();

	HANDLE src = CreateFileW(args[1], GENERIC_READ, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	HANDLE dest = CreateFileW(args[2], GENERIC_READ | GENERIC_WRITE, NULL, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	LocalFree(args);

	if (src == INVALID_HANDLE_VALUE || dest == INVALID_HANDLE_VALUE) {
		std::cout << "Error during file creation/opening.\n";
		ExitProcess(1);
	}
	else {
		GetSrcFile(src, dest);
	}
}


void GetSrcFile(HANDLE src, HANDLE dest) {
	LARGE_INTEGER fileSize = { 0 };
	BOOL getSize = GetFileSizeEx(src, &fileSize);

	if (getSize) {
		__int64 buffSize = fileSize.QuadPart;

		HANDLE ptr = GetProcessHeap();

		if (ptr == INVALID_HANDLE_VALUE) {
			std::cout << "Error while getting process heap.\n";
			ExitProcess(1);
		}

		else {

			char* buffer = (char*)HeapAlloc(ptr, HEAP_GENERATE_EXCEPTIONS, (int)buffSize);

			if (buffer == NULL) {
				std::cout << "Error allocating memory.\n";
				ExitProcess(1);
			}

			else {
				CopyDestToSrc(src, dest, buffer, buffSize);
			}
		}
	}

	else {
		std::cout << "Error while opening source file.\n";
		ExitProcess(1);
	}

}


void CopyDestToSrc(HANDLE src, HANDLE dest, char* mallocPtr, __int64 fileSize) {
	BOOL readFile = ReadFile(src, mallocPtr, (int)fileSize, NULL, NULL);

	if (readFile) {
		BOOL writeFile = WriteFile(dest, mallocPtr, (int)fileSize, NULL, NULL);

		if (writeFile) {
			std::cout << "File copied successfully!\n";
			ExitProcess(0);
		}

		else {
			std::cout << "Error while reading file.\n";
			ExitProcess(1);
		}
	}
}