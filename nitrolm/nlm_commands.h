#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

/*
 * NLM_COMMANDS.H
 * Function prototypes for NITROLM DLL exported functions.
 *
 * Copyright 2007-2008 Simplified Logic, Inc.  All Rights Reserved.
 * $Id: nlm_commands.h 8597 2009-08-14 15:12:29Z westbam $
 */
#if defined(__BORLANDC__)
#define EXTFUNC     _stdcall
#define EXPFUNC
#elif defined(__GNUC__)
#define EXTFUNC
#ifdef __cplusplus
#define EXPFUNC	    extern "C"
#else
#define EXPFUNC
#endif
#else
#define EXTFUNC __stdcall

#ifdef NITROLM_DLL_EXPORTS
#ifdef __cplusplus
#define EXPFUNC     extern "C"
#else
#define EXPFUNC 
#endif
#else
#define EXPFUNC     extern "C" __declspec(dllimport)
#endif

#endif // __BORLANDC__

#ifndef __NLM_COMMANDS_H__
#define __NLM_COMMANDS_H__

struct LicenseData {
#if defined(__BORLANDC__) || defined(__GNUC__)
    long expires;			// contains time in seconds elapsed since Jan. 1, 1970
    long expires_msec;		// contains millisecond portion of time
#else
    __int32 expires;		// contains time in seconds elapsed since Jan. 1, 1970
    __int32 expires_msec;	// contains millisecond portion of time
#endif
    int daysleft;
    int hoursleft;
    char locktype;
};

typedef struct namevalue {
    char *name;
    char *value;
} NAMEVALUE, *LPNAMEVALUE;

typedef struct namevalueList {
    // number of entries in the list
    int size;

    // array of NAMEVALUE objects
    LPNAMEVALUE data;

} NAMEVALUELIST, *LPNAMEVALUELIST;

typedef struct listList {
    // number of entries in the list
    int size;

    // array of NAMEVALUE objects
    LPNAMEVALUELIST *list;

} LISTLIST, *LPLISTLIST;

typedef struct product {
    char productCode[256];
    char description[256];
} PRODUCT, *LPPRODUCT;

typedef struct message {
	char *subject;
	char *msg;
} MESSAGE, *LPMESSAGE;

typedef struct messageList {
	//number of entries in the message list
	int size;

	//array of MESSAGE objects
	LPMESSAGE list;
} MESSAGELIST, *LPMESSAGELIST;

typedef struct decryptionKey {
	//size of the key
	int size;

	//the decryption key
	LPVOID key;
} DECRYPTIONKEY, *LPDECRYPTIONKEY;

/*
 * getErrorText(int error)
 * Returns the error message that corresponds to a given return code.  Most
 * of the other commands will return a status code (defined in nlm_errors.h);
 * use this function to get a standard error message for that code that can
 * be displayed to the user.
 *
 * Arguments:
 *      int error -- the error code
 *
 * Returns:
 *      An error string
 */
EXPFUNC const char * EXTFUNC getErrorText(int error);

/*
 * validate(char *product, char *version)
 * Checks whether the user has a valid license for a product.
 *
 * Arguments:
 *      char *product -- the product code to validate
 *      char *version -- the minimum version of the product (Optional)
 *                       To skip version validation, pass an empty string.
 *
 * Returns:
 *      RESPONSE_OK if the license is valid.  Returns some other
 *      error code if the license is invalid or an error occurs.
 */
EXPFUNC int EXTFUNC validate(const char *product, const char *version);

/*
 * checkUser(char *email, int checkConfirmed)
 * Checks to see whether a user has been registered.
 *
 * Arguments:
 *      char *email -- the user's email address
 *      int checkConfirmed -- a flag that indicates whether to check that
 *                            the user has confirmed his registration.
 *
 * Returns:
 *      If checkConfirmed=0, returns RESPONSE_OK if user has registered,
 *      or RESPONSE_UNKNOWN_USER if user has not.  If checkConfirmed is
 *      non-zero, returns RESPONSE_OK if user has registered *and* confirmed,
 *      the registration, or RESPONSE_UNKNOWN_USER if user has not.
 *      If an error has occurred, returns some other error code.
 */
EXPFUNC int EXTFUNC checkUser(const char *email, int checkConfirmed);

/*
 * checkUserGetValues(char *email, int checkConfirmed, LPNAMEVALUELIST *outputValues)
 * Checks to see whether a user has been registered.  If the user exists, any
 * non-product-related user variables are returned.
 *
 * Arguments:
 *      char *email -- the user's email address
 *      int checkConfirmed -- a flag that indicates whether to check that
 *                            the user has confirmed his registration.
 *      LPNAMEVALUELIST *outputValues
 *                  -- a pointer which will receive a NAMEVALUELIST object
 *                     that contains the user's values.  If this is NULL
 *                     then no user values will be returned.
 *
 * NOTE: The application should call freeUserValues() on the returned
 * data when it is no longer needed.
 *
 * Returns:
 *      If checkConfirmed=0, returns RESPONSE_OK if user has registered,
 *      or RESPONSE_UNKNOWN_USER if user has not.  If checkConfirmed is
 *      non-zero, returns RESPONSE_OK if user has registered *and* confirmed,
 *      the registration, or RESPONSE_UNKNOWN_USER if user has not.
 *      If an error has occurred, returns some other error code.
 */
EXPFUNC int EXTFUNC checkUserGetValues(const char *email, BOOL checkConfirmed, LPNAMEVALUELIST *outputValues);

/*
 * freeCustomValues(LPNAMEVALUELIST values)
 * Frees a user-values object that was allocated by getCustomValues().
 *
 * Arguments:
 *      LPNAMEVALUELIST values -- the object to free
 *
 * Returns:
 *      NULL (for consistency with free()).
 */
EXPFUNC LPNAMEVALUELIST EXTFUNC freeCustomValues (LPNAMEVALUELIST values);

/*
 * freeUserValues(LPNAMEVALUELIST values)
 * Frees a user-values object that was allocated by checkUserGetVariables().
 *
 * Arguments:
 *      LPNAMEVALUELIST values -- the object to free
 *
 * Returns:
 *      NULL (for consistency with free()).
 */
EXPFUNC LPNAMEVALUELIST EXTFUNC freeUserValues(LPNAMEVALUELIST values);

/*
 * checkUsageCounter(char *product)
 * Validates the usage counter on the current license for a product.  The
 * "usage counter" is a counter which is updated by the client application
 * and indicates how many times this product has been used since the license
 * was acquired.
 *
 * This function checks two License Variables that may have been defined on the
 * server for this license.  The variable MAX_EXEC contains the maximum number
 * of times the usage counter can be incremented before the license will stop
 * working.  The variable WARN_EXEC contains the maximum number of times the usage
 * counter can be incremented before the user receives a warning (which must be
 * provided by the client application).  These variables are optional; if one
 * of them is not defined, that limit is not checked.
 *
 * Arguments:
 *      char *product -- the product code
 *
 * Returns:
 *      RESPONSE_EXCEEDED_WARN_EXEC if the counter has passed the WARN_EXEC
 *      limit; RESPONSE_EXCEEDED_MAX_EXEC if the counter has passed the MAX_EXEC
 *      limit; RESPONSE_OK if the counter has not passed either.
 *      If an error has occurred, returns some other error code.
 */
EXPFUNC int EXTFUNC checkUsageCounter(const char *product);

/*
 * incUsageCounter(char *product)
 * Increments the usage counter for a product.
 *
 * Arguments:
 *      char *product -- the product code
 *
 * Returns:
 *      RESPONSE_OK if the increment succeeded.  Returns some other
 *      error code if the license is invalid or an error occurs.
 */
EXPFUNC int EXTFUNC incUsageCounter(const char *product);

/*
 * readUsageCounter(char *product)
 * Reads the usage counter for a product.
 *
 * Arguments:
 *      char *product -- the product code
 *
 * Returns:
 *      the current value of the usage counter.  -1 if not set for this product.
 */
EXPFUNC int EXTFUNC readUsageCounter(const char *product);

/*
 * releaseLicense(char *product)
 * Releases the current license for a product.  Will only work if the license
 * is a Floating license, not if it's a demo or checked-out license.
 *
 * If you want to automatically release floating licenses when your application
 * exists, then your app must call this function or releaseLicenseWithAutoRenew()
 * before exiting.
 *
 * Arguments:
 *      char *product -- the product code
 *		char *version -- the application version
 *		BOOL serveronly -- only release on the server-side
 *      BOOL forceImmediate -- immediately release a checkout license instead of scheduling for midnight UTC
 *
 * Returns:
 *      RESPONSE_RELEASED if the release was successful.  Returns some other
 *      error code if an error occurs.
 */
EXPFUNC int EXTFUNC releaseLicense(const char *product, const char *version, BOOL serveronly);

/*
 * releaseLicenseWithAutoRenew(char *product)
 * Releases the current license for a product.  Will only work if the license
 * is a Floating license, not if it's a demo or checked-out license.
 *
 * If this function is used, the next time that validate() is called the license
 * will automatically be reacquired/renewed.
 *
 * If you want to automatically release floating licenses when your application
 * exists, then your app must call this function or releaseLicense()
 * before exiting.
 *
 * Arguments:
 *      char *product -- the product code
 *
 * Returns:
 *      RESPONSE_RELEASED if the release was successful.  Returns some other
 *      error code if an error occurs.
 */
EXPFUNC int EXTFUNC releaseLicenseWithAutoRenew(const char *product);

/*
 * getLicenseVariable(char *product, char *varname)
 * Get a variable associated with a product.
 *
 * Variables can be either "admin variables" which are set on the server
 * and cannot be changed by the application, or "user variables" which can
 * be set by the application and are saved on the server.  Variables are
 * associated with a product, not a specific license, and are retained from
 * one license to the next for the same user.
 *
 * There must already be a license on the machine in order to access variables.
 *
 * NOTE: The application should call freeBuffer() on the returned string when
 * it is no longer needed.
 *
 * Arguments:
 *      char *product -- the product code
 *      char *varname -- the name of the variable to get
 *
 * Returns:
 *      A string containing the variable value, or NULL if the variable was not found.
 */
EXPFUNC char * EXTFUNC getLicenseVariable(const char *product, const char *varname);

/*
 * getUserVariable(char *product, char *varname)
 * Get a variable associated with a user.
 *
 * Arguments:
 *      char *product -- the product code
 *      char *varname -- the name of the variable to get
 *		LPNAMEVALUELIST *outVals - output name/value pair.  NULL if variable doesn't exist or an error occurred
 *
 */
EXPFUNC int EXTFUNC getUserVariable(const char *product, const char *varname, LPNAMEVALUELIST *outVals);

/*
 * setUserValue(char *product, char *varname, char *value)
 * Set a variable associated with a product and user.
 *
 * There must already be a license on the machine in order to set a variable.
 * The variable must have been defined already as as a user variable on the server.
 *
 * Arguments:
 *      char *product -- the product code
 *      char *varname -- the name of the variable to set
 *      char *value -- the value for the variable
 *		BOOL logOnly -- write-only variable
 *
 * Returns:
 *      RESPONSE_OK if the variable was set.  RESPONSE_VAR_INVALID if the variable
 *      was not pre-defined on the server.  RESPONSE_VAR_READONLY if the variable
 *      was defined as an admin variable.  Returns some other error code if the
 *      variable is invalid or an error occurs.
 */
EXPFUNC int EXTFUNC setUserValue(const char *product, const char *varname, const char *value, BOOL logOnly);
EXPFUNC int EXTFUNC setUserVar(const char *product, const char *varname, const char *value, BOOL logOnly);

/*
 * freeBuffer(char *buf)
 * Frees a character buffer that was allocated by the DLL functions.
 *
 * Arguments:
 *      char *buf -- the buffer to free
 *
 * Returns:
 *      NULL (for consistency with free()).
 */
EXPFUNC char * EXTFUNC freeBuffer(char *buf);

/*
 * getLicenseInfo(char *product)
 * Retrieves various information about the user's current license for a product.
 *
 * Arguments:
 *      char *product -- the product code
 *
 * Returns:
 *      A pointer to an object containing the data, or NULL if the user
 *      does not have a license for that product.
 */
EXPFUNC struct LicenseData* EXTFUNC getLicenseInfo(const char *product);

/*
 * freeLicenseInfo(struct LicenseData *data)
 * Frees a license-data object that was allocated by getLicenseInfo().
 *
 * Arguments:
 *      struct LicenseData *data -- the object to free
 *
 * Returns:
 *      NULL (for consistency with free()).
 */
EXPFUNC struct LicenseData * EXTFUNC freeLicenseInfo(struct LicenseData *data);

/*
 * logVariables(char *product, char *report, char *varnames[], int varcount)
 * Logs notification that a group of variables have changed.
 *
 * There must already be a license on the machine in order to log variables.
 *
 * Arguments:
 *      char *product -- the product code
 *      char *report -- the predefined group / report name for the combination of
 *              variables.  If the report name does not exist, it will be created.
 *      char *varnames[] -- an array of variable names to include in the report.
 *              If this is null, then it will use the list of variables predefined
 *              for the report (if the report does not exist, an error will occur).
 *              If this list does not match the report's predefined list, an error
 *              will be returned.
 *      int varcount -- the number of entries in the varnames array.
 *
 * Returns:
 *      RESPONSE_OK if the variables were logged successfully; RESPONSE_NO_VARLIST
 *      if the variable list is missing and it is required; RESPONSE_VARS_MISMATCH
 *      if the variable list doesn't match that predefined for the report;
 *      Returns some other error code if the variable is invalid or an error occurs.
 */
EXPFUNC int EXTFUNC logVariables(const char *product, const char *report, const char *varnames[], int varcount);

/*
 * getExternalValues(char *product)
 * Retrieves external values (from sub-pools) associated with the user's
 * current license for a product.
 *
 * Arguments:
 *      char *product -- the product code
 *
 * NOTE: The application should call freeExternalValues() on the returned
 * data when it is no longer needed.
 *
 * Returns:
 *      A pointer to an object containing the data, or NULL if the user
 *      does not have a license for that product.
 */
EXPFUNC int EXTFUNC getExternalValues(const char *product, LPLISTLIST *externValues);

/*
 * freeExternalValues(LPLISTLIST list)
 * Frees an external-data object that was allocated by getExternalValues().
 *
 * Arguments:
 *      LPLISTLIST list -- the object to free
 *
 * Returns:
 *      NULL (for consistency with free()).
 */
EXPFUNC LPLISTLIST EXTFUNC freeExternalValues(LPLISTLIST list);

/*
 * listLocalLicenses(int *list_length)
 * Retrieves a list of products that the user currently has licensed.  If the user
 * releases a licenses for a product, that product will no longer appear on the list.
 *
 * Arguments:
 *      int *list_length -- a pointer to an int variable which will receive the
 *          number of items in the list.
 *
 * NOTE: The application should call free() on the returned data when it is no longer
 * needed.
 *
 * Returns:
 *      An array of PRODUCT structures, which contain a productCode and a description.
 */
EXPFUNC LPPRODUCT EXTFUNC listLocalLicenses(int *list_length);
EXPFUNC LPPRODUCT EXTFUNC getLicensedProducts(int *list_length);


/*
 * renewLicense(char *product, char *version, int days)
 * Renews a license for the specified number of days. 0 renews a floating license
 *
 * Arguments:
 *      char *product - the application product
 *		char *version - the product version
 *		int days - number of days to renew for
 *
 * Returns:
 *      A result code
 */
EXPFUNC int EXTFUNC renewLicense(const char *product, const char *version, int days);

/*
 * This method will refresh the user's current license.  A refresh is like a renew, except that it does not extend the valid period of the license.
 * It can be used to acquire the most current license information from the server, such as updated license variables or administrator-updated
 * expiration dates.
 *
 * Arguments:
 *		char *product - the application product
 *		char *version - the product version
 */
EXPFUNC int EXTFUNC refreshLicense(const char *product, const char *version);

/*
 * setProxy(char *host, int port, char *user, char *pwd)
 * sets up an http proxy
 *
 * Arguments:
 *      char *host - proxy hostname
 *		int port - proxy port
 *		char *user - proxy username
 *		char *pwd - proxy password
 *
 * Returns:
 *      void
 */
EXPFUNC void EXTFUNC setProxy(const char *host, int port, const char *user, const char *pwd);
EXPFUNC void EXTFUNC clearProxy();
EXPFUNC void EXTFUNC enableProxy(BOOL enable);
EXPFUNC void EXTFUNC setNonProxyHosts(const char *nonProxyHosts);

/*
 * getMessages(char *email, char *version, int days, LPMESSAGELIST outMsgs)
 * retrieves user message from the Nitro-LM server
 *
 * Arguments:
 *      char *email - user to retrieve messages for
 *		char *version - NULL, "", or "0" will skip version checking
 *		int days - number of days back to look
 *		LPMESSAGELIST *outMsgs - array of messages
 *
 * Returns:
 *      LPMESSAGELIST - messages and response code from the server
 */
EXPFUNC int EXTFUNC getMessages(const char *email, const char *version, int days, LPMESSAGELIST *outMsgs);

/*
 * getMessagesForLicense(const char *product, const char *version, int days, LPMESSAGELIST outMsgs)
 * retrieves user message from the Nitro-LM server
 *
 * Arguments:
 *      char *product - retrieve the user from this product license and look up their messages
 *		char *version - NULL, "", or "0" will skip version checking
 *		int days - number of days back to look
 *		LPMESSAGELIST *outMsgs - array of messages
 *
 * Returns:
 *      LPMESSAGELIST - messages and response code from the server
 */
EXPFUNC int EXTFUNC getMessagesForLicense(const char *product, const char *version, int days, LPMESSAGELIST *outMsgs);

/*
 * freeMessages(LPMESSAGELIST list)
 * Frees an message list object that was allocated by getMessages().
 *
 * Arguments:
 *      LPMESSAGELIST list -- the object to free
 *
 * Returns:
 *      NULL (for consistency with free()).
 */
EXPFUNC LPMESSAGELIST EXTFUNC freeMessages(LPMESSAGELIST list);

/**
 * getLicense(char *email, char *password, char *company, char *product, char *version, int type, int days, char *market_source, BOOL useQueue)
 * Retrieves a license from the Nitro-LM server
 *
 * Arguments:
 *		char *email - user to retrieve a license for
 *		char *password - user's password
 *		char *company - corporate id to retrieve a license for
 *		char *product - product code to retrieve a license for
 *		char *version - product version
 *		char *type - LOCK_DEMO, LOCK_FLOATING, LOCK_FIXED
 *		int days - # of days to check out a license for (0 for floating)
 *		char *market_source - reseller information
 *		BOOL useQueue - should this queue a license if it can't acquire one?
 */
EXPFUNC int EXTFUNC getLicense(const char *email, const char *password, const char *company, const char *product, const char *version, const char *type, int days, const char *market_source, BOOL useQueue);

/**
 * getLicenseDefault(char *email, char *password, char *company, char *product, char *version, char *market_source, BOOL useQueue)
 * Retrieves a default license type from the Nitro-LM server
 *
 * Arguments:
 *		char *email - user to retrieve a license for
 *		char *password - user's password
 *		char *company - corporate id to retrieve a license for
 *		char *product - product code to retrieve a license for
 *		char *version - product version
 *		char *market_source - reseller information
 *		BOOL useQueue - should this queue a license if it can't acquire one?
 */
EXPFUNC int EXTFUNC getLicenseDefault(const char *email, const char *password, const char *company, const char *product, const char *version, const char *market_source, BOOL useQueue);

/**
 * createUser(char *email, char *password, char *firstName, char *lastName,char *phone, char *address1, char *address2, char *city, char *state, char *zip, char *country, char *user_company, char *market_source, char *company, char *version, LPLISTLIST extraData)
 * Creates a new user on the Nitro-LM server
 *
 * Arguments:
 *		char *email - user to create
 *		char *password - user's password
 *		char *firstName - user's first name
 *		char *lastName - user's last name
 *		char *phone - user's phone number
 *		char *address1 - line 1 of user's address
 *		char *address2 - line 2 of user's address (optional)
 *		char *city - user's city of origin
 *		char *state - user's state
 *		char *zip - user's zipcode
 *		char *country - user's country of origin
 *		char *user_company - the user's company they work for
 *		char *market_source - where the user got/downloaded the product from. could be a reseller's name. if used for reseller, should be equal to "LIC-"+reseller_name
 *		char *company - corporate id where this user will be retrieving licenses from
 *		char *version - product version the user used while registering
 *		char *regSource - text string containing information about where this user creation is happening.  It gets sent in the notification e-mails.
 *		int mailType - int value representing how you'd like confirmation e-mails to be sent. CONFIRM_MAIL_BOTH, CONFIRM_MAIL_LINKONLY, CONFIRM_MAIL_CODEONLY
 *		LPNAMEVALUELIST extraData - name/value pairs for any extra user data you want stored along with this user
 */
EXPFUNC int EXTFUNC createUser(const char *email, const char *password, const char *firstName, const char *lastName, const char *phone, const char *address1, const char *address2, const char *city, const char *state, const char *zip, const char *country, const char *user_company, const char *market_source, const char *company, const char *version, const char *regSource, int mailType, LPNAMEVALUELIST extraData);

/**
 * changePassword(char *email, char *oldpwd, char *newpwd, char *newpwd2)
 * Changes a user's password on the Nitro-LM server
 *
 * Arguments:
 *		char *email - user to change password for
 *		char *oldpwd - user's current password
 *		char *newpwd - user's new password
 *		char *newpwd2 - user's repeated new password
 */
EXPFUNC int EXTFUNC changePassword(const char *email, const char *oldpwd, const char *newpwd, const char *newpwd2);

/**
 * This method is used to request that a valid-until date for a product in a pool be pushed out X days.
 * An e-mail will be sent to people on the notification list for PE - Product Extension Requests who will
 * have the ability to approve/deny the request.  If approved, the valid-until date for the product in the
 * requesting user's pool will be extended for X days.  The requesting user will be e-mailed letting them
 * know the decision of the approver for Product Extensions.
 *
 * Arguments:
 *		char *email - the user's e-mail who is requesting a product extension
 *		char *company - the corporate id so the server knows which pool(s) to look for the product to extend
 *		char *product - the product code that will have its valid-until date extended in the pool.
 *		char *version - the product version.  leave blank or NULL to skip version checking
 *		int days - the number of days to extend the valid-until date for.
 */
EXPFUNC int EXTFUNC extendProduct(const char *email, const char *company, const char *product, const char *version, int days);

/**
 * getCustomValues(char *version, char *product, LPNAMEVALUELIST customValues)
 * retrieve custom product values
 *
 * Arguments:
 *		char *version - product version
 *		char *product - product key
 *		LPNAMEVALUELIST customValues - name/value pairs (in/out)
 */
EXPFUNC int EXTFUNC getCustomValues(const char *version, const char *product, LPNAMEVALUELIST *customValues);

/**
 * freeCustomValue(LPNAMEVALUE value)
 *
 * Arguments:
 *		LPNAMEVALUE value - the value to free
 */
EXPFUNC LPNAMEVALUE EXTFUNC freeCustomValue(LPNAMEVALUE value);

/**
 * getCustomValue(char *version, char *product, char *varname)
 * retrieve a particular custom product value
 *
 * Arguments:
 *		char *version - product version
 *		char *product - product key
 *		char *varname - variable name to retrieve
 */
EXPFUNC LPNAMEVALUE EXTFUNC getCustomValue(const char *version, const char *product, const char *varname);

/**
 * getManualLicense(
 * retrieve a manual license key to paste into the manual license website
 * after you retrieve the key from the website, you can apply it with applyManualLicense
 *
 * Arguments:
 *		char *product - product key
 *		char *version - product version
 *		char *market_source - where did this license come from (optional)
 *		char *outDirName - output folder name
 *		char *outFileName - output file name
 *		LPNAMEVALUELIST outVals - output values that are pasted into the website
 */
EXPFUNC int EXTFUNC getManualLicense(const char *product, const char *version, const char *market_source, const char *outDirName, const char *outFileName, LPNAMEVALUELIST *outVals);
EXPFUNC LPNAMEVALUELIST EXTFUNC freeManualLicense(LPNAMEVALUELIST manualLicense);

/**
 * applyManualLicense(char *outputData)
 * apply the manual license string that was received from the manual license website
 *
 * Arguments:
 *		char *outputData - the string from the manual license website
 */
EXPFUNC int EXTFUNC applyManualLicense(const char *outputData);

/**
 * getCustomerProducts(char *company, char *email, LPNAMEVALUELIST *outProducts)
 * get a list of products for a company along with product keys
 *
 * Arguments:
 *		char *company - the company (optional)
 *		char *email - email address to list products available (optional)
 *		LPNAMEVALUELIST *outProducts - the output list of product/key pairs
 */
EXPFUNC int EXTFUNC getCustomerProducts(const char *company, const char *email, LPNAMEVALUELIST *outProducts);
EXPFUNC LPNAMEVALUELIST EXTFUNC freeCustomerProducts(LPNAMEVALUELIST outProducts);

/**
 * requestKey(char *product, char *version, MemoryStruct **retKey)
 * retrieve a decryption key from the server
 *
 * Arguments:
 *		char *product - product name
 *		char *version - product version
 *		MemoryStruct **retKey - the output key
 */
EXPFUNC int EXTFUNC requestKey(const char *product, const char *version, LPDECRYPTIONKEY *retKey);
EXPFUNC LPDECRYPTIONKEY EXTFUNC freeKey(LPDECRYPTIONKEY key);

/**
 * addPublicKey(BYTE *key, int len)
 * adds a public communication key for use in communicating securely with Nitro-LM
 *
 * Arguments:
 *		char *product - the product represented by the key
 *		BYTE *key - the .ser key to save for later use
 *		int len - length of the key in bytes
 */
EXPFUNC void EXTFUNC addProductKey(const char *product, const BYTE *key, int len);

/**
 * hasLicenses()
 * checks to see if there are any licenses on this machine
 */
EXPFUNC BOOL EXTFUNC hasLicenses();

/**
 * hasServerKey(char *product)
 * This method checks to see whether or not a .ser file has be loaded for the given product
 *
 * Arguments:
 *		char *product - the product code
 */
EXPFUNC BOOL EXTFUNC hasServerKey(const char *product);

/**
 * sendConfirm(char *email, char *code);
 * confirms a user registration by sending the confirmation code
 *
 * Arguments:
 *		char *email - the user to confirm
 *		char *code - the registration code that was received in a confirmation email
 */
EXPFUNC int EXTFUNC sendConfirm(const char *email, const char *code);

/**
 * emailSupport(char *version, char *product, char *sender, char *type, char *message)
 * This method is used to trigger an e-mail to the support team for this product.
 *
 * Arguments:
 *		char *version � the product version needing support (NULL will skip version checking)
 *		char *product - the product code
 *		char *sender - the email address the person sending the support request. (must be a registered user)
 *		char *type - the type of support request (SUPPORT_SALES, SUPPORT_TECH, or SUPPORT_ENHANCE)
 *		char *message - the message to send to support
 */
EXPFUNC int EXTFUNC emailSupport(const char *version, const char *product, const char *sender, const char *type, const char *message);

/**
 * getAppLogin(char *email, char *password, char *company, char *product, char *version, LPNAMEVALUELIST *appValues)
 * This method validates the user/password/company/product/version combination.
 *
 * Arguments:
 *		char *email - user's email
 *		char *password - user's password
 *		char *company - corporate id for user
 *		char *product - product code
 *		char *version - product version
 *		char *appValues - the name/value pairs of output from this command.
 */
EXPFUNC int EXTFUNC getAppLogin(const char *email, const char *password, const char *company, const char *product, const char *version, LPNAMEVALUELIST *appValues);
EXPFUNC LPNAMEVALUELIST EXTFUNC freeAppValues(LPNAMEVALUELIST values);

/**
 * getLicenseAppid(char *appid, char *product, char *version, char *market_source, BOOL useQueue)
 * retrieves a license based on an appid retrieved from a previous call to getAppLogin
 *
 * Arguments:
 *		char *appid - application identifier string
 *		char *product - product code
 *		char *version - product version
 *		char *market_source - reseller information
 *		BOOL useQueue - will this license request use queueing technology?
 */
EXPFUNC int EXTFUNC getLicenseAppid(const char *appid, const char *product, const char *version, const char *market_source, BOOL useQueue);

/**
 * enableDebug()
 * turns on debug logging to nitrolm_debug.out file
 */
EXPFUNC void EXTFUNC enableDebug();

/**
 * setUserFile(char *product, char *filename)
 * save a user file on the server
 *
 * Arguments:
 *		char *product - product id
 *		char *filename - the filename to save (complete path)
 */
EXPFUNC int EXTFUNC setUserFile(const char *product, const char *filename);

/**
 * sendSurvey(char *reseller, LPNAMEVALUELIST data)
 * send a reseller survey
 *
 * Arguments:
 *		char *reseller - the reseller's corpid to send this survey to
 *		LPNAMEVALUELIST data - name/value pairs that are of interest to the reseller
 */
EXPFUNC int EXTFUNC sendSurvey(const char *reseller, LPNAMEVALUELIST data);

/**
 * getSessionData(char *version, char *appid, LPNAMEVALUELIST *outVals)
 * get session data values
 *
 * Arguments:
 *		char *version - product's version
 *		char *appid - application identifier string
 *		LPNAMEVALUELIST *outVals - output name/value pairs
 */

EXPFUNC int EXTFUNC getSessionData(const char *version, const char *appid, LPNAMEVALUELIST *outVals);

EXPFUNC LPNAMEVALUELIST EXTFUNC freeSessionData(LPNAMEVALUELIST session);

/**
 * gracefulShutdown()
 * Allows the dll to finish up any background batch processing of variables it might have been doing.
 * This method should be called before exiting your application.
 */
EXPFUNC void EXTFUNC gracefulShutdown();

/**
 * forceLogSync(char *product)
 * Forces the log to synchronize immediately for all products.  returns only after all variables have been synced to the server
 *
 * Arguments:
 *		char *product - sync this product first.  If null, sync all products anyway.
 */
EXPFUNC int EXTFUNC forceLogSync(const char *product);

/**
 * forceAutoRenew(char *skipProduct)
 * forces an auto-renew of licenses immediately regardless of whether it has happened in the last 24 hours
 *
 * Arguments:
 *		char *skipProduct - product to skip during auto-renew process
 */
EXPFUNC int EXTFUNC forceAutoRenew(const char *skipProduct);

/**
 * testConnection1(int useProxy)
 * This method will test the connection to the server.
 *
 * Arguments:
 *		int useProxy - Set to TRUE to connect using the previously-defined proxy server; set to FALSE to ignore the proxy settings.
 *
 * Returns CONNECT_OK if the server was connected to successfully; some other error if a problem has occurred
 * (use getResponseMessage() to get the message that corresponds to the return code).
 */
EXPFUNC int EXTFUNC testConnection1(int useProxy);

/**
 * testConnection2(char *host, int port, char *user, char *password)
 * This method will test the connection to the server using the specified proxy information.
 *
 * Arguments:
 *		char *host - The proxy host.
 *		int port - The proxy port.
 *		char *user - The user login for the proxy.  Set to "" if not used.
 *		char *password - The user password for the proxy.  Set to "" if not used.
 *
 * Returns CONNECT_OK if the server was connected to successfully; some other error if a problem has occurred
 * (use getResponseMessage() to get the message that corresponds to the return code).
 */
EXPFUNC int EXTFUNC testConnection2(const char *host, int port, const char *user, const char *password);

/**
 * Internal command to purge test users.  It's not capable of deleting actual nitrolm users
 */
EXPFUNC int EXTFUNC purgeUser(const char *email);

/**
 * This method will allow the user to reset their password.  It will cause an email to be sent to the user that contains a link to the reset-password web page.
 * <p>
 * The market_source field has a dual purpose.  It can either
 * <ol>
 * <li> contain freeform text indicating where the user heard of the software, or
 * <li> contain a special code to indicate that the user will be associated with a licensee or reseller even before they get a
 * license for any product.  The code will be LIC-<company code> for a licensee, or RES-<company code> for a reseller.  (For example, LIC-FRK-NOT)
 * </ol>
 * Besides associating the user with a particular licensee or reseller, using the special code will also let the server locate the
 * custom email templates, if any, that were defined for that licensee/reseller.
 * @param email The user's email address.
 * @param market_source The user's or application's market_source.  The application can set its own special market_source value which will override the user's value for this one function.
 * @return RESPONSE_RESET_SENT if the email was sent successfully;
 */
EXPFUNC int EXTFUNC resetPassword(const char *email, const char *market_source);

/**
 * This method starts a background responsible for AutoRenew and and asynchronous variable logging.  If not called, then processing happens in the main thread.
 */
EXPFUNC void EXTFUNC enableBackgroundProcessing();

/**
 * Verify that the requested application is allowed to be run remotely (used for Nitromation applications only).  To be valid, 
 * the application must have been set up as authorized on the LM server.
 * @param version The version of the product for the license.  Used for version checking; pass a blank string to omit the version check.
 * @param appName The directory/filename of the application to run.
 * @return RESPONSE_APPINFO if the application is allowed to run; 
 * some other error if a problem has occurred.
 */
EXPFUNC int EXTFUNC verifyApp(const char *version, const char *appName);

/**
 * Verify that the user has a license to run an application remotely (used for Nitromation applications only).
 * @param version The version of the product for the license.  Used for version checking; pass a blank string to omit the version check.
 * @return RESPONSE_OK if the license exists and is valid; 
 */
EXPFUNC int EXTFUNC verifyAppLicense(const char *version);

/**
 * Verify that the requested DLL is allowed to be run remotely (used for Nitromation applications only).
 * @param version The version of the product for the license.  Used for version checking; pass a blank string to omit the version check.
 * @param dllName The directory/filename of the DLL to run.
 * @return RESPONSE_OK if the application is allowed to run; 
 */
EXPFUNC int EXTFUNC verifyDll(const char *version, const char *dllName);

#endif //__NLM_COMMANDS_H__

