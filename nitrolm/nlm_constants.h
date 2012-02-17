/*
 * NLM_CONSTANTS.H
 * Constants imported from NLMConstants.java
 *
 * Copyright 2010 Simplified Logic, Inc.  All Rights Reserved.
 * Author: Andrew Westberg
 */

#ifndef __NLM_CONSTANTS_H__
#define __NLM_CONSTANTS_H__

#include "nlm_errors.h"
#include "common_defs.h"

// versioning
#define NITROLICENSE_LICENSEVERSION 57
#define NLV_LAST_BREAK              56
#define NLV_ENC_VARS                57

// TODO: make separate request and response versions?
#define NITROLICENSE_HTTPVERSION 34 // http protocol version (client to server)
// indicates that this version is incompatible with any prior version
#define NLHV_LAST_BREAK 4
// version when market_source was added to license requests
#define NLHV_DEMO_MKTSRC 5
// version when multiple-product support was added to requests and responses
#define NLHV_MULTI_PRODUCT 6
#define NLHV_USAGE_CTR 6
// version when extra payload was added to return messages
#define NLHV_EXTRA_RETURN 7
// version when separate return version NITROLICENSE_HTTPVERSION_RETURN was added
#define NLHV_RETURN_VER 7
// version when "No more licenses" is _not_ returned when company never had licenses
#define NLHV_CO_LIC_CHECK 7
// version when extra data was allowed on the New User function
#define NLHV_EXTRA_REG_DATA 8
// version when check-confirmed flag was added to check-user command
#define NLHV_CHECK_USER_CONFIRM 9
// version when client got ability to send registration confirmations
#define NLHV_CLIENT_CONFIRM 9
// version when "No checkouts allowed" message was added
#define NLHV_NO_CHKOUT_ERROR 10
// version when get-vars flag was added to check-user command
#define NLHV_CHECK_USER_GETVARS 11
// version when some new error codes were added (Sep 2007)
#define NLHV_NEW_ERRORS_1 12
// version when corpid was added to new-user params
#define NLHV_NEW_USER_CORPID 12
// version when arrays were added to map serialization
#define NLHV_MAP_HAS_ARRAYS 12
// version when product descriptions are sent down with licenses
#define NLHV_SEND_DESC 12
// version when multiple encryption levels were added
#define NLHV_ENC_VARS 20
// version when multiple encryption levels were added
#define NLHV_MULTIKEY 20
// version when email was added to getproducts call
#define NLHV_GETPROD_USER 21
// version when license queueing was added
#define NLHV_QUEUEING 22
//version when machine/user banning was added
#define NLHV_BANNING 23
// version when additional encryption was added to https requests
#define NLHV_HTTPS_ENCRYPT 24
// version when batch var logging was added
#define NLHV_SEND_BATCH 25
// version after which manual license data is signed
#define NLHV_MANUAL_SIG 25
// version when some new error codes were added (Dec 2008)
#define NLHV_NEW_ERRORS_2 26
// version when client type was added to requests
#define NLHV_SEND_CLIENT_TYPE 27
// version when registration source was added to registration
#define NLHV_REG_SOURCE 27
// version when max demos check was added to get license
#define NLHV_MAX_DEMOS 28
// version when encoding type (base64/binary) was added to requests
#define NLHV_ENCODING_TYPE 29
// version when demo approval was added
#define NLHV_DEMO_APPROVAL 30
// version when confirmation type parameter was added to registration
#define NLHV_REG_CONF_TYPE 31
// version when the extend-product function was added
#define NLHV_EXTEND_PROD_FUNC 32
// version when child licenses / product bundles were added
#define NLHV_BUNDLES 33
// version when the return from REQUEST_KEY becomes encrypted
#define NLHV_ENCRYPT_GETKEY 33
// version when you're allowed to force the immediate release of a checkout license
#define NLHV_FORCE_RELEASE 34


#define NITROLICENSE_HTTPVERSION_RETURN 1 // http protocol version (server to client)

// requests
#define REQUEST_GETLICENSE			1
#define REQUEST_RENEWLICENSE		2
#define REQUEST_RELEASELICENSE		3
#define REQUEST_NEWUSER				4
#define REQUEST_VERCHECK			5
#define REQUEST_CHKUSER				6
#define REQUEST_VERIFYAPP			7
#define REQUEST_SUPPORT				8
#define REQUEST_KEY					9
#define REQUEST_MESSAGES			10
#define REQUEST_SETEXECCTR			11
#define REQUEST_SETUSERVAR			12
#define REQUEST_GETUSERVAR			13
#define REQUEST_GETMANUAL			14
#define REQUEST_GETUSERINFO			15
#define REQUEST_GETPRODUCTS			16
#define REQUEST_PURGEUSER			17
#define REQUEST_SETUSERFILE			18
#define REQUEST_LOGVARS				19
#define REQUEST_GETAPPLOGIN			20
#define REQUEST_SESSIONDATA			21
#define REQUEST_GETLICENSE_APPID	22
#define REQUEST_GETLICENSE_DEFAULT	23
#define REQUEST_CHANGE_PASSWORD		24
#define REQUEST_SENDBATCH			25
#define REQUEST_RESET_PASSWORD		26
#define REQUEST_REFRESHLICENSE		27
#define REQUEST_PRODUCT_KEY_PRIVATE	28
#define REQUEST_EXTEND_PRODUCT		29
#define REQUEST_CONNTEST			99

#define REQUEST_CONFIRM				990
#define REQUEST_SURVEY				991

#define DEMO_INUSE          'U'
#define DEMO_RENEW          'R'
#define DEMO_APPROVED       'A'
#define DEMO_DISAPPROVED    'D'

#define CONFIRM_NEW_USER    'N'
#define CONFIRM_DEMO_RENEW  'D'
#define CONFIRM_PASSWORD    'P'
#define CONFIRM_NEW_POOL    'O'

#define CONFIRM_APPROVE     'a'
#define CONFIRM_DENY        'd'

#define EXEC_SPAWN          'S'
#define EXEC_WAIT           'W'

#define SOURCE_LMCLIENT     "lc"
#define SOURCE_NITROADMIN   "na"

#define BAIL_PARAM_SEP       '|' // pipe sign
#define BAIL_PARAM_SEP_SPLIT "\\x7c" // pipe sign
#define BAIL_NAMVAL_SEP      '='

#define SUPPORT_SALES       "sales"
#define SUPPORT_TECH        "technical"
#define SUPPORT_ENHANCE     "enhancements"

#define QUEUE_AUTO          'A'
#define QUEUE_REQUEST       'R'

// special products
#define PRODUCT_NEWUSER     "new_user"
#define PRODUCT_LOCALDEV    "loc_devel"
#define PRODUCT_REMOTEDEV   "rem_devel"
#define PRODUCT_REMOTEAPI   "gj8209Hgu097yGa5f78"
#define PRODUCT_POOL        "pool"
#define PRODUCT_GETKEY      "getkey"
#define PRODUCT_GETMSGS     "getmsgs"
#define PRODUCT_NOPRODUCT   "noproduct"
#define PRODUCT_JAVAENCRYPTOR "BtXDiTMEIrTvMSsq9Lr0"

// special values
#define VAR_MAX_EXEC        "MAX_EXEC"
#define VAR_WARN_EXEC       "WARN_EXEC"
#define VAR_GUID            "GUID"
#define VAR_USERNAME        "NAME"
#define VAR_EMAIL           "EMAIL"
#define VAR_COMPANY_NAME    "COMPANY_NAME"
#define VAR_LASTCORP        "LASTCORP"
#define VAR_APPLINK         "APPLINK"
#define VAR_APPID           "APPID"
#define VAR_CUPID           "WH_CUPID"
#define VAR_FNAME           "WH_FNAME"
#define VAR_LNAME           "WH_LNAME"
#define VAR_TIMEOUT         "WH_TIMEOUT"
#define VAR_SERIAL          "USER_SERIAL"
#define VAR_AUTORENEW       "AUTORENEW"
#define VAR_AUTOREFRESH		"AUTOREFRESH"
#define VAR_RENEW_DAYS      "RENEW_DAYS"
#define VAR_LKX_KEYS        "LKX_KEYS"

#define VAR_LIB_PREFIX		"LKX_"

// market_source prefixes
#define RESELLER_PREFIX     "RES-"
#define LICENSEE_PREFIX     "LIC-"

#define MAX_UPLOAD_SIZE		4194304
#define MAX_LOGQUEUE_SIZE   1048576

#define MAX_BUNDLE_SIZE		255 // because bundle ID is one byte

#define CLIENT_TYPE_JAVA    'J'
#define CLIENT_TYPE_C       'C'
#define CLIENT_TYPE_FLEX    'F'
#define CLIENT_TYPE_WEBSITE 'W'

#define CONFIRM_MAIL_BOTH		0
#define CONFIRM_MAIL_LINKONLY	1
#define CONFIRM_MAIL_CODEONLY	2
#define CONFIRM_MAIL_AUTO		3763

#define CLIENT_ENCODING_BASE64 '6'
#define CLIENT_ENCODING_BINARY 'D'

#define ENCODE_MESSAGE 0 //don't encode.  just send binary

// license types
#define LOCK_DEMO           'D'
#define LOCK_FLOATING       'F'
#define LOCK_FIXED          'L'
#define LOCK_QUEUED         'Q'

// variable types
#define CUSTOM_INT          'i'
#define CUSTOM_LONG         'l'
#define CUSTOM_STRING       's'
#define CUSTOM_BOOL         'b'
#define CUSTOM_CHAR         'c'
#define CUSTOM_DOUBLE       'd'
#define CUSTOM_MAP          'm'
#define CUSTOM_BINARY       'y'
#define CUSTOM_ARRAY        'a'
#define CUSTOM_KEYVAL		'k' //special list type
#define CUSTOM_VOID			'v' //special list type

const char *responseToString(int response);
BOOL isReservedProduct(const char *product);
BOOL isReservedVariable(const char *varname);
BOOL isInitialVariable(const char *varname);

#endif //__NLM_CONSTANTS_H__
