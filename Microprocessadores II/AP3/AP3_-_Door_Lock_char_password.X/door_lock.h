#ifndef DOOR_LOCK_H
#define	DOOR_LOCK_H

#include <xc.h> // include processor files - each processor file is guarded.  


const char password[] = "8";
volatile char attempt[] = "0";


void Correct_Password (void);
void Wrong_Password (void);
void Waiting_Attempt (void);





#endif	/* DOOR_LOCK_H */

