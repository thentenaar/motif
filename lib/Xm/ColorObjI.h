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

/* HISTORY */
/* $XConsortium: ColorObjI.h /main/6 1995/07/15 20:49:00 drk $ */

#ifndef _XmColorObjI_h
#define _XmColorObjI_h

#include <Xm/ColorObjP.h>

/* defines for palette.c */
#define VALUE_THRESHOLD 225

externalref XmColorObj _XmDefaultColorObj;
externalref XContext _XmColorObjCache;
externalref Display  *_XmColorObjCacheDisplay;

/********    Private Function Declarations    ********/

extern void _XmColorObjCreate(
                        Widget w,
                        ArgList al,
                        Cardinal *acPtr) ;

/********    End Private Function Declarations    ********/
#endif /* _XmColorObjI_h */
