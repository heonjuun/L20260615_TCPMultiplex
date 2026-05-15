#define _WINSOCK_DEPRECATED_NO_WARNINGS
#define FD_SETSIZE		100

#include <winsock2.h>
#include <iostream>
#include<process.h>
#include<Windows.h>
#include<thread>
#include<mutex>


#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "ws2_32")
//volatile 최적화 하지못하게 못박는 함수
unsigned 경준이돈=10000;


//spin lock
CRITICAL_SECTION 경준이돈CS;
CRITICAL_SECTION 경준이돈CS2;

std::mutex 경준이돈Mutex; //상호배제

volatile long Lock = 0; // 1 ->lock
#define SPINLOCK(LOCK)while (InterlockedCompareExchange(Lock, 1, 0) != 0){}
//#define SpinUnLock(LOCK) while


void SpinLock(volatile long* Lock)
{
	int SpinCount = 0;
	const int MaxSpinCount = 100000000;

	//atomic하게 동작하게
	while (InterlockedCompareExchange(Lock, 1, 0) != 0)
	{
		SpinCount++;
		if (SpinCount > MaxSpinCount)
		{
			YieldProcessor();//양보처리
		}
		
	}
}

void SpinUnLock(volatile long* Lock)
{
	//들어갈때는 1,0을 묻고 언락할때는 0으로 잠금
	InterlockedExchange(Lock, 0);
}




unsigned InCreasement(void* Argument)
{
	for (int i = 0; i < 10000; i++)
	{
		//EnterCriticalSection(&경준이돈CS);
		//경준이돈Mutex.lock();
		//std::lock_guard<std::mutex>lock(경준이돈Mutex);
		SpinLock(&Lock);
		경준이돈++;
		SpinUnLock(&Lock);
		//경준이돈Mutex.unlock();

		//LeaveCriticalSection(&경준이돈CS);
		
	}
	return 0;

}
unsigned DeCreasement(void* Argument)
{
	for (int i = 0; i < 10000; i++)
	{
		//EnterCriticalSection(&경준이돈CS);
		//경준이돈Mutex.lock();
		//std::lock_guard<std::mutex>lock(경준이돈Mutex);
		SpinLock(&Lock);
		경준이돈--;
		SpinUnLock(&Lock);
		//값 받아와서 1,0 중 리턴 
	

		//경준이돈Mutex.unlock();
		//LeaveCriticalSection(&경준이돈CS);
	}
	return 0;

}


//void STLInCreasement(void* Argument)
//{
//	for (int i = 0; i < 10000; i++)
//	{
//		//경준이돈.fetch_add(1);
//	}
//	
//}
//
//void STLDecreasement(void* Argument)
//{
//	for (int i = 0; i < 10000; i++)
//	{
//		//경준이돈.fetch_sub(1);
//	}
//}

//race condition 

int main()
{
	//std::thread IncreaseThread1(InCreasement);
	//std::thread DecreaseThread1(DeCreasement);
	//std::thread IncreaseThread2(InCreasement);
	//std::thread DecreaseThread2(DeCreasement);

	//CREATE_SUSPENDED
	//LPDWORD lpThreadId=0;
	//Thread(0);
	//Os님께 부탁하는거,Thread함수 알아서 실행시켜주십쇼.OS한테 쓰레드 함수 등록.
	//HANDLE ThreadHandle =CreateThread(0,0, Thread,0,0,lpThreadId);

	//IncreaseThread1.join();
	//DecreaseThread1.join();
	//DecreaseThread2.join();
	//DecreaseThread2.join();

	InitializeCriticalSection(&경준이돈CS);

	DWORD StartTime=timeGetTime();
	//kernal object, sginal->signal or non signal
	HANDLE ThreadHandles[4];
	ThreadHandles[0] = (HANDLE)_beginthreadex(0, 0, &InCreasement, 0, 0, 0);
	ThreadHandles [1] = (HANDLE)_beginthreadex(0, 0, &DeCreasement, 0, 0, 0);
	ThreadHandles[2] = (HANDLE)_beginthreadex(0, 0, &InCreasement, 0, 0, 0);
	ThreadHandles[3] = (HANDLE)_beginthreadex(0, 0, &DeCreasement, 0, 0, 0);

	

	//WaitForSingleObject(ThreadHAndle1,INFINITE);//싱글 

	//thread, sginal
	WaitForMultipleObjects(4, ThreadHandles, TRUE, INFINITE);


	
	std::cout << "돈:" << 경준이돈 << std::endl;

	std::cout << timeGetTime() - StartTime << std::endl;


	DeleteCriticalSection(&경준이돈CS);


	

	return 0;
}





//int main3()
//{
//	WSAData wsaData;
//	WSAStartup(MAKEWORD(2, 2), &wsaData);
//
//	SOCKET ServerSocket = socket(PF_INET, SOCK_STREAM, 0);
//
//	SOCKADDR_IN ServerSockAddr;
//	memset(&ServerSockAddr, 0, sizeof(ServerSockAddr));
//	ServerSockAddr.sin_family = AF_INET;
//	ServerSockAddr.sin_addr.s_addr = inet_addr("192.168.0.194");
//	ServerSockAddr.sin_port = htons(43000);
//
//	connect(ServerSocket, (SOCKADDR*)&ServerSockAddr, sizeof(ServerSockAddr));
//
//	while (true)
//	{
//		char Message[1024] = { 0, };
//		std::cin.getline(Message, 1024);
//
//		int SentBytes = send(ServerSocket, Message, (int)strlen(Message), 0);
//
//		if (SentBytes <= 0)
//		{
//			break;
//		}
//
//		int RecvBytes = recv(ServerSocket, Message, (int)sizeof(Message), 0);
//		if (RecvBytes <= 0)
//		{
//			break;
//		}
//	}
//
//	closesocket(ServerSocket);
//
//
//	WSACleanup();
//
//	return 0;
//}