#include "analysis.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

int compareStrings(char* str1, char* str2) {
	int equal = 1;
	for (int i = 0; i < strlen(str2); i++) {
		if (str1[i] != str2[i]) {
			equal = 0;
		}
	}
	return equal;
}

time_type getParameter(char* str) {
	char parameter[100];
	int pos_parameter = 0;
	int is_parameter = 0;
	for (int i = 0; i < strlen(str); i++) {
		if (str[i] == '\n') {
			break;
		}
		if (is_parameter == 1) {
			parameter[pos_parameter] = str[i];
			pos_parameter++;
		}
		if (str[i] == ' ' && str[i-1] == '=') {
			is_parameter = 1;
		}
	}
	parameter[pos_parameter] = '\0';
	return atoll(parameter);
}

MsgClass getClass(char* str) {
	char msg_class[10];
	int pos_class = 0;
	int is_class = 0;
	for (int i = 0; i < strlen(str); i++) {
		if (str[i] == '\n') {
			break;
		}
		if (is_class == 1) {
			msg_class[pos_class] = str[i];
			pos_class++;
		}
		if (str[i] == ' ' && str[i - 1] == '=') {
			is_class = 1;
		}
	}
	msg_class[pos_class] = '\0';
	if (compareStrings(msg_class, "ST")) {
		return ST;
	}
	else if (compareStrings(msg_class, "ClassA")) {
		return ClassA;
	}
	else if (compareStrings(msg_class, "ClassB")) {
		return ClassB;
	}
	else if (compareStrings(msg_class, "ClassC")) {
		return ClassC;
	}
	else if (compareStrings(msg_class, "ClassD")) {
		return ClassD;
	}
	else if (compareStrings(msg_class, "ClassE")) {
		return ClassE;
	}
	else if (compareStrings(msg_class, "ClassF")) {
		return ClassF;
	}
	else if (compareStrings(msg_class, "NRT")) {
		return NRT;
	}
}

// As mentioned in the main, this function is to add the frame parameters from a txt file.
// Probably not necessary in this integration with Rubus.
int addMessage_industry(char* exp_ID) {

	FILE* fp;
	char str[100];
	char filename[100];
	
	strcpy(filename, ".\\Experiment");
	strcat(filename, exp_ID);
	strcat(filename, "\\MaxST_Input.txt");

	fp = fopen(filename, "r");
	if (fp == NULL) {
		printf("Could not open file %s", filename);
		return 1;
	}

	int message_ID = -1;
	int link_ID = 0;
	int offset_ID = 0;

	while (fgets(str, 100, fp) != NULL)
		if (compareStrings(str, "message")) {
			message_ID++;
			EthMsgList[message_ID].ID = message_ID;
			printf("\nEthMsgList[%i].ID = %lld;\n", message_ID, EthMsgList[message_ID].ID);
			link_ID = 0;
			offset_ID = 0;
		}
		else if (compareStrings(str, "length")) {
			EthMsgList[message_ID].lengthInBytes = getParameter(str);
			printf("EthMsgList[%i].lengthInBytes = %lld;\n", message_ID, EthMsgList[message_ID].lengthInBytes);
		}
		else if (compareStrings(str, "period")) {
			EthMsgList[message_ID].period = getParameter(str) * 1000000;
			printf("EthMsgList[%i].period = %lld;\n", message_ID, EthMsgList[message_ID].period);
		}
		else if (compareStrings(str, "deadline")) {
			EthMsgList[message_ID].deadline = getParameter(str) * 1000000;
			printf("EthMsgList[%i].deadline = %lld;\n", message_ID, EthMsgList[message_ID].deadline);
		}
		else if (compareStrings(str, "priority")) {
			EthMsgList[message_ID].priority = getClass(str);
			printf("EthMsgList[%i].priority = %d;\n", message_ID, (int)EthMsgList[message_ID].priority);
		}
		else if (compareStrings(str, "linkNbr")) {
			EthMsgList[message_ID].linkNbr = getParameter(str);
			printf("EthMsgList[%i].linkNbr = %lld;\n", message_ID, EthMsgList[message_ID].linkNbr);
		}
		else if (compareStrings(str, "link")) {
			EthMsgList[message_ID].link[link_ID] = getParameter(str);
			if (EthMsgList[message_ID].link[link_ID] > NumberOfLinks) {
				NumberOfLinks = EthMsgList[message_ID].link[link_ID];
			}
			printf("EthMsgList[%i].link[%i] = %lld;\n", message_ID, link_ID, EthMsgList[message_ID].link[link_ID]);
			link_ID++;
		}
		else if (compareStrings(str, "offset") && offset_ID < EthMsgList[message_ID].linkNbr) {
			EthMsgList[message_ID].offset[offset_ID] = getParameter(str) * 1000000;
			printf("EthMsgList[%i].offset[%i] = %lld;\n", message_ID, offset_ID, EthMsgList[message_ID].offset[offset_ID]);
			offset_ID++;
		}
	fclose(fp);

	message_ID++;

	return message_ID;
}

void addIdleSlope_ariel() {
	for (int i = 0; i < maxLink; i++) {
		linkIdleSlope[i].alphaP_A = 0.37;
		linkIdleSlope[i].alphaP_B = 0.37;
		linkIdleSlope[i].alphaP_C = 0;
		linkIdleSlope[i].alphaP_D = 0;
		linkIdleSlope[i].alphaP_E = 0;
		linkIdleSlope[i].alphaP_F = 0;
		linkIdleSlope[i].alphaP_NRT = 0;
		linkIdleSlope[i].max_credit_A = 0;
		linkIdleSlope[i].max_credit_B = 0;
		linkIdleSlope[i].max_credit_C = 0;
		linkIdleSlope[i].max_credit_D = 0;
		linkIdleSlope[i].max_credit_E = 0;
		linkIdleSlope[i].max_credit_F = 0;
	}
}


// As mentioned in the main, this function assigns the bandwidth reservation per link.
// This should be decided by the user or ponderated between classes.
// Probably not necessary in this integration with Rubus.
void addIdleSlope_industry() {
	time_type link;
	double A;
	double B;
	double C;
	double D;
	double E;
	double F;
	double BE;

	double U;

	
	for (int i = 0; i < maxLink; i++) {
		linkIdleSlope[i].alphaP_A = 0;
		linkIdleSlope[i].alphaP_B = 0;
		linkIdleSlope[i].alphaP_C = 0;
		linkIdleSlope[i].alphaP_D = 0;
		linkIdleSlope[i].alphaP_E = 0;
		linkIdleSlope[i].alphaP_F = 0;
		linkIdleSlope[i].alphaP_NRT = 0;
		linkIdleSlope[i].max_credit_A = 0;
		linkIdleSlope[i].max_credit_B = 0;
		linkIdleSlope[i].max_credit_C = 0;
		linkIdleSlope[i].max_credit_D = 0;
		linkIdleSlope[i].max_credit_E = 0;
		linkIdleSlope[i].max_credit_F = 0;
	}

	for (int i = 0; i < NumberOfMSGs_Eth; i++) {
		for (int j = 0; j < EthMsgList[i].linkNbr; j++) {
			link = EthMsgList[i].link[j];
			U = (double)EthMsgList[i].transTime / (double)EthMsgList[i].period;
			if (EthMsgList[i].priority == ClassA) {
				linkIdleSlope[link].alphaP_A += U;
			}
			else if (EthMsgList[i].priority == ClassB) {
				linkIdleSlope[link].alphaP_B += U;
			}
			else if (EthMsgList[i].priority == ClassC) {
				linkIdleSlope[link].alphaP_C += U;
			}
			else if (EthMsgList[i].priority == ClassD) {
				linkIdleSlope[link].alphaP_D += U;
			}
			else if (EthMsgList[i].priority == ClassE) {
				linkIdleSlope[link].alphaP_E += U;
			}
			else if (EthMsgList[i].priority == ClassF) {
				linkIdleSlope[link].alphaP_F += U;
			}
			else if (EthMsgList[i].priority == NRT) {
				linkIdleSlope[link].alphaP_NRT += U;
			}
		}
	}

	for (int i = 0; i < maxLink; i++) {
		A = linkIdleSlope[i].alphaP_A;
		B = linkIdleSlope[i].alphaP_B;
		C = linkIdleSlope[i].alphaP_C;
		D = linkIdleSlope[i].alphaP_D;
		E = linkIdleSlope[i].alphaP_E;
		F = linkIdleSlope[i].alphaP_F;
		BE = linkIdleSlope[i].alphaP_NRT;
		linkIdleSlope[i].alphaP_A = (1.0 - BE) * (A / (A + B + C + D + E + F));
		linkIdleSlope[i].alphaP_B = (1.0 - BE) * (B / (A + B + C + D + E + F));
		linkIdleSlope[i].alphaP_C = (1.0 - BE) * (C / (A + B + C + D + E + F));
		linkIdleSlope[i].alphaP_D = (1.0 - BE) * (D / (A + B + C + D + E + F));
		linkIdleSlope[i].alphaP_E = (1.0 - BE) * (E / (A + B + C + D + E + F));
		linkIdleSlope[i].alphaP_F = (1.0 - BE) * (F / (A + B + C + D + E + F));
	}
}


time_type LCMcalc(time_type v1, time_type v2) {
	time_type lcm;
	time_type n1, n2;

	n1 = v1;
	n2 = v2;
	
	while (n1 != n2) {
		if (n1 > n2) {
			n1 = n1 - n2;
		}
		else {
			n2 = n2 - n1;
		}
	}

	lcm = (v1 / n1) * v2;
	return lcm;
}

// define cycle of the ST class per link, the member is the link ID
// cycle is the cycle of gates operation (when it repeats again)
void cycleLink() {
	int i, l, m;
	int count;
	time_type lcmValue = 0;

	for (i = 0; i < maxLink; i++) {
		cycle[i] = 0;
	}

	for (l = 0; l < maxLink; l++) {
		count = 0;
		lcmValue = 0;
		for (m = 0; m < NumberOfMSGs_Eth; m++) {
			if (EthMsgList[m].priority == ST) {
				if (checkSharedLink(l, m) >= 0) {
					count++;
					if (count == 1) {
						lcmValue = EthMsgList[m].period;
					}
					else {
						lcmValue = LCMcalc(lcmValue, EthMsgList[m].period);
					}
				}
			}
		}
		cycle[l] = lcmValue;
	}
}

// caclulate the length in bits and transmission time in picoseconds, note the length input is in bytes
void extractTransTime(){
	int i, l, link;
	for (i = 0; i < NumberOfMSGs_Eth; i++) {
		EthMsgList[i].lengthInBits = (EthMsgList[i].lengthInBytes) * 8;
		EthMsgList[i].transTime = EthMsgList[i].lengthInBits * m_Tau;
		if (EthMsgList[i].priority == ST) {
			for (l = 0; l < EthMsgList[i].linkNbr; l++) {
				link = EthMsgList[i].link[l];
				STU[link] = STU[link] + ((double)EthMsgList[i].transTime / EthMsgList[i].period);
				if (maxFrameSize[link] < EthMsgList[i].transTime) {
					maxFrameSize[link] = EthMsgList[i].transTime;
				}
			}
		}
	}
}

// check if message m share link l with message i
int checkSharedLink(long int l, long int i)
{
	int x;

	for (x = 0; x < EthMsgList[i].linkNbr; x++) {
		if (EthMsgList[i].link[x] == l) {
			//return 1; DANI:30/09/2024
			return x;
		}
	}
	return -1;
}


double alphaPositive(int p, time_type link) {
	switch (p) {
		case 1: return linkIdleSlope[link].alphaP_A;
		case 2: return linkIdleSlope[link].alphaP_B;
		case 3: return linkIdleSlope[link].alphaP_C;
		case 4: return linkIdleSlope[link].alphaP_D;
		case 5: return linkIdleSlope[link].alphaP_E;
		case 6: return linkIdleSlope[link].alphaP_F;
		default: return -1;
	}
}

void remove_element(int* src, int size, int element, int* dest, int* new_size) {
	int j = 0;
	for (int i = 0; i < size; i++) {
		if (src[i] != element) {
			dest[j] = src[i];
			j++;
		}
	}
	*new_size = j;
}

double compute_CR_min(int* H, int size, int l) {

	int h;
	double alpha;
	double cmax;
	double cr;
	double max_cr;
	int sub_H[6];
	int new_size;
	double cr_sub;

	max_cr = 0;

	alpha = 0;
	for (int i = 0; i < size; i++) {
		alpha = alpha + alphaPositive(H[i], l);
	}
	alpha = 1.0 - alpha;

	for (int i = 0; i < size; i++) {
		h = H[i];

		cmax = 0;
		for (int j = 0; j < NumberOfMSGs_Eth; j++) {
			if (EthMsgList[j].priority == h) {
				if (checkSharedLink(l, j) >= 0) {
					if (EthMsgList[j].transTime > cmax) {
						cmax = EthMsgList[j].transTime;
					}
				}
			}
		}

		if (size == 1) {
			cr_sub = 0;
		}
		else {
			remove_element(H, size, h, sub_H, &new_size);
			cr_sub = compute_CR_min(sub_H, new_size, l);
		}
		
		cr = alpha * cmax + cr_sub;
		if (cr > max_cr) {
			max_cr = cr;
		}
	}

	return max_cr;
}


// calculate response time of AVB Ethernet messages
// all response times are calculated in picoseconds
void Compute_max_STI()
{
	int m, l, i;
	int linkID;
	time_type Blocking;
	time_type samePriorityInt;
	time_type itselfInt;
	time_type hPriorityInt; //DANI: 2023/11/07
	int H[6];
	int sizeH;
	double HH;
	double aP;
	time_type t = 0;
	time_type prev_t = 0;
	int off = 0;

	// all values are in picoseconds
	
	for (m = 0; m < NumberOfMSGs_Eth; m++) {
		if (EthMsgList[m].priority > ST && EthMsgList[m].priority < NRT) { //DANI: 2023/11/07
			t = EthMsgList[m].transTime;
			for (l = 0; l < EthMsgList[m].linkNbr; l++) {
				Blocking = 0;
				itselfInt = 0;
				samePriorityInt = 0;
				hPriorityInt = 0; //DANI: 2023/11/07
				linkID = EthMsgList[m].link[l];

				// find the same priority interference
				for (i = 0; i < NumberOfMSGs_Eth; i++) {
					if (EthMsgList[i].priority == EthMsgList[m].priority) { //DANI: 2023/11/07
						if (m != i) {
							if (checkSharedLink(EthMsgList[m].link[l], i) >= 0) {
								aP = alphaPositive(EthMsgList[m].priority, linkID);
								samePriorityInt = samePriorityInt + ((double)(EthMsgList[i].transTime * ceil(EthMsgList[i].deadline / EthMsgList[i].period)) / aP);
							}
						}
					}
				}
				
				// find the interference of the message itself
				itselfInt = EthMsgList[m].transTime;
				
				// find the blocking
				for (i = 0; i < NumberOfMSGs_Eth; i++) {
					if (EthMsgList[i].priority > EthMsgList[m].priority) {
						if (checkSharedLink(linkID, i) >= 0) {
							if (EthMsgList[i].transTime > Blocking) {
								Blocking = EthMsgList[i].transTime;
							}
						}
					}
				}
				
				// find the higher priority interference
				sizeH = 0;
				HH = 0;
				hPriorityInt = 0;
				if (EthMsgList[m].priority > ClassA) {
					for (int h = 1; h < EthMsgList[m].priority; h++) {
						H[h - 1] = h;
						sizeH++;
						HH = HH + alphaPositive(h, linkID);
					}
					hPriorityInt = ((double)(Blocking * HH) + compute_CR_min(H, sizeH, linkID)) / (1.0 - HH);
				}
				//printf("samePriorityInt = %lld\n", samePriorityInt);
				//printf("hPriorityInt = %lld\n", hPriorityInt);
				//printf("Blocking = %lld\n", Blocking);
				//printf("itselfInt = %lld\n", itselfInt);

				if (EthMsgList[m].priority == ClassA) { //DANI: 2024/11/17
					if (Blocking + hPriorityInt > linkIdleSlope[linkID].max_credit_A) {
						linkIdleSlope[linkID].max_credit_A = Blocking + hPriorityInt;
					}
				}
				else if (EthMsgList[m].priority == ClassB) {
					if (Blocking + hPriorityInt > linkIdleSlope[linkID].max_credit_B) {
						linkIdleSlope[linkID].max_credit_B = Blocking + hPriorityInt;
					}
				}
				else if (EthMsgList[m].priority == ClassC) {
					if (Blocking + hPriorityInt > linkIdleSlope[linkID].max_credit_C) {
						linkIdleSlope[linkID].max_credit_C = Blocking + hPriorityInt;
					}
				}
				else if (EthMsgList[m].priority == ClassD) {
					if (Blocking + hPriorityInt > linkIdleSlope[linkID].max_credit_D) {
						linkIdleSlope[linkID].max_credit_D = Blocking + hPriorityInt;
					}
				}
				else if (EthMsgList[m].priority == ClassE) {
					if (Blocking + hPriorityInt > linkIdleSlope[linkID].max_credit_E) {
						linkIdleSlope[linkID].max_credit_E = Blocking + hPriorityInt;
					}
				}
				else if (EthMsgList[m].priority == ClassF) {
					if (Blocking + hPriorityInt > linkIdleSlope[linkID].max_credit_F) {
						linkIdleSlope[linkID].max_credit_F = Blocking + hPriorityInt;
					}
				}

				// calculate non-ST interference
				EthMsgList[m].non_STI[l] = samePriorityInt + Blocking + hPriorityInt + itselfInt;
				if (max_non_STI[linkID] < EthMsgList[m].non_STI[l]) {
					max_non_STI[linkID] = EthMsgList[m].non_STI[l];
				}
			}
		}
	}
	
	for (m = 0; m < NumberOfMSGs_Eth; m++) {
		if (EthMsgList[m].priority > ST && EthMsgList[m].priority < NRT) {
			// calculate the max-STI for message m crossing all links
			for (l = 0; l < EthMsgList[m].linkNbr; l++) {
				EthMsgList[m].max_STI = EthMsgList[m].max_STI + EthMsgList[m].non_STI[l];
			}
			// add the switch fabric latency
			EthMsgList[m].max_STI = EthMsgList[m].max_STI + (EthMsgList[m].linkNbr - 1) * switchFabric;
			// substract from deadline
			EthMsgList[m].max_STI = EthMsgList[m].deadline - EthMsgList[m].max_STI;
		}
	}
}


//Compute ST bandwidth ponderation factor
double compute_X_factor(int m, int f) {
	double factor = 0.0;
	double increment = 10.0;
	time_type link;
	time_type prevMaxSTI;
	time_type maxSTI;
	time_type linkMaxSTI;
	int done = 1;
	int negMaxSTI;

	//if (EthMsgList[m].max_STI < 0) {
	//	for (int l = 0; l < EthMsgList[m].linkNbr; l++) {
	//		link = EthMsgList[m].link[l];
	//		if (Xfactor[link] == -1) {
	//			return 0;
	//		}
	//	}
	//	return INFINITY;
	//}

	for (int i = 0; i < f; i++) {
		maxSTI = 0;
		prevMaxSTI = -1;
		negMaxSTI = 0;
		while (maxSTI < EthMsgList[m].max_STI && prevMaxSTI < maxSTI && negMaxSTI == 0) {
			prevMaxSTI = maxSTI;
			factor = factor + increment;
			maxSTI = 0;
			for (int l = 0; l < EthMsgList[m].linkNbr; l++) {
				link = EthMsgList[m].link[l];
				if (Xfactor[link] == -1) {
					//maxSTI = maxSTI + ((factor * STU[link]) / (1.0 - (factor * STU[link]))) * max_non_STI[link];
					linkMaxSTI = ((factor * STU[link] * max_non_STI[link] + maxFrameSize[link] + 42 * 8 * m_Tau) / (1.0 - (factor * STU[link])));
					maxSTI = maxSTI + linkMaxSTI;
					done = 0;
					if (linkMaxSTI < 0) {
						negMaxSTI = 1;
						break;
					}
					//if (m == 75) {
					//	printf("factor = %lf; EthMsgList[m].max_STI = %lld, maxSTI = %lld\n", factor, EthMsgList[m].max_STI, maxSTI);
					//}
				}
				else {
					//maxSTI = maxSTI + ((Xfactor[link] * STU[link]) / (1.0 - (Xfactor[link] * STU[link]))) * max_non_STI[link];
					linkMaxSTI = ((Xfactor[link] * STU[link] * max_non_STI[link] + maxFrameSize[link] + 42 * 8 * m_Tau) / (1.0 - (Xfactor[link] * STU[link])));
					maxSTI = maxSTI + linkMaxSTI;
					//if (m == 75) {
					//	printf("Xfactor[link] = %lf; EthMsgList[m].max_STI = %lld, maxSTI = %lld\n", Xfactor[link], EthMsgList[m].max_STI, maxSTI);
					//}
				}
			}
			if (maxSTI == 0 || done == 1) {
				return INFINITY;
			}
		}
		factor = factor - increment;
		increment = increment / 10;
	}
	
	if (factor <= 0) {
		factor = 0.0;
		maxSTI = 0;
		for (int l = 0; l < EthMsgList[m].linkNbr; l++) {
			link = EthMsgList[m].link[l];
			if (Xfactor[link] == -1) {
				//maxSTI = maxSTI + ((factor * STU[link]) / (1.0 - (factor * STU[link]))) * max_non_STI[link];
				linkMaxSTI = ((factor * STU[link] * max_non_STI[link] + maxFrameSize[link] + 42 * 8 * m_Tau) / (1.0 - (factor * STU[link])));
				maxSTI = maxSTI + linkMaxSTI;
			}
			else {
				//maxSTI = maxSTI + ((Xfactor[link] * STU[link]) / (1.0 - (Xfactor[link] * STU[link]))) * max_non_STI[link];
				linkMaxSTI = ((Xfactor[link] * STU[link] * max_non_STI[link] + maxFrameSize[link] + 42 * 8 * m_Tau) / (1.0 - (Xfactor[link] * STU[link])));
				maxSTI = maxSTI + linkMaxSTI;
			}
		}
		if (maxSTI > EthMsgList[m].max_STI) {
			printf("UNSCHEDULABLE\n");
			//printf("factor = %lf; EthMsgList[m].max_STI = %lld, maxSTI = %lld\n", factor, EthMsgList[m].max_STI, maxSTI);
			//while(1){}
			exit(EXIT_FAILURE);
		}
	}
	//if (m == 75) {
	//	printf("RESULT: factor = %lf; EthMsgList[m].max_STI = %lld, maxSTI = %lld\n", factor, EthMsgList[m].max_STI, maxSTI);
	//}
	//if (factor < 0) {
	//	printf("RESULT: factor = %lf\n", factor);
	//}
	return factor;
}

void Compute_ST_Reserved_Bandwidth() {
	time_type m, l, link;
	double factor;
	double minFactor = -1;
	time_type message;
	int done = 0;

	while (done == 0) {
		for (m = 0; m < NumberOfMSGs_Eth; m++) {
			if (EthMsgList[m].priority > ST && EthMsgList[m].priority < NRT) {
				factor = compute_X_factor(m, 4);
				if (minFactor == -1 || factor < minFactor) {
					minFactor = factor;
					message = m;
				}
			}
		}

		//printf("msgID = %lld\n", message);
		for (l = 0; l < EthMsgList[message].linkNbr; l++) {
			link = EthMsgList[message].link[l];
			if (Xfactor[link] == -1) {
				Xfactor[link] = minFactor;
			}
		}
		done = 1;
		if (!isinf(minFactor)) {
			for (l = 1; l <= NumberOfLinks; l++) {
				if (Xfactor[l] == -1) {
					done = 0;
				}
			}
		}
		else {
			for (l = 1; l <= NumberOfLinks; l++) {
				if (Xfactor[l] == -1) {
					Xfactor[l] = 0;
				}
			}
		}
		minFactor = -1;
	}
}


void Compute_AT() {
	time_type l;

	for (l = 1; l <= NumberOfLinks; l++) {
		//printf("link = %lld\n", l);
		//printf("Xfactor = %lf\n", Xfactor[l]);
		//printf("STU = %lf\n", STU[l]);
		//printf("max_non_STI = %lld\n", max_non_STI[l]);
		//Afactor[l] = ((Xfactor[l] * STU[l]) / (1.0 - (Xfactor[l] * STU[l]))) * max_non_STI[l];
		Afactor[l] = ((Xfactor[l] * STU[l] * max_non_STI[l] + maxFrameSize[l] + 42 * 8 * m_Tau) / (1.0 - (Xfactor[l] * STU[l])));
		Tfactor[l] = Afactor[l] + max_non_STI[l];
	}
}


//reset the response times in all links
//also check if we need fragmentation of messages
void initialize()
{
	time_type i, l;

	schedulableFlag = schedulable;

	m_Tau = 1000000000 / networkSpeed;

	for (l = 0; l < maxLink; l++) {
		STU[l] = 0.0;
		Xfactor[l] = -1.0;
		max_non_STI[l] = 0;
		maxFrameSize[l] = 0;
	}

	for (i = 0; i < NumberOfMSGs_Eth; i++) {
		EthMsgList[i].max_STI = 0;
		for (l = 0; l < maxLink; l++) {
			EthMsgList[i].non_STI[l] = 0;
		}
	}
}

void Print_resoult(char* exp_ID, int num_messages) {

	FILE* fp;
	char filename[100];

	//strcpy(filename, "C:\\Users\\dmu01\\Desktop\\test\\");
	strcpy(filename, ".\\Experiment");
	strcat(filename, exp_ID);
	strcat(filename, "\\");
	strcat(filename, "MaxST.txt");

	fp = fopen(filename, "a");

	for (int l = 1; l <= NumberOfLinks; l++) {
		
		//fprintf(fp, "link = %i; %f * %f = %f; %lli / %lli = %f;\n", l, Xfactor[l], STU[l], Xfactor[l] * STU[l], Afactor[l], Tfactor[l], (double)Afactor[l] / Tfactor[l]);
		fprintf(fp, "link = %i\n", l);
		fprintf(fp, "X = %lf\n", Xfactor[l]);
		fprintf(fp, "A = %lli\n", Afactor[l]);
		fprintf(fp, "T = %lli\n\n", Tfactor[l]);
		
	}
	fclose(fp);

	FILE* fpp;
	char filenamee[100];

	//strcpy(filename, "C:\\Users\\dmu01\\Desktop\\AVB_Analisys_test\\Experiment");
	strcpy(filenamee, ".\\Experiment");
	strcat(filenamee, exp_ID);
	strcat(filenamee, "\\");
	strcat(filenamee, "MaxSTCalc_time.txt");

	fpp = fopen(filenamee, "a");

	double elapsed = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
	fprintf(fpp, "%f", elapsed);

	fclose(fpp);
}


void main(int argc, char** argv)
{
	// Current input parameters is the experiment ID. This should change.
	EthMsgList = (EthrMsgType*)calloc(MaxEthernetMessage, sizeof(EthrMsgType));
	int num_messages;
	int exp_ID; // This variable too
	exp_ID = atoi(argv[1]);
	num_messages = addMessage_industry(argv[1]); // This function is adding the frame parameters from a file so this should change too.
	NumberOfMSGs_Eth = num_messages;
	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&start);
	initialize();
	extractTransTime();
	addIdleSlope_industry(); // This function assigns the bandwidth reserved per link and should be changed
	//addIdleSlope_ariel();
	cycleLink();
	//printf("1\n");
	Compute_max_STI();
	//printf("2\n");
	Compute_ST_Reserved_Bandwidth();
	//printf("3\n");
	Compute_AT();
	//printf("4\n");
	QueryPerformanceCounter(&end);

	Print_resoult(argv[1], num_messages); // This function is for exporting the results, so it is not necessary either.
	
	/*for (int m = 0; m < NumberOfMSGs_Eth; m++) {
		if (EthMsgList[m].priority > ST && EthMsgList[m].priority < NRT) {
			printf("\nmsgID = %d\nmax_STI = %lld\n", m, EthMsgList[m].max_STI);
			for (int l = 0; l < EthMsgList[m].linkNbr; l++) {
				time_type link = EthMsgList[m].link[l];
				printf("A[%lld] = %lld\n", link, Afactor[link]);
			}
		}
	}*/
	//while(1){ }
}
