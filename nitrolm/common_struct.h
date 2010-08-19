/*
 * COMMON_STRUCT.H
 * Common structure declarations
 *
 * Copyright 2010 Simplified Logic, Inc.  All Rights Reserved.
 * Author: Andrew Westberg
 */

#ifndef __COMMON_STRUCT_H_
#define __COMMON_STRUCT_H_

#include <stdlib.h>

#include "MyDict.h"
#include "common_defs.h"
#include "macs.h"

//common structs
typedef struct WriteThis
{
    BYTE *readptr;
    int sizeleft;
} WRITESTR, *LPWRITESTR;

typedef struct ProxyStr
{
    char host[260];
    int port;
    char user[100];
    char password[100];
    char nonProxyHosts[512];
} PROXYSTR, *LPPROXYSTR;

typedef struct LicenseStr
{
public:
    LicenseStr()
    {
        product = NULL;
        addresses = NULL;
        custom_vals = NULL;
        extern_vals = NULL;
        version = 0;
        licenseid = 0;
        companyid = 0;
        machineid = 0;
        locktype = 0;
        expires = 0;
        paidto = 0;
        last_used = 0;
        disabled = TRUE;
        daysleft = 0;
        hoursleft = 0;
    }

    ~LicenseStr()
    {
        if (product)
        {
            free(product);
            product = NULL;
        }
        if (custom_vals)
        {
            delete custom_vals;
            custom_vals = NULL;
        }
        if (extern_vals)
        {
            delete extern_vals;
            extern_vals = NULL;
        }
        if (addresses)
        {
            freeMac(addresses);
            addresses = NULL;
        }
    }

    int version;
    int licenseid;
    int companyid;
    int machineid;
    char locktype;
    char *product;
    LPMACSTR addresses;
    JLONG expires;
    JLONG paidto;
    MyDict *custom_vals;
    JLONG last_used;
    BOOL disabled;
    int daysleft;
    int hoursleft;
    MyList *extern_vals;
} LICSTR, *LPLICSTR;

typedef struct ProductValues
{
    char product[200];
    JLONG leasedUntil;
    BOOL floatingLicense;
    char licenseType;
    char newAppVersion[31];
    char newJarVersion[31];
    char clientAppVersion[31];
    char clientJarVersion[31];
    JLONG lastVersionTime;
    char maxExec[10];
    char warnExec[10];
    BOOL disabled;
    JLONG lastUsedDate;
    BOOL autoRenew;
    int renewDays;
    struct ProductValues *next;
} PVALS, *LPPVALS;

#endif
