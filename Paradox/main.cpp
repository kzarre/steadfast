#include <iostream>
#include <chrono>
#include <thread>
#include <windows.h>

int main() {
	HANDLE hdir = CreateFile(
		L"C:\\test",
		FILE_LIST_DIRECTORY,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
		NULL,
		OPEN_EXISTING,
		FILE_FLAG_BACKUP_SEMANTICS,
		NULL
	);

	if (hdir == INVALID_HANDLE_VALUE) {
		std::cout << "cannot hdir\n";
		return 0;
	}

	BYTE buffer[4096];
	DWORD bytesReturned;

	while (true) {
		bool result = ReadDirectoryChangesW(
			hdir,
			buffer,
			sizeof(buffer),
			true,
			FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE,
			&bytesReturned,
			NULL,
			NULL
		);

		if (!result) {
			std::cout << "WE FAILED " << GetLastError() << std::endl;
			break;
		}

		//std::cout << "SOMETHING CHANGED\n" << std::endl;
		FILE_NOTIFY_INFORMATION* info = (FILE_NOTIFY_INFORMATION*)buffer;

		
		std::wstring filename(
			info->FileName,
			info->FileName + (info->FileNameLength / sizeof(WCHAR))
		);
		//std::wcout << L"File: " << filename << L" | Action: " << info->Action << L"\n";
		std::cout << info <<std::endl;
	}

	CloseHandle(hdir);

	return 0;
}