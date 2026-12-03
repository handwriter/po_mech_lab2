#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
#include "DriveLib.h"
#ifdef __cplusplus
	};
#endif
void DoorStateMachine(struct DoorStateMachine* inst)
{
	
	BOOL e1 = (inst->sw1 != inst->sw1_old);
	BOOL e2 = (inst->sw2 != inst->sw2_old);
	BOOL e3 = (inst->sw3 != inst->sw3_old);
	BOOL e4 = (inst->sw4 != inst->sw4_old);

	inst->sw1_old = inst->sw1;
	inst->sw2_old = inst->sw2;
	inst->sw3_old = inst->sw3;
	inst->sw4_old = inst->sw4;

	switch (inst->state)
	{
		case ST_INIT:
			inst->speed = 0;
			inst->state = ST_UNKNOWN;
			break;

		case ST_UNKNOWN:
			if (e1 && inst->direction == 0){
				inst->state = ST_OPEN;
			} else if (e4 && inst->direction == 1){
				inst->state = ST_CLOSE;
			} else {
				inst->speed = (inst->direction == 0) ? -50:50; 
			}
			break;
		case ST_OPEN:
			inst->speed = 0;
			if (inst->direction == 1){
				inst->state = ST_ACC_POS;
			}
			break;

		case ST_ACC_POS:
			if (inst->direction == 0){
				inst->state = ST_DEC_NEG;
			} else if (e2){
				inst->state = ST_POS;
			} else {
				inst->speed = 100;
			}
			break;

		case ST_POS:
			if (inst->direction == 0){
				inst->state = ST_NEG;
			} else if (e3){
				inst->state = ST_DEC_POS;
			} else {
				inst->speed = 200;
			}
			break;

		case ST_DEC_POS:
			if (inst->direction == 0){
				inst->state = ST_ACC_NEG;
			} else if (e4){
				inst->state = ST_CLOSE;
			} else {
				inst->speed = 100;
			}
			break;

		case ST_CLOSE:
			inst->speed = 0;
			if (inst->direction == 0){
				inst->state = ST_ACC_NEG;
			}
			break;

		case ST_ACC_NEG:
			if (inst->direction == 1){
				inst->state = ST_DEC_POS;
			} else if (e3){
				inst->state = ST_NEG;
			} else {
				inst->speed = -100;
			}
			break;

		case ST_NEG:
			if (inst->direction == 1){
				inst->state = ST_POS;
			} else if (e2){
				inst->state = ST_DEC_NEG;
			} else {
				inst->speed = -200;
			}
			break;

		case ST_DEC_NEG:
			if (inst->direction == 1){
				inst->state = ST_ACC_POS;
			} else if (e1){
				inst->state = ST_OPEN;
			} else {
				inst->speed = -100;
			}
			break;

		default:
			inst->speed = 0;
			inst->state = ST_UNKNOWN;
			break;
	}
}