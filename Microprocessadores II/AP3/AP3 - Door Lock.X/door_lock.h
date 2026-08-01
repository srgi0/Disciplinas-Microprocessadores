#ifndef DOOR_LOCK_H
#define	DOOR_LOCK_H

#include <xc.h> // include processor files - each processor file is guarded.  


const char password[] = "88318627";
volatile char attempt[] = "00000000";
volatile unsigned char key_count = 0;


void Correct_Password (void);
void Wrong_Password (void);
void Waiting_Attempt (void);





#endif	/* DOOR_LOCK_H */

