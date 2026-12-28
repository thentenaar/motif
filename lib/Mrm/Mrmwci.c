/**
 * Motif
 *
 * Copyright (c) 1987-2012, The Open Group. All rights reserved.
 *
 * These libraries and programs are free software; you can
 * redistribute them and/or modify them under the terms of the GNU
 * Lesser General Public License as published by the Free Software
 * Foundation; either version 2.1 of the License, or (at your option)
 * any later version.
 *
 * These libraries and programs are distributed in the hope that
 * they will be useful, but WITHOUT ANY WARRANTY; without even the
 * implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 * PURPOSE. See the GNU Lesser General Public License for more
 * details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with these librararies and programs; if not, write
 * to the Free Software Foundation, Inc., 51 Franklin Street, Fifth
 * Floor, Boston, MA 02110-1301 USA
 */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#ifdef REV_INFO
#ifndef lint
static char rcsid[] = "$TOG: Mrmwci.c /main/16 1999/05/19 15:25:58 mgreess $"
#endif
#endif

/*
 *++
 *  FACILITY:
 *
 *      UIL Resource Manager (URM):
 *
 *  ABSTRACT:
 *
 *	This module holds all routines, structures, and structure definitions
 *	required for the FT1 widget class information package (WCI). This
 *	package provides routines which register information about widget
 *	classes, and which retrieve information about widget classes
 *	as required by URM.
 *
 *--
 */

/*
 *
 *  INCLUDE FILES
 *
 */
#include <stdio.h>
#include <string.h>
#include <X11/IntrinsicP.h>
#include <X11/CoreP.h>

#include <Mrm/MrmAppl.h>
#include <Mrm/Mrm.h>
#include <Xm/XmI.h>
#include <Xm/HashI.h>
#include "MrmMsgI.h"

/*
 *
 *  GLOBAL VARIABLE DECLARATIONS
 *
 */

/*
 * The list of registered classes, so they can be searched.
 */
externaldef(urm__wci) WCIClassDescPtr	wci_cldesc_list = NULL;

/*
 *
 *  OWN VARIABLE DECLARATIONS
 *
 */

/*  The hash tables are initialized to NULL by default. */
static XmHashTable cldesc_hash_table = NULL, az_hash_table = NULL;

/*
 *++
 *
 *
 *  PROCEDURE DESCRIPTION:
 *
 *	MrmRegisterClass saves the information needed to access the widget
 *	creation routine using the information in URM databases.
 *	type conversion of arglists.
 *
 *  FORMAL PARAMETERS:
 *
 *	class_code		NOW UNUSED
 *	class_name		NOW UNUSED
 *	create_name		The case-sensitive name of the low-level
 *				create routine for the class; an example
 *				from the Motif toolkit is XmLabelCreate.
 *				Arguments are (parent, name, arglist, argcount)
 *				The string which names the class in UIL.
 *	creator			The low-level routine named create_name
 *	class_record		The toolkit class record for the class
 *
 *  IMPLICIT INPUTS:
 *
 *  IMPLICIT OUTPUTS:
 *
 *  FUNCTION VALUE:
 *
 *	MrmSUCCESS	operation succeeded
 *	MrmFAILURE	failure allocating class descriptor
 *
 *  SIDE EFFECTS:
 *
 *--
 */
Cardinal MrmRegisterClass(MrmType    class_code, /* unused */
                          const char *class_name, /* unused */
                          const char *create_name,
                          MrmWidgetCreateProc creator,
                          WidgetClass class_record)
{
	Cardinal status;

	(void)class_code;
	(void)class_name;

	return MrmRegisterClassWithCleanup(class_code, class_name, create_name,
	                                   creator, class_record, NULL);
}

Cardinal MrmRegisterClassWithCleanup(MrmType class_code,
                                     const char *class_name,
                                     const char *create_name,
                                     MrmWidgetCreateProc creator,
                                     WidgetClass class_record,
                                     MrmWidgetCleanupProc cleanup)
{
	size_t cn_len;
	WCIClassDescPtr cldesc; /* creator descriptor being written */

	(void)class_code;
	(void)class_name;
	_XmProcessLock();

	/* Allocate and fill in a new descriptor */
	if (!create_name || !*create_name) {
		_XmProcessUnlock();
		return MrmFAILURE;
	}

	cn_len = strlen(create_name);
	cldesc = (WCIClassDescPtr)XtMalloc(sizeof(WCIClassDesc) + cn_len + 1);
	if (!cldesc) {
		_XmProcessUnlock();
		return MrmFAILURE;
	}

	cldesc->creator_name = (String)cldesc + sizeof(WCIClassDesc);
	memcpy(cldesc->creator_name, create_name, cn_len + 1);
	cldesc->validation   = URMWCIClassDescValid;
	cldesc->next_desc    = wci_cldesc_list;
	wci_cldesc_list      = cldesc;
	cldesc->creator      = creator;
	cldesc->class_record = class_record;
	cldesc->cleanup      = cleanup;

	/* Enter the descriptor in the descriptor hash table */
	if (!cldesc_hash_table)
		cldesc_hash_table = _XmAllocHashTable(k_hash_table_size, XmHashCompareString, XmHashString);
	_XmAddHashEntry(cldesc_hash_table, cldesc->creator_name, cldesc);
	_XmProcessUnlock();
	return MrmSUCCESS;
}

Cardinal Urm__WCI_UnregisterName(String	name)
{
	_XmRemoveHashEntry(az_hash_table, name);
	return MrmSUCCESS;
}

/*
 *++
 *
 *  PROCEDURE DESCRIPTION:
 *
 *	This routine inserts the names and their associated values into
 *	the hash table.  No check for duplicate names is made - new
 *	values for duplicate names will override the previous value.
 *
 *  FORMAL PARAMETERS:
 *
 *	names		A vector of case-sensitive callback routine names.
 *	values		A vector of the corresponding routine addresses
 *	num_cb		The number of entries in names and values.
 *
 *  IMPLICIT INPUTS:
 *
 *  IMPLICIT OUTPUTS:
 *
 *  FUNCTION VALUE:
 *
 *	MrmSUCCESS	operation succeeded
 *
 *  SIDE EFFECTS:
 *
 *--
 */
Cardinal Urm__WCI_RegisterNames(String *names, XtPointer *values,
                                MrmCount num_cb)
{
	MrmCount i;

	if (!az_hash_table)
		az_hash_table = _XmAllocHashTable(k_hash_table_size, XmHashCompareString, XmHashString);

	for (i = 0 ; i < num_cb ; i++)
		_XmAddHashEntry(az_hash_table, names[i], values[i]);
	return MrmSUCCESS;
}

/*
 *++
 *
 *  PROCEDURE DESCRIPTION:
 *
 *	This routine returns a pointer to the class descriptor for a class.
 *	The descriptor hash table is used to look up descriptors.
 *
 *  FORMAL PARAMETERS:
 *
 *	class_name	Class name if class_code is URMwcUnknown
 *	class_return	To return pointer to class descriptor
 *
 *  IMPLICIT INPUTS:
 *
 *  IMPLICIT OUTPUTS:
 *
 *  FUNCTION VALUE:
 *
 *	MrmSUCCESS	operation succeeded
 *	MrmNOT_FOUND	descriptor not found
 *
 *  SIDE EFFECTS:
 *
 *--
 */
Cardinal Urm__WCI_LookupClassDescriptor(String class_name,
                                        WCIClassDescPtr *class_return)
{
	int sz;
	char *msg;
	Cardinal err;
	XtPointer val;

	if (!(val = _XmGetHashEntryIterate(cldesc_hash_table, class_name, NULL))) {
		if (class_return) *class_return = NULL;
		sz = snprintf(NULL, 0, _MrmMMsg_0051, class_name);
		msg = XtMalloc(sz + 1);
		snprintf(msg, sz + 1, _MrmMMsg_0051, class_name);
		err = Urm__UT_Error("Urm__WCI_LookupClassDescriptor", msg, NULL, NULL, MrmNOT_FOUND);
		XtFree(msg);
		return err;
	}

	if (class_return) *class_return = val;
	return MrmSUCCESS;
}

/*
 *++
 *
 *  PROCEDURE DESCRIPTION:
 *
 *	This routine locates a class record for a given class name,
 *	and returns the widget class record associated with it.
 *	It searches for a match on either the name in the class record
 *	or the creation routine name.
 *
 *  FORMAL PARAMETERS:
 *
 *	clname		the display name of the class
 *
 *  IMPLICIT INPUTS:
 *
 *  IMPLICIT OUTPUTS:
 *
 *  FUNCTION VALUE:
 *
 *	Class record pointer, or NULL if not found
 *
 *  SIDE EFFECTS:
 *
 *--
 */
WidgetClass Urm__WCI_GetClRecOfName(String clname)
{
  /*
   *  Local variables
   */
  WCIClassDescPtr		cldesc;		/* current class */

  /*
   * Search the class list
   */
  for ( cldesc=wci_cldesc_list ; cldesc!=NULL ; cldesc=cldesc->next_desc)
    {
      if ( strcmp(clname,cldesc->creator_name) == 0 )
        return cldesc->class_record;
      if ( cldesc->class_record == NULL ) continue;
      if ( strcmp(clname,cldesc->class_record->core_class.class_name) == 0 )
	return cldesc->class_record;
    }

  return NULL;

}

/*
 *++
 *
 *  PROCEDURE DESCRIPTION:
 *
 *	This routine gets, from the hash table, the value that corresponds
 *	to the given name.  If no match is found, NULL is returned.
 *
 *  FORMAL PARAMETERS:
 *
 *	name		case-sensitive name to be matched
 *	value_return	to return value.
 *
 *  IMPLICIT INPUTS:
 *
 *  IMPLICIT OUTPUTS:
 *
 *  FUNCTION VALUE:
 *
 *	MrmSUCCESS	operation succeeded
 *	MrmNOT_FOUND	no match found
 *
 *  SIDE EFFECTS:
 *
 *--
 */
Cardinal Urm__WCI_LookupRegisteredName(String name, XtPointer *value_return)
{
	XtPointer val;

	if (!(val = _XmGetHashEntryIterate(az_hash_table, name, NULL))) {
		if (value_return) *value_return = NULL;
		return MrmNOT_FOUND;
	}

	if (value_return) *value_return = val;
	return MrmSUCCESS;
}

