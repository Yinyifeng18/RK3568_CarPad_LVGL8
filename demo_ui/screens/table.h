#ifndef _TABLE_H
#define _TABLE_H

#include <stdio.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 50

typedef struct table
{
    char imgname[MAX_NAME_LENGTH];
    struct table *prve;
    struct table *next;
}CT, *CTP;

CTP Head_Init(void);

bool Add_Node(CTP head, const char *imgname);

bool Print_Table(CTP head);


#endif
