#ifndef ANALYSIS_H
#define ANALYSIS_H

#define _CRT_SECURE_NO_WARNINGS

#define maxLink				100		// maximum links in the network
#define MaxEthernetMessage	30000	// maximum number of messages in Ethernet
#define switchFabric		0		//10000000//switch fabric delay is set to 10 microseconds, showing in ps
//#define maxFrameSize		1500

#include <windows.h>

LARGE_INTEGER start, end, freq;

typedef long long int	time_type;

int NumberOfMSGs_Eth;
time_type NumberOfLinks = 0;
time_type networkSpeed = 100000;		//in Kbps
time_type m_Tau;
time_type cycle[maxLink];
time_type max_non_STI[maxLink];
double STU[maxLink];
double Xfactor[maxLink];
time_type Afactor[maxLink];
time_type Tfactor[maxLink];
time_type maxFrameSize[maxLink];

// schedulability Error Code
typedef enum Sched {
	schedulable = 1,
	unschedulable = 2,
}schedFlag;
schedFlag schedulableFlag;

// class of AVB traffic, can be A, B or Non-Real-Time (NRT)
// priority 1 is reserved for future expansion
typedef enum msgClass {
	ST = 0,
	ClassA = 1,
	ClassB = 2,
	ClassC = 3,
	ClassD = 4,
	ClassE = 5,
	ClassF = 6,
	NRT = 7,
} MsgClass;


// the struct to save the message properties
typedef struct EthrMsg
{
	time_type	ID;					//ID of the message, should be unique, input
	time_type	lengthInBytes;		//length of the message in bytes, input
	time_type	lengthInBits;		//length of the message in bits, will be calculated
	time_type	transTime;			//length in picoseconds, will be calculated
	time_type	period;				//period of the message in picoseconds
	time_type	deadline;			//deadline of the message in picoseconds
	MsgClass	priority;			//priority of the message
	time_type	link[maxLink];		//links that the message crosses
	time_type	linkNbr;			//number of links a message crosses
	time_type	non_STI[maxLink];	//computed non-ST delay per link
	time_type	max_STI;			//maximum STI that the stream can experience crossing all links
	time_type	offset[maxLink];	//the offset for ST messages on each link, in picoseconds
} EthrMsgType;
EthrMsgType *EthMsgList;


// the struct of storing the alpha (idleSlope) for the links
// the idleSlope is in Mbps
typedef struct idleSlope
{
	double	alphaP_A;
	double	alphaP_B;
	double	alphaP_C;
	double	alphaP_D;
	double	alphaP_E;
	double	alphaP_F;
	double	alphaP_NRT;
	time_type max_credit_A;
	time_type max_credit_B;
	time_type max_credit_C;
	time_type max_credit_D;
	time_type max_credit_E;
	time_type max_credit_F;
} idleSlopeValue;
idleSlopeValue linkIdleSlope[maxLink];


#endif