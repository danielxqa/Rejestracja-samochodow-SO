#ifndef IPC_H
#define IPC_H

#include "common.h"

int utworz_pamiec(void);
StanUrzedu *dolacz_pamiec(int id);
int odlacz_pamiec(StanUrzedu *stan);
int usun_pamiec(int id);

#endif
