/*
 * COMMON_DEFS.H
 * Common types and definitions
 *
 * Copyright 2010 Simplified Logic, Inc.  All Rights Reserved.
 * Author: Andrew Westberg
 */


//common types
#ifdef _WIN32
/* Define NULL pointer value */
#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif
#endif

#ifdef __GNUC__
#define _stricmp    strcasecmp
#define _strnicmp   strncasecmp
#endif

typedef unsigned char		BYTE;
#ifdef _WIN32
typedef __int64				JLONG;
#define strtok_r(s,d,p) strtok_s(s,d,p)
#elif defined(__GNUC__)
typedef long long			JLONG;
#endif
typedef void*				LPVOID;
typedef unsigned long		DWORD;

typedef int BOOL;
#define TRUE 1
#define FALSE 0

#define SIZE_INC    20
#define MAX_MAC     20

#define ROLLBACK_MARGIN     (5L*60L*1000L) // 5 minutes
#define PAUSE       (15L*60L*1000L) // 15 minutes

#define NUM_KEYS    10

#define MAX_BATCH 50
#define LOCK_TIMEOUT_LONG 120000 // 2 min
#define LOCK_TIMEOUT_SHORT 30000 // 30 sec
#define LOCK_ACQUIRE_TIMEOUT 20000 // 20 seconds to acquire a queue lock

#define QUEUEALLVARS TRUE

#define LV_DISABLED   "disabled"
#define LV_LICVERSION "licversion"
#define LV_LICENSEID  "licenseid"
#define LV_COMPANYID  "companyid"
#define LV_MACHINEID  "machineid"
#define LV_PAIDTO     "paidto"
#define LV_PRODUCT    "product"
#define LV_LOCKTYPE   "locktype"
#define LV_EXPIRES    "expires"
#define LV_DAYSLEFT   "daysleft"
#define LV_HOURSLEFT  "hoursleft"
#define LV_CUSTOM     "custom_vals"

#define ROOT_KEY        "Software/JavaSoft/Prefs/com/simplifiedlogic/nitrolicense"
#define VAL_ALPHA2      "/A/L/P/H/A2"
#define VAL_ALPHA3      "/A/L/P/H/A3"
#define VAL_ALPHA6      "/A/L/P/H/A6"
#define VAL_ALPHA7		"/A/L/P/H/A7"
#define VAL_ALPHA10		"/A/L/P/H/A10"
#define VAL_CHUNKY      "/C/H/U/N/K/Y"
#define VAL_CHUNK1      "/C/H/U/N/K1"
#define VAL_CHUNK2      "/C/H/U/N/K2"
#define VAL_CHUNK3      "/C/H/U/N/K3"
#define VAL_CHUNK4      "/C/H/U/N/K4"
#define VAL_CHUNK5      "/C/H/U/N/K5"
#define VAL_CHUNK6      "/C/H/U/N/K6"
#define VAL_CHUNK7      "/C/H/U/N/K7"
#define VAL_CHUNK8      "/C/H/U/N/K8"
#define VAL_PROXY1      "12"
#define VAL_PROXY2      "13"
#define VAL_PROXY3      "14"
#define VAL_PROXY4      "15"
#define VAL_MESSAGES    "messages"
#define VAL_PARENTS		"narration"
#define VAL_CHILDREN	"atherton"
#define VAL_ALPHA9		"vegas_baby"
#define VAL_QUEUE		"smashing"
#define VAL_DBLOCATION	"urinal_midget"

#define MAX_VALUE_LENGTH    8192
