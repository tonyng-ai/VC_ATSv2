#ifndef STARSHARED_H
#define STARSHARED_H

#pragma once
/*
See this page to learn how to share dll memory
http://www.codeproject.com/Articles/240/How-to-share-a-data-segment-in-a-DLL
http://www.codeproject.com/Articles/3271/A-Fast-Mostly-User-Mode-Inter-Process-Mutex
http://www.codeproject.com/Articles/240/How-to-share-a-data-segment-in-a-DLL?fid=244&fr=26#xx0xx

see following for c#
I got it working.Was I ever tring to make this harder than it is.

I re - read chapter 2 of ".NET 2.0 Interoperability Recipes: A Problem-Solution Approach".

Here's what works.

On C++ side I removed the pointers

struct stMD
{
	float Price;
	unsigned int PriceDir;
	unsigned int PriceDirCnt;
};

// Global memory 
#pragma data_seg (".IPC") 
bool NewPoint = false; // Flag used to signal a new point. 
static stMD aryMD[100] = { { 0 } };
#pragma data_seg() 

void __stdcall RetrieveMD(stMD LatestMD[100])
{
	memcpy(LatestMD, aryMD, sizeof(aryMD));
}
On the C# side I removed both(ref)s and added[In, Out]

[StructLayout(LayoutKind.Sequential)]
public struct stMD
{
	public float Price;
	public uint PriceDir;
	public uint PriceDirCnt;
};

public static stMD[] arrayMD = new stMD[100];

[DllImport(@"Market.dll")]
public static extern void RetrieveMD([In, Out] stMD[] arrayMD);

RetrieveMD(arrayMD);
Thanks to everyone who offered help.
*/

#pragma once

//#include "StarDB.h"
#include <system_error>


/////////////////////////////////////////////////////////
//                                                     //    
//  Shared data segment declarations                   //   
//	(Declare data segment to be shared by various      //
//	applications that run as separate processes.       //
//	All applications that call this DLL share this     //
//  data segment - allowing values to be shared        //   
//  between Charting, RadarScreen, OptionStation, and  //
//  third-party applications such as Microsoft Excel.  //
//                                                     //   
/////////////////////////////////////////////////////////

//#pragma data_seg( ".IPC" )  // Beginning of shared data segment declarations

#pragma data_seg("SHARED")
//
// First, declare shared global arrays in which values are
// referenced by "element location", which is the same as 
// array index, rather than by "name".
//
//
#define MAXSHARED 10000
#define MAXstardbSHARED 999
#define MAXSHAREDNAMED 3000
#define MAXSTRINGS 10000
#define MAXSTRINGSIZE 250
#define MAXVARNAMELENGTH 100

//void* STsqlHandle[100] = { NULL };
//uintptr_t STsqlHandle[100] = { NULL };
BOOL STbShared[MAXstardbSHARED] = { FALSE };
int STiShared[MAXstardbSHARED] = { 0 };
float STfShared[MAXstardbSHARED] = { 0.0 };
double STdShared[MAXstardbSHARED] = { 0.0 };
char STsShared[MAXstardbSHARED][MAXSTRINGSIZE + 1] = { NULL };
//char ADEChannelName[ADEChannelSize][ADEChannelCharSize] = { NULL };
//char ADEBuf[ADEChannelSize][ADEBufferSize] = { NULL };
//volatile LONG ADEdest[ADEChannelSize+1] = { 0 }; // for ADELock to use
//volatile LONG Owner[ADEChannelSize+1]={0};
//volatile int Recursion[ADEChannelSize+1]={0};
//char ADEChannelNameXL[ADEChannelSize][ADEChannelCharSize] = { NULL };
//char ADEBufXL[ADEChannelSize][ADEBufferSizeXL] = { NULL };
//int ADEChannelInterval[ADEChannelSize] = { 0 };
//int ADEChannelIntervalXL[ADEChannelSize] = { 0 };
//volatile LONG ADEdestXL[ADEChannelSize + 1] = { 0 }; // for ADELock to use

/*
//
// Now declare global arrays that will store the "names"
// of "named global variables".  
//

char sSharedBoolNames[MAXSHAREDNAMED][MAXVARNAMELENGTH + 1] = { NULL };
char sSharedIntNames[MAXSHAREDNAMED][MAXVARNAMELENGTH + 1] = { NULL };
char sSharedFloatNames[MAXSHAREDNAMED][MAXVARNAMELENGTH + 1] = { NULL };
char sSharedDoubleNames[MAXSHAREDNAMED][MAXVARNAMELENGTH + 1] = { NULL };
char sSharedStringNames[MAXSHAREDNAMED][MAXVARNAMELENGTH + 1] = { NULL };


//
// Finally, declare global arrays to hold the values
// of "named" global variables.
//

BOOL bSharedNamed[MAXSHAREDNAMED] = { FALSE };
int iSharedNamed[MAXSHAREDNAMED] = { 0 };
float fSharedNamed[MAXSHAREDNAMED] = { 0.0 };
double dSharedNamed[MAXSHAREDNAMED] = { 0.0 };
char sSharedNamed[MAXSHAREDNAMED][MAXSTRINGSIZE + 1] = { NULL };
*/
#pragma data_seg()  // End of shared data segment declarations
//#pragma comment(linker, "/section:SHARED,RWS")
//http://msdn.microsoft.com/en-us/library/sf9b18xk.aspx

#pragma comment(linker, "/section:SHARED,RWS")



//#pragma const_seg("Const")
//#pragma const_seg()
//#pragma comment(linker, "/section:Const,RWS")
//does not exist #pragma comment(linker, "/section:Const,RS")
//http://msdn.microsoft.com/en-us/library/sf9b18xk.aspx

#endif //STARSHARED_H