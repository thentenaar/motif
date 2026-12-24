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

#ifdef REV_INFO
#ifndef lint
static char rcsid[] = "$TOG: RepType.c /main/17 1997/09/15 10:10:39 cshi $"
#endif
#endif

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include "RepTypeI.h"
#include "MessagesI.h"
#include <Xm/XmosP.h>		/* for (indirectly) atoi() */
#include <Xm/FontDialog.h>
#include <fontconfig/fontconfig.h>

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "XmI.h"

#define MESSAGE0 _XmMMsgRepType_0000
#define MESSAGE1 _XmMMsgRepType_0001
#define MESSAGE2 _XmMMsgRepType_0002

/* INSTRUCTIONS to add a statically-stored representation type:
 *    (For dynamically allocated/created representation types, see the
 *     man page for XmRepTypeRegister).
 *
 *  1) Determine whether or not the numerical values of the representation
 *     type can be enumerated with consecutive numerical values beginning
 *     with value zero.  If this is the case, continue with step 2).
 *
 *     If this is not the case, the representation type needs an extra
 *     array in the data structure to map the numerical resource value to
 *     the array position of the value name in the representation type data
 *     structures.  If the representation type must be mapped in this way,
 *     go to step 2M).
 *
 *  2) Define a static array of the names of the values for the
 *     representation type in RepType.c.  Use the representation type name,
 *     plus the suffix "Names" for the name of the array (see existing name
 *     arrays for an example).  The ordering of the value names in this
 *     array determines the numerical value of each name, beginning with
 *     zero and incrementing consecutively.
 *
 *  3) Add an enumeration symbol for the ID number of the representation
 *     type in the enum statement in the RepTypeI.h module.
 *     Keep the enum alphabetically sorted.
 *
 *     Note: if the numerical value is int sized or will be put into an
 *     int sized field, then the ID number of representation type
 *     needs to also be added to the "special case for int
 *     sized fields" clause in the ConvertRepType function below.
 *
 *  4) Add an element to the static array of representation type data
 *     structures named "_XmStandardRepTypes". Use the same format as the
 *     other elements in the array; the fields which are initialized with
 *     FALSE and NULL should be the same for all elements of the array.
 *     Always add the new entry sorted in the array.
 *
 *  5) You're done.  A generic "string to representation type" converter
 *     for the representation type that you just added will be automatically
 *     registered when all other Xm converters are registered.
 *
 ******** For "mapped" representation types: ********
 *
 *  2M) Define a static array of the numerical values for the
 *     representation type in RepType.c.  Use the enumerated symbols
 *     (generally defined in Xm.h) to initialize the array of numerical
 *     values.  Use the representation type name, plus the suffix "Map"
 *     for the name of the array (see existing map arrays for an example).
 *
 *  3M) Go to 2).
 *
 *************************************************************************
 *
 *  NOTE: We have decided to use the reptype mechanism for action parameter
 *  symbolic names. In order to capture the name of the widget class, the
 *  name of the action the parameters apply to and the fact that this reptype
 *  is for parameters to an action, the names tend to be rather long. This
 *  is a feature not a bug. Furthermore, we decided not to create new
 *  XmR types for each reptype which serves that purpose. To that end, I
 *  have hardcoded strings in the reptype table where the XmR value would
 *  normally go.
 */

/********    Static Function Declarations    ********/

static String * CopyStringArray(
                        String *StrArray,
                        unsigned char NumEntries,
                        Boolean UppercaseFormat) ;
static void CopyRecord(
                       XmRepTypeEntry OutputEntry,
		       String rep_type_name,
		       String *value_names,
		       unsigned char *values,
		       unsigned char num_values,
		       Boolean reverse_installed,
		       XmRepTypeId rep_type_id,
		       Boolean copy_in) ;
static Boolean ValuesConsecutiveStartingAtZero(
                        unsigned char *values,
                        unsigned char num_values) ;
static XmRepTypeEntry GetRepTypeRecord(
                        XmRepTypeId rep_type_id) ;
static Boolean ConvertRepType(
                        Display *disp,
                        XrmValue *args,
                        Cardinal *n_args,
                        XrmValue *from,
                        XrmValue *to,
                        XtPointer *converter_data) ;
static Boolean ReverseConvertRepType(
                        Display *disp,
                        XrmValue *args,
                        Cardinal *n_args,
                        XrmValue *from,
                        XrmValue *to,
                        XtPointer *converter_data) ;

/********    End Static Function Declarations    ********/



/*** For consistency with the enum and array declaration, keep these
  declarations sorted. Put the map array right after the string
  array if any. ***/

static const char * const AlignmentNames[] =
{   "alignment_beginning", "alignment_center", "alignment_end"
    } ;
static const char * const AnimationStyleNames[] =
{   "drag_under_none", "drag_under_pixmap", "drag_under_shadow_in",
    "drag_under_shadow_out", "drag_under_highlight"
    };
static const char * const ArrowDirectionNames[] =
{   "arrow_up", "arrow_down", "arrow_left", "arrow_right"
    } ;
static const char * const ArrowLayoutNames[] =
  {
  "arrows_end",
  "arrows_beginning",
  "arrows_split",
  "arrows_flat_end",
  "arrows_flat_beginning"
  };
static const char * const ArrowOrientationNames[] =
  {
  "arrows_vertical",
  "arrows_horizontal"
  };
static const char * const ArrowSensitivityNames[] =
  {
  "arrows_insensitive",		/* 0b000 */
  "arrows_increment_sensitive",	/* 0b001 */
  "arrows_decrement_sensitive", /* 0b010 */
  "arrows_sensitive",		/* 0b011 */
  "arrows_default_sensitivity"  /* 0b100 Inherit */
  };
static const char * const AttachmentNames[] =
{   "attach_none", "attach_form", "attach_opposite_form", "attach_widget",
    "attach_opposite_widget", "attach_position", "attach_self"
    } ;
static const char * const AudibleWarningNames[] =
{   "none", "bell"
    } ;
static const char * const AutoDragModelNames[] =
{   "auto_drag_enabled",	"auto_drag_disabled",
    } ;
static const char * const AutomaticSelectionNames[] =
{   "no_auto_select", "auto_select",
    XtEoff, XtEfalse, XtEno, "0",
    XtEon, XtEtrue, XtEyes, "1"
    } ;
static const unsigned char AutomaticSelectionMap[] =
{   XmNO_AUTO_SELECT, XmAUTO_SELECT,
    XmNO_AUTO_SELECT, XmNO_AUTO_SELECT, XmNO_AUTO_SELECT, XmNO_AUTO_SELECT,
    XmAUTO_SELECT, XmAUTO_SELECT, XmAUTO_SELECT, XmAUTO_SELECT
    } ;
static const char * const BindingTypeNames[] =
{   "none", "pixmap", "solid", "spiral", "pixmap_overlap_only"
    } ;
static const char * const BitmapConversionModelNames[] =
{   "match_depth", "dynamic_depth"
    } ;
static const char * const BlendModelNames[] =
{   "blend_all", "blend_state_source", "blend_just_source", "blend_none"
    } ;
#define ChildHorizontalAlignmentNames   AlignmentNames

static const char * const ChildPlacementNames[] =
{   "place_top", "place_above_selection", "place_below_selection"
    } ;
static const char * const ChildTypeNames[] =
{   "frame_generic_child", "frame_workarea_child", "frame_title_child"
    } ;
static const char * const ChildVerticalAlignmentNames[] =
{   "alignment_baseline_top", "alignment_center",
    "alignment_baseline_bottom",
    "alignment_widget_top", "alignment_widget_bottom",
    "alignment_child_top", "alignment_child_bottom"
    } ;

static const unsigned char ChildVerticalAlignmentMap[] =
{   XmALIGNMENT_BASELINE_TOP, XmALIGNMENT_CENTER,
    XmALIGNMENT_BASELINE_BOTTOM,
    XmALIGNMENT_WIDGET_TOP, XmALIGNMENT_WIDGET_BOTTOM,
    XmALIGNMENT_CHILD_TOP, XmALIGNMENT_CHILD_BOTTOM
    } ;
static const char * const ComboBoxListActionActionParamNames[] =
{
    "up", "down", "listprevpage", "listnextpage", "listbegindata",
    "listenddata"
    } ;
static const char * const ComboBoxTypeNames[] =
{   "combo_box", "drop_down_combo_box", "drop_down_list"
    } ;
static const char * const CommandSelectionBoxUpOrDownActionParamNames[] =
{   "previous", "next", "first", "last"
    } ;
static const char * const CommandWindowLocationNames[] =
{   "command_above_workspace", "command_below_workspace"
    } ;
static const char * const ContainerCursorActionParamNames[] =
{
    "left", "right", "up", "down", "first", "last"
  } ;
static const char * const ContainerExpandCollapseActionParamNames[] =
{
    "left", "right", "collapse", "expand"
  } ;
static const char * const ContainerStartTransferActionParamNames[] =
{
    "link", "move", "copy"
  } ;

static const char * const DefaultButtonEmphasisNames[] =
{
    "external_highlight", "internal_highlight"
} ;

static const char * const DefaultButtonTypeNames[] =
{   "dialog_none", "dialog_cancel_button", "dialog_ok_button",
    "dialog_help_button"
    } ;
static const unsigned char DefaultButtonTypeMap[] =
{   XmDIALOG_NONE, XmDIALOG_CANCEL_BUTTON, XmDIALOG_OK_BUTTON,
    XmDIALOG_HELP_BUTTON
    } ;
static const char * const DeleteResponseNames[] =
{   "destroy", "unmap", "do_nothing"
    } ;

static const char * const DialogStyleNames[] =
{   "dialog_modeless", "dialog_work_area", "dialog_primary_application_modal",
    "dialog_application_modal", "dialog_full_application_modal",
    "dialog_system_modal"
    } ;
static const unsigned char DialogStyleMap[] =
{   XmDIALOG_MODELESS, XmDIALOG_WORK_AREA, XmDIALOG_PRIMARY_APPLICATION_MODAL,
    XmDIALOG_APPLICATION_MODAL, XmDIALOG_FULL_APPLICATION_MODAL,
    XmDIALOG_SYSTEM_MODAL
    } ;

static const char * const DialogTypeNames[] =
{   "dialog_template", "dialog_error", "dialog_information", "dialog_message",
    "dialog_question", "dialog_warning", "dialog_working"
    } ;
static const char * const DirectionNames[] =
{   "left_to_right", "right_to_left",
    "left_to_right_top_to_bottom", "right_to_left_top_to_bottom",
    "left_to_right_bottom_to_top", "right_to_left_bottom_to_top",
    "top_to_bottom_left_to_right", "top_to_bottom_right_to_left",
    "bottom_to_top_left_to_right", "bottom_to_top_right_to_left"
   } ;
static const unsigned char DirectionMap[] =
{   XmLEFT_TO_RIGHT, XmRIGHT_TO_LEFT,
    XmLEFT_TO_RIGHT_TOP_TO_BOTTOM, XmRIGHT_TO_LEFT_TOP_TO_BOTTOM,
    XmLEFT_TO_RIGHT_BOTTOM_TO_TOP, XmRIGHT_TO_LEFT_BOTTOM_TO_TOP,
    XmTOP_TO_BOTTOM_LEFT_TO_RIGHT, XmTOP_TO_BOTTOM_RIGHT_TO_LEFT,
    XmBOTTOM_TO_TOP_LEFT_TO_RIGHT, XmBOTTOM_TO_TOP_RIGHT_TO_LEFT
   };
static const char * const DragInitiatorProtocolStyleNames[] =
{   "drag_none", "drag_drop_only", "drag_prefer_preregister",
    "drag_preregister", "drag_prefer_dynamic", "drag_dynamic",
    "drag_prefer_receiver"
	};
static const char * const DragReceiverProtocolStyleNames[] =
{   "drag_none", "drag_drop_only", "drag_prefer_preregister",
    "drag_preregister", "drag_prefer_dynamic", "drag_dynamic"
	};
static const char * const DropSiteActivityNames[] =
{   "drop_site_active", "drop_site_inactive", "drop_site_ignore"
	};
static const char * const DropSiteTypeNames[] =
{   "drop_site_simple",   "drop_site_composite"
	};
static const char * const EditModeNames[] =
{   "multi_line_edit", "single_line_edit"
    } ;

static const char * const EnableBtn1Names[] =
{   XtEfalse, XtEtrue, XtEoff, "button2_adjust", "button2_transfer" };

static const unsigned char EnableBtn1Map[] =
{   XmOFF, XmBUTTON2_ADJUST, XmOFF, XmBUTTON2_ADJUST, XmBUTTON2_TRANSFER };

static const char * const EnableWarpNames[] =
{   "enable_warp_on",	"enable_warp_off",
    } ;

static const char * const EntryViewTypeNames[] =
{   "large_icon", "small_icon", "any_icon"
    } ;
static const char * const FileFilterStyleNames[] =
{   "filter_none", "filter_hidden_files"
    } ;
static const char * const FileSelectionBoxUpOrDownActionParamNames[] =
{   "previous", "next", "first", "last"
    } ;
static const char * const FileTypeMaskNames[] =
{   "file_directory", "file_regular", "file_any_type"
    } ;
static const unsigned char FileTypeMaskMap[] =
{   XmFILE_DIRECTORY, XmFILE_REGULAR, XmFILE_ANY_TYPE
    } ;

static const char * const FontSlantNames[] = {
	"roman", "italic", "oblique"
};

static const unsigned char FontSlantMap[] = {
	XmSLANT_ROMAN, XmSLANT_ITALIC, XmSLANT_OBLIQUE
};

static const char * const FontSourceNames[] =
{   "x", "xft"
   } ;
static const unsigned char FontSourceMap[] =
{   XmFONT_SOURCE_X, XmFONT_SOURCE_XFT
   } ;

static const char * const FontTypeNames[] = {
	"font_is_font", "font_is_fontset", "as_is", "font_is_xft",
	"font", "fontset", "xft"
};

static const unsigned char FontTypeMap[] = {
	XmFONT_IS_FONT, XmFONT_IS_FONTSET, XmAS_IS, XmFONT_IS_XFT,
	XmFONT_IS_FONT, XmFONT_IS_FONTSET, XmFONT_IS_XFT
};

static const char * const FontWeightNames[] = {
	"thin",      "extralight", "ultralight",
	"light",     "demilight",  "semilight",
	"book",      "regular",    "normal",
	"medium",    "demibold",   "bold",
	"extrabold", "ultrabold",  "black",
	"heavy",     "extrablack", "ultrablack"
};

static const unsigned char FontWeightMap[] = {
	FC_WEIGHT_THIN,      FC_WEIGHT_EXTRALIGHT, FC_WEIGHT_ULTRALIGHT,
	FC_WEIGHT_LIGHT,     FC_WEIGHT_DEMILIGHT,  FC_WEIGHT_SEMILIGHT,
	FC_WEIGHT_BOOK,      XmWEIGHT_REGULAR,     XmWEIGHT_REGULAR,
	XmWEIGHT_MEDIUM,     XmWEIGHT_DEMIBOLD,    XmWEIGHT_BOLD,
	FC_WEIGHT_EXTRABOLD, FC_WEIGHT_ULTRABOLD,  FC_WEIGHT_BLACK,
	FC_WEIGHT_HEAVY,     FC_WEIGHT_EXTRABLACK, FC_WEIGHT_ULTRABLACK
};

static const char * const IconAttachmentNames[] =
{   "attach_north_west", "attach_north", "attach_north_east", "attach_east",
    "attach_south_east", "attach_south", "attach_south_west", "attach_west",
    "attach_center", "attach_hot"
    } ;
static const char * const IndicatorOnNames[] =
    {
    "indicator_none", "indicator_fill", "indicator_box", "indicator_check",
    "indicator_check_box", "indicator_cross", "indicator_cross_box",
    XtEoff, XtEfalse, XtEno,
    XtEon, XtEtrue, XtEyes
    };
static const unsigned  char IndicatorOnMap[] =
    {
     XmINDICATOR_NONE, XmINDICATOR_FILL, XmINDICATOR_BOX, XmINDICATOR_CHECK,
     XmINDICATOR_CHECK_BOX, XmINDICATOR_CROSS, XmINDICATOR_CROSS_BOX,
     XmINDICATOR_NONE, XmINDICATOR_NONE, XmINDICATOR_NONE,
     XmINDICATOR_FILL, XmINDICATOR_FILL, XmINDICATOR_FILL
    };
static const char * const IndicatorTypeNames[] =
{   "n_of_many", "one_of_many", "one_of_many_round", "one_of_many_diamond"
    } ;
static const unsigned char IndicatorTypeMap[] =
{   XmN_OF_MANY, XmONE_OF_MANY, XmONE_OF_MANY_ROUND, XmONE_OF_MANY_DIAMOND
    } ;
static const char * const InputPolicyNames[] =
{   "per_shell", "per_widget"
    } ;
static const char * const KeyboardFocusPolicyNames[] =
{   "explicit", "pointer"
    } ;

static const char * const LabelTypeNames[] =
{   "pixmap", "string", "pixmap_and_string"
    } ;
static const unsigned char LabelTypeMap[] =
{   XmPIXMAP, XmSTRING, XmPIXMAP_AND_STRING
    } ;
static const char * const LayoutTypeNames[] =
{   "outline", "spatial", "detail"
   } ;
static const char * const LineStyleNames[] =
{   "no_line", "single"
    } ;
static const char * const LineTypeNames[] =
{   "no_line", "single_line", "double_line",
    "single_dashed_line", "double_dashed_line", "as_is"
    } ;
static const unsigned char LineTypeMap[] =
{   XmNO_LINE, XmSINGLE_LINE, XmDOUBLE_LINE,
    XmSINGLE_DASHED_LINE, XmDOUBLE_DASHED_LINE, XmAS_IS
    } ;
static const char * const ListSizePolicyNames[] =
{   "variable", "constant", "resize_if_possible"
    } ;
static const char * const LoadModelNames[] =
{   "load_deferred", "load_immediate", "as_is"
    } ;
static const unsigned char LoadModelMap[] =
{   XmLOAD_DEFERRED, XmLOAD_IMMEDIATE, XmAS_IS
    } ;
static const char * const MatchBehaviorNames[] =
{   "none", "quick_navigate"
    } ;
static const char * const MultiClickNames[] =
{   "multiclick_discard", "multiclick_keep"
    } ;
static const char * const NavigationTypeNames[] =
{   "none", "tab_group", "sticky_tab_group", "exclusive_tab_group"
    } ;
static const char * const NotebookChildTypeNames[] =
{   "none", "page", "major_tab", "minor_tab", "status_area", "page_scroller"
    } ;
static const char * const NotebookTraverseTabActionParamNames[] =
{   "home", "end", "next", "previous"
    } ;
static const char * const OrientationNames[] =
{   XtEvertical, XtEhorizontal
    } ;
static const unsigned char OrientationMap[] =
{   XmVERTICAL, XmHORIZONTAL
    } ;
static const char * const OutlineButtonPolicyNames[] =
{   "outline_button_present", "outline_button_absent"
    } ;
static const char * const OutlineStateNames[] =
{   "collapsed", "expanded"
    } ;
static const char * const PackingNames[] =
{   "pack_tight", "pack_column", "pack_none"
    } ;
static const unsigned char PackingMap[] =
{   XmPACK_TIGHT, XmPACK_COLUMN, XmPACK_NONE
    } ;
static const char * const PanedWindowSashActionParamNames[] =
{
    "start", "move", "commit", "key"
    };
static const char * const PanedWindowSashDirectionActionParamNames[] =
{
    "up", "down", "right", "left", "first", "last"
    };
static const char * const PanedWindowSashIncrementActionParamNames[] =
{
    "defaultincr", "largeincr"
    };
static const char * const PathModeNames[] =
{   "path_mode_full", "path_mode_relative"
    } ;
static const char * const PositionModeNames[] =
{
  "zero_based", "one_based"
};
static const char * const PositionTypeNames[] =
  {
  "position_index",
  "position_value"
  };
static const char * const PrimaryOwnershipNames[] =
{   "own_never", "own_always", "own_multiple", "own_possible_multiple"
    } ;
static const char * const ProcessingDirectionNames[] =
{   "max_on_top", "max_on_bottom", "max_on_left", "max_on_right"
    } ;
static const char * const ResizePolicyNames[] =
{   "resize_none", "resize_grow", "resize_any"
    } ;
static const char * const RowColumnTypeNames[] =
{   "work_area", "menu_bar", "menu_pulldown", "menu_popup", "menu_option"
    } ;
static const char * const ScrollBarDisplayPolicyNames[] =
{   "static", "as_needed"
    } ;
static const char * const ScrollBarIncrementDownOrRightActionParamNames[] =
{   "down", "right"
    } ;
static const char * const ScrollBarIncrementUpOrLeftActionParamNames[] =
{   "up", "left"
    } ;
static const char * const ScrollBarPageDownOrRightActionParamNames[] =
{   "down", "right"
    } ;
static const char * const ScrollBarPageUpOrLeftActionParamNames[] =
{   "up", "left"
    } ;
static const char * const ScrollBarPlacementNames[] =
{   "bottom_right", "top_right", "bottom_left", "top_left"
    } ;
/* NOTE: work_area, menu_bar and separator have to match the existing ones */
static const char * const ScrolledWindowChildTypeNames[] =
{   "work_area", "menu_bar",
    "hor_scrollbar", "vert_scrollbar",
    "command_window",
    "separator", "message_window",
    "scroll_hor", "scroll_vert", "no_scroll",
    "clip_window", "generic_child"
    } ;
static const char * const ScrollingPolicyNames[] =
{   "automatic", "application_defined"
    } ;
static const char * const SelectionBoxUpOrDownActionParamNames[] =
{   "previous", "next", "first", "last"
    } ;
static const char * const SelectionModeNames[] =
{   "normal_mode", "add_mode"
    } ;
static const char * const SelectionPolicyNames[] =
{   "single_select", "multiple_select", "extended_select", "browse_select"
    } ;
static const char * const SelectionTechniqueNames[] =
{   "marquee", "marquee_extend_start", "marquee_extend_both",
    "touch_only", "touch_over"
    } ;
static const char * const SelectionTypeNames[] =
{   "dialog_work_area", "dialog_prompt", "dialog_selection", "dialog_command",
    "dialog_file_selection", "dialog_font"
    } ;
static const char * const SeparatorTypeNames[] =
{   "no_line", "single_line", "double_line", "single_dashed_line",
    "double_dashed_line", "shadow_etched_in", "shadow_etched_out",
    "shadow_etched_in_dash", "shadow_etched_out_dash"
    } ;
static const char * const SetNames[] =
{   "unset", "set", "indeterminate",
    XtEoff, XtEfalse, XtEno, "0",
    XtEon, XtEtrue, XtEyes, "1"
    } ;
static const unsigned char SetMap[] =
{   XmUNSET, XmSET, XmINDETERMINATE,
    XmUNSET, XmUNSET, XmUNSET, XmUNSET,
    XmSET, XmSET, XmSET, XmSET
    } ;
static const char * const ShadowTypeNames[] =
{   "shadow_etched_in", "shadow_etched_out", "shadow_in", "shadow_out"
    } ;
static const unsigned char ShadowTypeMap[] =
{   XmSHADOW_ETCHED_IN, XmSHADOW_ETCHED_OUT, XmSHADOW_IN, XmSHADOW_OUT
    } ;
static const char * const ShowArrowsNames[] =
{   "each_side", XtEtrue, XtEyes, XtEon, "1",
    "max_side", "min_side",
    "none", XtEfalse, XtEno, XtEoff, "0"
    } ;
static const unsigned char ShowArrowsMap[] =
{   1,1,1,1,1,
    XmMAX_SIDE, XmMIN_SIDE,
    0,0,0,0,0
    } ;
static const char * const ShowValueNames[] =
{   "near_slider", XtEtrue, XtEyes, XtEon, "1",
    "near_border",
    "none", XtEfalse, XtEno, XtEoff, "0"
    } ;
static const unsigned char ShowValueMap[] =
{   1,1,1,1,1,
    XmNEAR_BORDER,
    0,0,0,0,0
    } ;

static const char * const SliderMarkNames[] =
{   "none", "etched_line", "thumb_mark", "round_mark"
    } ;
static const char * const SliderVisualNames[] =
{   "background", "foreground", "trough_color", "shadowed_background"
    } ;
static const char * const SlidingModeNames[] =
{   "slider", "thermometer",
    } ;
static const char * const SpatialIncludeModelNames[] =
{   "append", "closest", "first_fit"
   } ;
static const char * const SpatialResizeModelNames[] =
{   "grow_minor", "grow_major", "grow_balanced"
    } ;
static const char * const SpatialSnapModelNames[] =
{   "none", "snap_to_grid", "center"
    } ;
static const char * const SpatialStyleNames[] =
{   "none", "grid", "cells"
    } ;
static const char * const SpinBoxChildTypeNames[] =
  {
  "string",
  "numeric",
  };

static const unsigned char SpinBoxChildTypeMap[] =
  {
  (unsigned char) XmSTRING,
  (unsigned char) XmNUMERIC,
  };
static const char * const StringDirectionNames[] =
{   "string_direction_l_to_r", "string_direction_r_to_l"
    } ;
static const char * const TearOffModelNames[] =
{   "tear_off_enabled", "tear_off_disabled"
    } ;
static const char * const TextExtendMovementActionParamNames[] =
{   "extend"
    } ;
static const char * const TextFieldExtendMovementActionParamNames[] =
{   "extend"
    } ;
static const char * const TextFieldDirectionActionParamNames[] =
{   "right", "left"
    } ;
static const char * const TextHorizontalDirectionActionParamNames[] =
{   "right", "left"
    } ;
static const char * const TextVerticalDirectionActionParamNames[] =
{   "up", "down"
    } ;
static const char * const ToggleModeNames[] =
{   "toggle_boolean", "toggle_indeterminate"
    } ;
static const char * const UnitTypeNames[] =
{   "pixels", "100th_millimeters", "1000th_inches", "100th_points",
    "100th_font_units", "inches", "centimeters", "millimeters",
    "points", "font_units"
    } ;
static const char * const UnpostBehaviorNames[] =
{   "unpost", "unpost_and_replay"
    } ;
static const char * const VerticalAlignmentNames[] =
{   "alignment_baseline_top", "alignment_center", "alignment_baseline_bottom",
    "alignment_contents_top", "alignment_contents_bottom"
    } ;
static const char * const ViewTypeNames[] =
{   "large_icon", "small_icon"
    } ;
static const char * const VisualEmphasisNames[] =
{   "selected", "not_selected"
    };
static const char * const VisualPolicyNames[] =
{   "variable", "constant"
    } ;
static const char * const WhichButtonNames[] =
{   "button1", "1", "button2", "2", "button3", "3", "button4", "4",
    "button5", "5"
    } ;
static const unsigned char WhichButtonMap[] =
{   Button1, Button1, Button2, Button2, Button3, Button3, Button4, Button4,
    Button5, Button5
    } ;
static const char * const PixmapPlacementNames[] =
{   "top", "bottom", "left", "right"
    } ;
static const unsigned char PixmapPlacementMap[] =
{   XmPIXMAP_TOP, XmPIXMAP_BOTTOM, XmPIXMAP_LEFT, XmPIXMAP_RIGHT
    } ;

/* Note that this the rep_type_id field is useless. It always matches the
 * index of the entry in the array.  We have to keep the field since the
 * structure is public.  For the API, rep_type_id is set on query.
 */
static XmRepTypeEntryRec StandardRepTypes[] = {
  {
    XmRAlignment, (String*)AlignmentNames, NULL,
    XtNumber(AlignmentNames), False, 0,
  },
  {
    XmRAnimationStyle, (String*)AnimationStyleNames, NULL,
    XtNumber(AnimationStyleNames), False, 0,
  },
  {
    XmRArrowDirection, (String*)ArrowDirectionNames, NULL,
    XtNumber(ArrowDirectionNames), False, 0,
  },
  {
    XmRArrowLayout, (String*)ArrowLayoutNames, NULL,
    XtNumber(ArrowLayoutNames),  False, 0,
  },
  {
    XmRArrowOrientation, (String*)ArrowOrientationNames, NULL,
    XtNumber(ArrowOrientationNames),  False, 0,
  },
  {
    XmRArrowSensitivity, (String*)ArrowSensitivityNames, NULL,
    XtNumber(ArrowSensitivityNames),  False, 0,
  },
  {
    XmRAttachment, (String*)AttachmentNames, NULL,
    XtNumber(AttachmentNames), False, 0,
  },
  {
    XmRAudibleWarning, (String*)AudibleWarningNames, NULL,
    XtNumber(AudibleWarningNames), False, 0,
  },
  {
    XmRAutoDragModel, (String*)AutoDragModelNames, NULL,
    XtNumber(AutoDragModelNames), False, 0,
  },
  {
    XmRAutomaticSelection, (String*)AutomaticSelectionNames,
    (unsigned char *)AutomaticSelectionMap,
    XtNumber(AutomaticSelectionNames), False, 0,
  },
  {
    XmRBindingType, (String*)BindingTypeNames, NULL,
    XtNumber(BindingTypeNames), False, 0,
  },
  {
    XmRBitmapConversionModel, (String*)BitmapConversionModelNames, NULL,
    XtNumber(BitmapConversionModelNames), False, 0,
  },
  {
    XmRBlendModel, (String*)BlendModelNames, NULL,
    XtNumber(BlendModelNames), False, 0,
  },
  {
    XmRChildHorizontalAlignment, (String*)ChildHorizontalAlignmentNames, NULL,
    XtNumber(ChildHorizontalAlignmentNames), False, 0,
  },
  {
    XmRChildPlacement, (String*)ChildPlacementNames, NULL,
    XtNumber(ChildPlacementNames), False, 0,
  },
  {
    XmRChildType, (String*)ChildTypeNames, NULL,
    XtNumber(ChildTypeNames), False, 0,
  },
  {
    XmRChildVerticalAlignment, (String*)ChildVerticalAlignmentNames,
    (unsigned char *)ChildVerticalAlignmentMap,
    XtNumber(ChildVerticalAlignmentNames), False, 0,
  },
  {
    "ComboBoxListActionActionParam", /* See instructions above. */
    (String*)ComboBoxListActionActionParamNames, NULL,
    XtNumber(ComboBoxListActionActionParamNames), True, 0,
  },
  {
    XmRComboBoxType, (String*)ComboBoxTypeNames, NULL,
    XtNumber(ComboBoxTypeNames), False, 0,
  },
  {
    "CommandSelectionBoxUpOrDownActionParam",
    (String*)CommandSelectionBoxUpOrDownActionParamNames, NULL,
    XtNumber(CommandSelectionBoxUpOrDownActionParamNames), True, 0,
  },
  {
    XmRCommandWindowLocation, (String*)CommandWindowLocationNames, NULL,
    XtNumber(CommandWindowLocationNames), False, 0,
  },
  {
    "ContainerCursorActionParam", /* See instructions above. */
    (String*)ContainerCursorActionParamNames,
    NULL, XtNumber(ContainerCursorActionParamNames), True, 0,
  },
  {
    "ContainerExpandCollapseActionParamName", /* See instructions above. */
    (String*)ContainerExpandCollapseActionParamNames,
    NULL, XtNumber(ContainerExpandCollapseActionParamNames), True, 0,
  },
  {
    "ContainerStartTransferActionParam", /* See instructions above. */
    (String*)ContainerStartTransferActionParamNames,
    NULL, XtNumber(ContainerStartTransferActionParamNames), True, 0,
  },
  {
    XmRDefaultButtonEmphasis, (String*)DefaultButtonEmphasisNames, NULL,
    XtNumber(DefaultButtonEmphasisNames), False, 0,
  },
  {
    XmRDefaultButtonType, (String*)DefaultButtonTypeNames,
    (unsigned char *)DefaultButtonTypeMap,
    XtNumber(DefaultButtonTypeNames), False, 0,
  },
  {
    XmRDeleteResponse, (String*)DeleteResponseNames, NULL,
    XtNumber(DeleteResponseNames),  False, 0,
  },
  {
    XmRDialogStyle, (String*)DialogStyleNames, (unsigned char *)DialogStyleMap,
    XtNumber(DialogStyleNames), False, 0,
  },
  {
    XmRDialogType, (String*)DialogTypeNames, NULL,
    XtNumber(DialogTypeNames), False, 0,
  },
  {
    XmRDirection, (String*)DirectionNames, (unsigned char *)DirectionMap,
    XtNumber(DirectionNames), False, 0,
  },
  {
    XmRDragInitiatorProtocolStyle, (String*)DragInitiatorProtocolStyleNames, NULL,
    XtNumber(DragInitiatorProtocolStyleNames), False, 0,
  },
  {
    XmRDragReceiverProtocolStyle, (String*)DragReceiverProtocolStyleNames, NULL,
    XtNumber(DragReceiverProtocolStyleNames), False, 0,
  },
  {
    XmRDropSiteActivity, (String*)DropSiteActivityNames, NULL,
    XtNumber(DropSiteActivityNames), False, 0,
  },
  {
    XmRDropSiteType, (String*)DropSiteTypeNames, NULL,
    XtNumber(DropSiteTypeNames), False, 0,
  },
  {
    XmREditMode, (String*)EditModeNames, NULL,
    XtNumber(EditModeNames), False, 0,
  },
  {
    XmREnableBtn1Transfer, (String*)EnableBtn1Names,
    (unsigned char *) EnableBtn1Map,
    XtNumber(EnableBtn1Names), False, 0
  },
  {
    XmREnableWarp, (String*)EnableWarpNames, NULL,
    XtNumber(EnableWarpNames), False, 0,
  },
  {
    XmREntryViewType, (String*)EntryViewTypeNames, NULL,
    XtNumber(EntryViewTypeNames), False, 0,
  },
  {
    XmRFileFilterStyle, (String*)FileFilterStyleNames, NULL,
    XtNumber(FileFilterStyleNames), False, 0,
  },
  {
    "FileSelectionBoxUpOrDownActionParam", /* See instructions above. */
    (String*)FileSelectionBoxUpOrDownActionParamNames,
    NULL, XtNumber(FileSelectionBoxUpOrDownActionParamNames), True, 0,
  },
  {
    XmRFileTypeMask, (String*)FileTypeMaskNames,
    (unsigned char *)FileTypeMaskMap,
    XtNumber(FileTypeMaskNames), False, 0,
  },
  {
    XmRFontSlant, (String*)FontSlantNames, (unsigned char *)FontSlantMap,
    XtNumber(FontSlantNames), False, 0
  },
  {
    XmRFontSource, (String*)FontSourceNames, (unsigned char *)FontSourceMap,
    XtNumber(FontSourceNames), False, 0
  },
  {
    XmRFontType, (String*)FontTypeNames, (unsigned char *)FontTypeMap,
    XtNumber(FontTypeNames), False, 0,
  },
  {
    XmRFontWeight, (String*)FontWeightNames, (unsigned char *)FontWeightMap,
    XtNumber(FontWeightNames), False, 0
  },
  {
    XmRIconAttachment, (String*)IconAttachmentNames, NULL,
    XtNumber(IconAttachmentNames), False, 0,
  },
  {
    XmRIndicatorOn, (String*)IndicatorOnNames, (unsigned char *)IndicatorOnMap,
    XtNumber(IndicatorOnNames), False, 0,
  },
  {
    XmRIndicatorType, (String*)IndicatorTypeNames,
    (unsigned char *)IndicatorTypeMap,
    XtNumber(IndicatorTypeNames), False, 0,
  },
  {
    XmRInputPolicy, (String*)InputPolicyNames, NULL,
    XtNumber(InputPolicyNames), False, 0,
  },
  {
    XmRKeyboardFocusPolicy, (String*)KeyboardFocusPolicyNames, NULL,
    XtNumber(KeyboardFocusPolicyNames),  False, 0,
  },
  {
    XmRLabelType, (String*)LabelTypeNames, (unsigned char *)LabelTypeMap,
    XtNumber(LabelTypeNames), False, 0,
  },
  {
    XmRLayoutType, (String*)LayoutTypeNames, NULL,
    XtNumber(LayoutTypeNames), False, 0,
  },
  {
    XmRLineStyle, (String*)LineStyleNames, NULL,
    XtNumber(LineStyleNames), False, 0,
  },
  {
    XmRLineType, (String*)LineTypeNames, (unsigned char *)LineTypeMap,
    XtNumber(LineTypeNames), False, 0,
  },
  {
    XmRListSizePolicy, (String*)ListSizePolicyNames, NULL,
    XtNumber(ListSizePolicyNames), False, 0,
  },
  {
    XmRLoadModel, (String*)LoadModelNames, (unsigned char *)LoadModelMap,
    XtNumber(LoadModelNames), False, 0,
  },
  {
    XmRMatchBehavior, (String*)MatchBehaviorNames, NULL,
    XtNumber(MatchBehaviorNames), False, 0,
  },
  {
    XmRMultiClick, (String*)MultiClickNames, NULL,
    XtNumber(MultiClickNames), False, 0,
  },
  {
    XmRNavigationType, (String*)NavigationTypeNames, NULL,
    XtNumber(NavigationTypeNames), False, 0,
  },
  {
    XmRNotebookChildType, (String*)NotebookChildTypeNames, NULL,
    XtNumber(NotebookChildTypeNames), False, 0,
  },
  {
    "NotebookTraverseTabActionParam", /* See instructions above. */
    (String*)NotebookTraverseTabActionParamNames, NULL,
    XtNumber(NotebookTraverseTabActionParamNames ), True, 0,
  },
  {
    XmROrientation, (String*)OrientationNames, (unsigned char *)OrientationMap,
    XtNumber(OrientationNames), False, 0,
  },
  {
    XmROutlineButtonPolicy, (String*)OutlineButtonPolicyNames, NULL,
    XtNumber(OutlineButtonPolicyNames), False, 0,
  },
  {
    XmROutlineState, (String*)OutlineStateNames, NULL,
    XtNumber(OutlineStateNames), False, 0,
  },
  {
    XmRPacking, (String*)PackingNames, (unsigned char *)PackingMap,
    XtNumber(PackingNames), False, 0,
  },
  {
    "PanedWindowSashActionParam", /* See instructions above. */
    (String*)PanedWindowSashActionParamNames, NULL,
    XtNumber(PanedWindowSashActionParamNames ), True, 0,
  },
  {
    "PanedWindowSashDirectionActionParam", /* See instructions above. */
    (String*)PanedWindowSashDirectionActionParamNames, NULL,
    XtNumber(PanedWindowSashDirectionActionParamNames ), True, 0,
  },
  {
    "PanedWindowSashIncrementActionParam", /* See instructions above. */
    (String*)PanedWindowSashIncrementActionParamNames, NULL,
    XtNumber(PanedWindowSashIncrementActionParamNames ), True, 0,
  },
  {
    XmRPathMode, (String*)PathModeNames, NULL,
    XtNumber(PathModeNames), False, 0,
  },
  {
    XmRPixmapPlacement, (String*)PixmapPlacementNames, (unsigned char *)PixmapPlacementMap,
    XtNumber(PixmapPlacementNames), False, 0,
  },
  {
    XmRPositionMode, (String*)PositionModeNames, NULL,
    XtNumber(PositionModeNames), False, 0,
  },
  {
    XmRPositionType, (String*)PositionTypeNames, NULL,
    XtNumber(PositionTypeNames), False, 0,
  },
  {
    XmRPrimaryOwnership, (String*)PrimaryOwnershipNames, NULL,
    XtNumber(PrimaryOwnershipNames), False, 0,
  },
  {
    XmRProcessingDirection, (String*)ProcessingDirectionNames, NULL,
    XtNumber(ProcessingDirectionNames), False, 0,
  },
  {
    XmRResizePolicy, (String*)ResizePolicyNames, NULL,
    XtNumber(ResizePolicyNames), False, 0,
  },
  {
    XmRRowColumnType, (String*)RowColumnTypeNames, NULL,
    XtNumber(RowColumnTypeNames), False, 0,
  },
  {
    XmRScrollBarDisplayPolicy, (String*)ScrollBarDisplayPolicyNames, NULL,
    XtNumber(ScrollBarDisplayPolicyNames), False, 0,
  },
  {
    "ScrollBarIncrementDownOrRightActionParam", /* See instructions above. */
    (String*)ScrollBarIncrementDownOrRightActionParamNames,
    NULL, XtNumber(ScrollBarIncrementDownOrRightActionParamNames), True, 0,
  },
  {
    "ScrollBarIncrementUpOrLeftActionParam", /* See instructions above. */
    (String*)ScrollBarIncrementUpOrLeftActionParamNames,
    NULL, XtNumber(ScrollBarIncrementUpOrLeftActionParamNames), True, 0,
  },
  {
    "ScrollBarPageDownOrRightActionParam", /* See instructions above. */
    (String*)ScrollBarPageDownOrRightActionParamNames,
    NULL, XtNumber(ScrollBarPageDownOrRightActionParamNames), True, 0,
  },
  {
    "ScrollBarPageUpOrLeftActionParam", /* See instructions above. */
    (String*)ScrollBarPageUpOrLeftActionParamNames,
    NULL, XtNumber(ScrollBarPageUpOrLeftActionParamNames), True, 0,
  },
  {
    XmRScrollBarPlacement, (String*)ScrollBarPlacementNames, NULL,
    XtNumber(ScrollBarPlacementNames), False, 0,
  },
  {
    XmRScrolledWindowChildType, (String*)ScrolledWindowChildTypeNames, NULL,
    XtNumber(ScrolledWindowChildTypeNames), False, 0,
  },
  {
    XmRScrollingPolicy, (String*)ScrollingPolicyNames, NULL,
    XtNumber(ScrollingPolicyNames), False, 0,
  },
  {
    "SelectionBoxUpOrDownActionParam", /* See instructions above. */
    (String*)SelectionBoxUpOrDownActionParamNames,
    NULL, XtNumber(SelectionBoxUpOrDownActionParamNames), True, 0,
  },
  {
    XmRSelectionMode, (String*)SelectionModeNames, NULL,
    XtNumber(SelectionModeNames), False, 0,
  },
  {
    XmRSelectionPolicy, (String*)SelectionPolicyNames, NULL,
    XtNumber(SelectionPolicyNames), False, 0,
  },
  {
    XmRSelectionTechnique, (String*)SelectionTechniqueNames, NULL,
    XtNumber(SelectionTechniqueNames), False, 0,
  },
  {
    XmRSelectionType, (String*)SelectionTypeNames, NULL,
    XtNumber(SelectionTypeNames), False, 0,
  },
  {
    XmRSeparatorType, (String*)SeparatorTypeNames, NULL,
    XtNumber(SeparatorTypeNames), False, 0,
  },
  {
    XmRSet, (String*)SetNames, (unsigned char *)SetMap,
    XtNumber(SetNames), False, 0,
  },
  {
    XmRShadowType, (String*)ShadowTypeNames, (unsigned char *)ShadowTypeMap,
    XtNumber(ShadowTypeNames), False, 0,
  },
  {
    XmRShowArrows, (String*)ShowArrowsNames, (unsigned char *)ShowArrowsMap,
    XtNumber(ShowArrowsNames), False, 0,
  },
  {
    XmRShowValue, (String*)ShowValueNames, (unsigned char *)ShowValueMap,
    XtNumber(ShowValueNames), False, 0,
  },
  {
    XmRSliderMark, (String*)SliderMarkNames, NULL,
    XtNumber(SliderMarkNames), False, 0,
  },
  {
    XmRSliderVisual, (String*)SliderVisualNames, NULL,
    XtNumber(SliderVisualNames), False, 0,
  },
  {
    XmRSlidingMode, (String*)SlidingModeNames, NULL,
    XtNumber(SlidingModeNames), False, 0,
  },
  {
    XmRSpatialIncludeModel, (String*)SpatialIncludeModelNames, NULL,
    XtNumber(SpatialIncludeModelNames), False, 0,
  },
  {
    XmRSpatialResizeModel, (String*)SpatialResizeModelNames, NULL,
    XtNumber(SpatialResizeModelNames), False, 0,
  },
  {
    XmRSpatialSnapModel, (String*)SpatialSnapModelNames, NULL,
    XtNumber(SpatialSnapModelNames), False, 0,
  },
  {
    XmRSpatialStyle, (String*)SpatialStyleNames, NULL,
    XtNumber(SpatialStyleNames), False, 0,
  },
  {
    XmRSpinBoxChildType, (String*)SpinBoxChildTypeNames,
    (unsigned char *)SpinBoxChildTypeMap,
    XtNumber(SpinBoxChildTypeNames),  False, 0,
  },
  {
    XmRStringDirection, (String*)StringDirectionNames, NULL,
    XtNumber(StringDirectionNames), False, 0,
  },
  {
    XmRTearOffModel, (String*)TearOffModelNames, NULL,
    XtNumber(TearOffModelNames), False, 0,
  },
  {
    "TextExtendMovementActionParam", /* See instructions above. */
    (String*)TextExtendMovementActionParamNames, NULL,
    XtNumber(TextExtendMovementActionParamNames ), True, 0
  },
  {
    "TextFieldDirectionActionParam", /* See instructions above. */
    (String*)TextFieldDirectionActionParamNames, NULL,
    XtNumber(TextFieldDirectionActionParamNames ), True, 0
  },
  {
    "TextFieldExtendMovementActionParam", /* See instructions above. */
    (String*)TextFieldExtendMovementActionParamNames, NULL,
    XtNumber(TextFieldExtendMovementActionParamNames ), False, 0,
  },
  {
    "TextHorizontalDirectionActionParam", /* See instructions above. */
    (String*)TextHorizontalDirectionActionParamNames, NULL,
    XtNumber(TextHorizontalDirectionActionParamNames ), True, 0
  },
  {
    "TextVerticalDirectionActionParam", /* See instructions above. */
    (String*)TextVerticalDirectionActionParamNames, NULL,
    XtNumber(TextVerticalDirectionActionParamNames ), True, 0
  },
  {
    XmRToggleMode, (String*)ToggleModeNames, NULL,
    XtNumber(ToggleModeNames), False, 0,
  },
  {
    XmRUnitType, (String*)UnitTypeNames, NULL,
    XtNumber(UnitTypeNames), False, 0,
  },
  {
    XmRUnpostBehavior, (String*)UnpostBehaviorNames, NULL,
    XtNumber(UnpostBehaviorNames), False, 0,
  },
  {
    XmRVerticalAlignment, (String*)VerticalAlignmentNames, NULL,
    XtNumber(VerticalAlignmentNames), False, 0,
  },
  {
    XmRViewType, (String*)ViewTypeNames, NULL,
    XtNumber(ViewTypeNames), False, 0,
  },
  {
    XmRVisualEmphasis, (String*)VisualEmphasisNames, NULL,
    XtNumber(VisualEmphasisNames), False, 0,
  },
  {
    XmRVisualPolicy, (String*)VisualPolicyNames, NULL,
    XtNumber(VisualPolicyNames), False, 0,
  },
  {
    XmRWhichButton, (String*)WhichButtonNames, (unsigned char *)WhichButtonMap,
    XtNumber(WhichButtonNames),  False, 0,
  },
} ;

static const Cardinal StandardNumRecs = XtNumber( StandardRepTypes );
static XmRepTypeEntryRec *DynamicRepTypes = NULL;
static Cardinal DynamicRepTypeNumRecords = 0;




static String *
CopyStringArray(
		String *StrArray,
                unsigned char NumEntries,
                Boolean UppercaseFormat)
{
    unsigned int Index, i;
    String * TmpStr ;
    int PrefixSize = 0 ;

    TmpStr = (String *) XtMalloc((NumEntries + 1) * sizeof(String));
    TmpStr[NumEntries] = NULL ;

    if (UppercaseFormat) PrefixSize = 2 ;

    Index = 0 ;
    while(Index < NumEntries)
      {
	 TmpStr[Index] = XtMalloc(PrefixSize + strlen(StrArray[Index]) + 1);
	 strcpy(TmpStr[Index] + PrefixSize, StrArray[Index]);
	 Index ++ ;
      }

    if (UppercaseFormat) {
	Index = 0 ;
	while( Index < NumEntries)
	    {
		TmpStr[Index][0] = 'X' ;
		TmpStr[Index][1] = 'm' ;
		i = 2 ;
		while (TmpStr[Index][i]) {
		    if (islower(TmpStr[Index][i]))
			TmpStr[Index][i] = toupper(TmpStr[Index][i]);
		    i++;
		}
		++Index ;
            }
    }

    return( TmpStr) ;
}


static void
CopyRecord(
	   XmRepTypeEntry OutputEntry,
	   String rep_type_name,
	   String *value_names,
	   unsigned char *values,
	   unsigned char num_values,
	   Boolean reverse_installed,
	   XmRepTypeId rep_type_id,
	   Boolean copy_in)
{
    OutputEntry->rep_type_name = XtNewString(rep_type_name) ;

    OutputEntry->value_names = CopyStringArray(value_names, num_values,
					       False);

    /* only when the record is copied out to the app we want to
       create a array of consecutive values */
    if (values || !copy_in)
	OutputEntry->values = (unsigned char *)
	    XtMalloc(sizeof(unsigned char)*num_values);
    else
	OutputEntry->values = NULL;
    if (values) {
	memcpy(OutputEntry->values, values, (size_t)num_values);
    } else if (!copy_in) {
	Cardinal i ;
	for (i=0; i<num_values;i++) OutputEntry->values[i] = i ;
    }

    OutputEntry->num_values = num_values ;
    OutputEntry->reverse_installed = reverse_installed ;
    OutputEntry->rep_type_id = rep_type_id ;

}



static Boolean
ValuesConsecutiveStartingAtZero(
        unsigned char *values,
        unsigned char num_values)
{
    if(    values    )
      {   while(    num_values--    )
	    {   if(    num_values != values[num_values]    )
		  {   return( FALSE) ;
		  }
	      }
        }
    return( TRUE) ;
}


static XmRepTypeEntry
GetRepTypeRecord(
     XmRepTypeId rep_type_id)
{
    if (rep_type_id < StandardNumRecs) {
	return (XmRepTypeEntry) &StandardRepTypes[rep_type_id];
    }
    if (rep_type_id < DynamicRepTypeNumRecords + StandardNumRecs) {
	return &DynamicRepTypes[rep_type_id - StandardNumRecs];
    }

    return (XmRepTypeEntry)NULL ;
}


XmRepTypeId
XmRepTypeRegister(
        String rep_type_name,
        String *value_names,
        unsigned char *values,
        unsigned char num_values)
{
    XmRepTypeEntry NewRecord ;
    XtConvertArgRec convertArg;
    XmRepTypeId reptype_id;

    if (!num_values || !rep_type_name || !value_names)
	return( XmREP_TYPE_INVALID) ;

    _XmProcessLock();
    /** expand the dynamic table */
    DynamicRepTypes = (XmRepTypeList)
	XtRealloc( (char *) DynamicRepTypes, (sizeof(XmRepTypeEntryRec)
				* (DynamicRepTypeNumRecords + 1))) ;

   /** fill in the new record */
    NewRecord = &DynamicRepTypes[DynamicRepTypeNumRecords] ;

    /* the new reptype ID values are located after the standard ones */

    CopyRecord(NewRecord,
	       rep_type_name, value_names,
	       (ValuesConsecutiveStartingAtZero( values, num_values)) ?
	       NULL:values,
	       num_values, False,
	       DynamicRepTypeNumRecords + StandardNumRecs,
	       True);


    /** register the converter to Xt */
    convertArg.address_mode = XtImmediate;
    convertArg.address_id   = (XPointer)(long)NewRecord->rep_type_id;
    convertArg.size         = sizeof(convertArg.address_id);

    XtSetTypeConverter( XtRString, NewRecord->rep_type_name, ConvertRepType,
		       &convertArg, 1, XtCacheNone, NULL) ;


    DynamicRepTypeNumRecords++ ;
    reptype_id  = NewRecord->rep_type_id;
    _XmProcessUnlock();
    /*XmRepTypeAddReverse(reptype_id);*/
    return reptype_id;
}

void
XmRepTypeAddReverse(
     XmRepTypeId rep_type_id)
{

    XtConvertArgRec convertArg;
    XmRepTypeEntry Record;

    _XmProcessLock();
    Record = GetRepTypeRecord( rep_type_id);

    if(    Record  &&  !Record->reverse_installed    )
      {
	  convertArg.address_mode = XtImmediate;
	  convertArg.address_id   = (XPointer)(long)rep_type_id;
	  convertArg.size         = sizeof(convertArg.address_id);
	  XtSetTypeConverter( Record->rep_type_name, XtRString,
			     ReverseConvertRepType, &convertArg,
			     1, XtCacheNone, NULL) ;
	  Record->reverse_installed = TRUE ;
      }
    _XmProcessUnlock();
    return ;
}

Boolean
XmRepTypeValidValue(
     XmRepTypeId rep_type_id,
     unsigned char test_value,
     Widget enable_default_warning)
{
    XmRepTypeEntry Record;

    _XmProcessLock();
    Record = GetRepTypeRecord( rep_type_id);
    if (!Record) {
	_XmProcessUnlock();
	if (enable_default_warning) {
	    XmeWarning(enable_default_warning, MESSAGE1);
	}
	return FALSE;
    } else {
	if (Record->values) {
	    unsigned int Index;
	    for (Index=0; Index < Record->num_values; Index++ ) {
		if (Record->values[Index] == test_value) {
		    _XmProcessUnlock();
		    return(TRUE) ;
		}
	    }
	} else if (test_value < Record->num_values) {
	    _XmProcessUnlock();
	    return (TRUE) ;
	}
	if (enable_default_warning) {
	    char *params[2];
	    params[0] = (char *)(long)test_value;
	    params[1] = Record->rep_type_name;
	    _XmProcessUnlock();
	    _XmWarningMsg(enable_default_warning, "illegalRepTypeValue",
			  MESSAGE2, params, 2) ;
	    return FALSE;
	}
    }

    _XmProcessUnlock();
    return FALSE ;
}



XmRepTypeList
XmRepTypeGetRegistered( void )
{
    unsigned int TotalEntries ;
    XmRepTypeList OutputList ;
    unsigned int Index ;

    /* Total up the data sizes of the static and run-time lists. */

    _XmProcessLock();
    TotalEntries = StandardNumRecs + DynamicRepTypeNumRecords ;

    OutputList = (XmRepTypeList)
	XtMalloc((TotalEntries + 1)  * sizeof(XmRepTypeEntryRec)) ;


    for ( Index = 0; Index < StandardNumRecs; Index++ )
      {
	  XmRepTypeEntry Record = (XmRepTypeEntry) &(StandardRepTypes[Index]);

	  CopyRecord(&(OutputList[Index]),
		     Record->rep_type_name, Record->value_names,
		     Record->values, Record->num_values,
		     Record->reverse_installed, Index,
		     False) ;
      }

    for ( Index = 0; Index < DynamicRepTypeNumRecords; Index++ )
      {
	  XmRepTypeEntry Record = &(DynamicRepTypes[Index]) ;

	  CopyRecord(&(OutputList[StandardNumRecs + Index]),
		     Record->rep_type_name, Record->value_names,
		     Record->values, Record->num_values,
		     Record->reverse_installed, Index + StandardNumRecs,
		     False) ;
      }

    OutputList[TotalEntries].rep_type_name = NULL ;

    _XmProcessUnlock();
    return(OutputList) ;
}

XmRepTypeEntry
XmRepTypeGetRecord(
        XmRepTypeId rep_type_id)
{
    XmRepTypeEntry Record;
    XmRepTypeEntry OutputRecord ;

    _XmProcessLock();
    Record = GetRepTypeRecord( rep_type_id);
    if(    Record    )
      {
	  OutputRecord = (XmRepTypeEntry)
	      XtMalloc(sizeof( XmRepTypeEntryRec)) ;

	  CopyRecord(OutputRecord,
		     Record->rep_type_name, Record->value_names,
		     Record->values, Record->num_values,
		     Record->reverse_installed, rep_type_id,
		     False) ;

	  _XmProcessUnlock();
	  return( OutputRecord) ;
      }
    _XmProcessUnlock();
    return( NULL) ;
}



XmRepTypeId
XmRepTypeGetId(
        String rep_type_name)
{
    Cardinal Index ;


    _XmProcessLock();
    /* First look in the statically defined lists */

    /* Just an ordered search, could do better, but this routine
       is probably not be worth it */

    for ( Index = 0; Index < StandardNumRecs ; Index++ ) {
	int compare_name = strcmp(rep_type_name,
				  StandardRepTypes[Index].rep_type_name ) ;
	if(compare_name == 0) {
		_XmProcessUnlock();
		return  Index;
	}
	else if (compare_name < 0) break ;

     }


    /* Not in the static list; look in the run-time list. */
    /* This one is not ordered: have to go thru */
    for ( Index = 0; Index < DynamicRepTypeNumRecords; Index++ ) {

	  if( !strcmp( rep_type_name,
		      DynamicRepTypes[Index].rep_type_name )) {
	    _XmProcessUnlock();
	    return Index + StandardNumRecs ;
	  }
      }

    _XmProcessUnlock();
    return( XmREP_TYPE_INVALID) ;
}

String *
XmRepTypeGetNameList(
        XmRepTypeId rep_type_id,
        Boolean use_uppercase_format)
{
    XmRepTypeEntry Record;
    String *name_list = NULL;

    _XmProcessLock();
    Record = GetRepTypeRecord( rep_type_id);
    if(Record) {
	name_list = CopyStringArray(Record->value_names, Record->num_values,
				use_uppercase_format);
    }
    _XmProcessUnlock();
    return name_list;
}



static Boolean
ConvertRepType(
        Display *disp,
        XrmValue *args,
        Cardinal *n_args,	/* unused */
        XrmValue *from,
        XrmValue *to,
        XtPointer *converter_data) /* unused */
{
    char *in_str = (char *) (from->addr) ;
    XtPointer argvalue = *((XtPointer*)args[0].addr);
    XmRepTypeId RepTypeID = (XmRepTypeId)(long)argvalue;
    XmRepTypeEntry Record;
    Cardinal Index = 0 ;

    _XmProcessLock();
    Record = GetRepTypeRecord( RepTypeID);
    while(Index < Record->num_values) {

	if(XmeNamesAreEqual( in_str, Record->value_names[Index])) {

	    if ((RepTypeID == XmRID_EDIT_MODE) ||
		(RepTypeID == XmRID_WHICH_BUTTON) ||
		(RepTypeID == XmRID_FONT_TYPE))
	      {
		/* special case for int sized fields */

		int conversion_buffer ;
		conversion_buffer = (int)
		    ((Record->values) ? Record->values[Index] : Index) ;

		_XmProcessUnlock();
		_XM_CONVERTER_DONE (to, int, conversion_buffer, ;)

	     } else {

		unsigned char conversion_buffer  ;
		conversion_buffer = (unsigned char)
		    ((Record->values) ? Record->values[Index] : Index) ;

		_XmProcessUnlock();
		_XM_CONVERTER_DONE (to, unsigned char, conversion_buffer, ;)
	     }
	}
	++Index ;
    }

    _XmProcessUnlock();
     XtDisplayStringConversionWarning( disp, in_str, Record->rep_type_name);

    return( FALSE) ;
}

static Boolean
ReverseConvertRepType(
        Display *disp,
        XrmValue *args,
        Cardinal *n_args,	/* unused */
        XrmValue *from,
        XrmValue *to,
        XtPointer *converter_data) /* unused */
{
    XtPointer argvalue = *(XtPointer *)args[0].addr;
    XmRepTypeId RepTypeID = (XmRepTypeId)(long)argvalue;
    XmRepTypeEntry Record;
    unsigned char in_value = *(unsigned char *) from->addr ;
    unsigned short NumValues;
    char **OutValue = NULL ;
    String in_str ;
    String reverse_message = MESSAGE0 ;

    _XmProcessLock();
    Record = GetRepTypeRecord( RepTypeID);
    NumValues = Record->num_values;

    if(Record->values)  {   /* mapped type */
	  unsigned short Index = 0 ;

	  while(Index < NumValues    )  {
		if(in_value == Record->values[Index]    )
		  {
		      OutValue = (char **) &Record->value_names[Index] ;
		      break ;
		  }
		++Index ;
            }
      } else {
	  if(    in_value < NumValues    )
	    {
		OutValue = (char **) &Record->value_names[in_value] ;
            }
      }


    _XmProcessUnlock();
    if (OutValue)
    {
	if (to->addr)
	{
	    if (to->size < sizeof(String))
	    {
		to->size = sizeof(String);
	    	return(False);
	    }
	    else
	    {
		to->addr = (XtPointer)*OutValue;
	    }
	}
	else
	{
	    to->addr = (XtPointer)OutValue;
	}
	to->size = sizeof(String);
	return(True);
    }

	/** generate a message and display it */
    in_str = (char *) XtMalloc (strlen(reverse_message) + 10) ;
    sprintf(in_str, "%s %d", reverse_message, in_value);

    XtDisplayStringConversionWarning( disp, in_str, Record->rep_type_name) ;

    return( FALSE) ;
}

void
_XmRepTypeInstallConverters( void )
{
    unsigned short Index = XmRID_UNIT_TYPE ;
    XtConvertArgRec convertArg;

    /* in order to be able to implement the XmCvtStringToUnitType
       converter as using the native code in RepType, we must
       have a different unit type converter name to refer to from
       ResConvert.c when calling XtConvertAndStore */
    convertArg.address_mode = XtImmediate;
    convertArg.address_id   = (XPointer)(long)Index;
    convertArg.size         = sizeof(convertArg.address_id);
    XtSetTypeConverter(XtRString,
		       REAL_UNIT_TYPE_NAME,
		       ConvertRepType, &convertArg, 1,
		       XtCacheNone, NULL) ;

    /* Install the static consecutive-valued converters. */
    for ( Index = 0; Index < StandardNumRecs; Index ++ ) {

      /* Special case the record used for the action param, where
	 we don't need to install the converter. For these, we
	 have used the reverse_installed field set to True to
	 notify this routine not to install them */
      if (StandardRepTypes[Index].reverse_installed) continue ;

      /* only update the index data, the other field are already good */
      convertArg.address_id = (XPointer)(long)Index;

      XtSetTypeConverter(XtRString,
			 StandardRepTypes[Index].rep_type_name,
			 ConvertRepType, &convertArg, 1,
			 XtCacheNone, NULL) ;
     XmRepTypeAddReverse(Index);
    }
}

void
XmRepTypeInstallTearOffModelConverter( void )
{
  /* Obsolete,  we now do this by default */
}

/*
 * Given a rep_type_id and a string parameter, this function tries to
 * find the reptype value for that string. The resulting reptype value is
 * returned in result.  For backwards compatibility, the string parameter
 * for some actions could be a numeric rather than an alphabetic string
 * (i.e. "0"). If an action parameter reptype is able to accept a
 * numeric, then pass True for the can_be_numeric parameter. This will
 * cause the function to first parse the string as a numeric. If it
 * succeeds in doing so, it checks to verify that the value is a valid
 * value for the given reptype. If it can't parse the string as a
 * numeric, it tries to do the rep type lookup. If both fail, it returns
 * False and does not set result. If either succeeds, it returns True and
 * sets the result parameter to be the resulting numeric value. The
 * widget parameter is used by various warning message functions so any
 * widget may be passed.
 */

Boolean
_XmConvertActionParamToRepTypeId(Widget widget, XmRepTypeId rep_type_id,
				 char *parameter, Boolean can_be_numeric,
				 int *result)
{
    int value, i;
    XtPointer aligned_value;
    XrmValue args, from, to;

    /* If the parameter can be numeric (for backward compatibility) then
       try to convert the parameter to a number */
    if (can_be_numeric)
    {
	value = i = 0;
	while (isspace(parameter[i])) ++i; /* skip leading white space */
	if (isdigit(parameter[i]))
	{
	    value = atoi(parameter + i);
	    /* If the number was converted, verify that it is a valid value
	       for the reptype. If so return it in the result argument and
	       return True. Otherwise, don't set the result argument and
	       return False. */
	    if (XmRepTypeValidValue(rep_type_id, value, widget))
	    {
		*result = value;
		return(True);
	    }
	    return(False);
	}
    }

    /* If we made it this far, then the parameter can't be numeric or can
       be numeric but we were unable to parse it as such. Try to convert
       the parameter via the rep type converters. */
    args.size = sizeof(rep_type_id);
    aligned_value = (XtPointer)(long)(rep_type_id);
    args.addr = (char*)(&aligned_value);
    from.size = sizeof(char *);
    from.addr = parameter;
    to.size = sizeof(unsigned char);
    to.addr = (XPointer) &value;

    if (ConvertRepType(XtDisplay(widget), &args, NULL, &from, &to, NULL))
    {
	/* We converted okay. Set up result and return True. */
	*result = *((unsigned char *)(to.addr));
	return(True);
    }

    /* All conversions failed. Just return False. */
    return(False);
}


#ifdef DEBUG
void _XmCheckStandardNumRecs() {
    Cardinal Index ;
    XmRepTypeEntry Record, PrevRecord = NULL ;

    for ( Index = 0; Index < StandardNumRecs; Index++ )
      {
	  Record = &(StandardRepTypes[Index]) ;

	  printf("Record[%d]: %s", Index, Record->rep_type_name) ;
	  if (PrevRecord)
	      if (strcmp(Record->rep_type_name,
			 PrevRecord->rep_type_name) <= 0)
		  printf(" ** UNSORTED ENTRY **");
	  printf("\n");

	  PrevRecord = Record ;

      }
}

#endif
