/**
 * Motif
 *
 * Copyright (c) 2026-2027 Tim Hentenaar.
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

/* $XConsortium: RCHook.c /main/10 1996/12/16 18:32:29 drk $ */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include "XmI.h"
#include "DisplayP.h"
#include "ColorObjI.h"
#include "RCHookI.h"

/**********************************************************************/
/** RCHook                                                           **/
/**    With new "per-display" color objects, we need to check to see **/
/**    if this ColorObj is using the color server before we set up   **/
/**    any special colors.                                           **/
/**                                                                  **/
/**********************************************************************/

void _XmRCColorHook(Widget w, ArgList alIn, Cardinal *acPtrIn)
{
	Arg al[10];
	Boolean mono;
	int ac, color, colorPrim;
	unsigned char rcType;
	Screen *screen;
	Pixel white, black, default_background;
	Pixmap  ditherPix, solidPix;
	XmDisplay d;
	XmColorObj co;

	(void)alIn;
	(void)acPtrIn;

	/* XXX: Is this only used for menu bars? Is it still relevant? */
    XtSetArg(al[0], XmNrowColumnType, &rcType);
    XtSetArg(al[1], XmNbackground, &default_background);
    XtGetValues(w, al, 2);
	if (rcType != XmMENU_BAR)
		return;

	/* don't set colors if this display isn't using the color server */
	d  = (XmDisplay)XmGetXmDisplay(XtDisplay(w));
    co = (XmColorObj)((XmDisplayInfo *)(d->display.displayInfo))->color_obj;
	if (!co || !co->color_obj.colorIsRunning || !co->color_obj.useColorObj)
		return;

	/* set to secondary, rather than primary */
	mono      = co->color_obj.colorUse[co->color_obj.myScreen] == XmCO_BLACK_WHITE;
	colorPrim = co->color_obj.primary;
	color     = co->color_obj.secondary;
	screen    = XtScreenOfObject((Widget)co);
	white     = WhitePixelOfScreen(screen);
	black     = BlackPixelOfScreen(screen);

	/* if background didn't default to ColorObj, don't overwrite colors */
	if (default_background != co->color_obj.myColors[colorPrim].bg)
		return;

	ac = 0;
	XtSetArg(al[ac], XmNbackground,        co->color_obj.myColors[color].bg); ac++;
	XtSetArg(al[ac], XmNforeground,        co->color_obj.myColors[color].fg); ac++;
	XtSetArg(al[ac], XmNtopShadowColor,    co->color_obj.myColors[color].ts); ac++;
	XtSetArg(al[ac], XmNbottomShadowColor, co->color_obj.myColors[color].bs); ac++;

	/** put dithers for top shadows if needed **/
	if (XmCO_DitherTopShadow(co->color_obj.display, co->color_obj.myScreen,
	                         &co->color_obj.myColors[color])) {
		if (mono)
			ditherPix = XmGetPixmapByDepth(screen, XmS50_foreground,
			                               black, white, w->core.depth);
		else
			ditherPix = XmGetPixmapByDepth(screen, XmS50_foreground,
			                               co->color_obj.myColors[color].bg,
			                               white, w->core.depth);
		XtSetArg(al[ac], XmNtopShadowPixmap, ditherPix); ac++;
	} else if (XmCO_DitherTopShadow(co->color_obj.display, co->color_obj.myScreen,
	                                &co->color_obj.myColors[colorPrim])) {
		/* see if we need to "undo" primary dither */
		/* simulate solid white (will happen for B_W case only) */
		solidPix = XmGetPixmapByDepth(screen, "background", white, white, w->core.depth);
		XtSetArg(al[ac], XmNtopShadowPixmap, solidPix); ac++;
	}

	/** put dithers for bottom shadows if needed **/
	if (XmCO_DitherBottomShadow(co->color_obj.display, co->color_obj.myScreen,
	                            &co->color_obj.myColors[color])) {
		if (mono)
			ditherPix = XmGetPixmapByDepth(screen, XmS50_foreground,
			                               black, white, w->core.depth);
		else
			ditherPix = XmGetPixmapByDepth(screen, XmS50_foreground,
			                               co->color_obj.myColors[color].bg,
			                               black, w->core.depth);
		XtSetArg(al[ac], XmNbottomShadowPixmap, ditherPix); ac++;
	} else if (XmCO_DitherBottomShadow(co->color_obj.display, co->color_obj.myScreen,
	                                &co->color_obj.myColors[colorPrim])) {
		/* see if we need to "undo" primary dither */
		/* simulate solid black (will happen for B_W case only) */
		solidPix = XmGetPixmapByDepth(screen, "background", black, black, w->core.depth);
		XtSetArg(al[ac], XmNbottomShadowPixmap, solidPix); ac++;
	}

	XtSetValues(w, al, ac);
}

