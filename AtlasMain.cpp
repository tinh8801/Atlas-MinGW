// Atlas main entry point

#include "stdafx.h"
#include <ctime>
//#include <string>
#include <cstring>
#include <vector>
#ifdef _WIN32
#include <conio.h>
#else
#include <curses.h>
#endif
#ifdef _WIN32
#include <io.h>
#endif
#include <fcntl.h>
#include "AtlasCore.h"
using namespace std;

//int _tmain(int argc, _TCHAR* argv[])
int main(int argc, char* argv[])
{
	clock_t StartTime, EndTime, ElapsedTime;
	int argoff = 0;
	int retcode = 0;

	Logger.SetLogStatus(false);
	StartTime = clock();
	//int old_mode = _setmode(_fileno(stdout), _O_U16TEXT); //set stdout sang UTF-16
	#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	#endif
	printf("Atlas 1.12 by Klarth\n");
	printf("Port sang Linux bởi Huy Thắng\n");
	
	if (argc != 3 && argc != 5)
	{
		printf("Sử dụng: %s [tham số] ROM.ext Script.txt\n", argv[0]);
		printf("Tham số: -d filename hoặc -d stdout (gỡ lỗi)\n");
		printf("Tham số trong ngoặc vuông là tùy chọn\n\n");
		printf("Nhấn phím bất kỳ để tiếp tục\n");
		//int m = _setmode(_fileno(stdout), old_mode); // trả về mode cũ
		(void)getch();
		return 1;
	}

	if (strcmp("-d", argv[1]) == 0)
	{
		if (strcmp("stdout", argv[2]) == 0)
			Atlas.SetDebugging(stdout);
		else
			Atlas.SetDebugging(fopen(argv[2], "w"));
		argoff += 2;
	}

	if (!Atlas.Insert(argv[1 + argoff], argv[2 + argoff]))
	{
		printf("Chèn script thất bại\n\n");
		retcode = 2;
	}

	EndTime = clock();

	ElapsedTime = EndTime - StartTime;

	printf("Thời gian thực thi: %u msecs\n", (unsigned int)ElapsedTime);

	return retcode;
}
