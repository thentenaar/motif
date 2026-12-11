
MAINTAINERCLEANFILES = Makefile.in
AM_TESTS_ENVIRONMENT = env AM_TAP_AWK='$(AWK)'
LOG_DRIVER           = $(SHELL) $(top_srcdir)/tap-driver.sh
TESTS                = tests
AM_CPPFLAGS          = -DRESDIR="$(abs_top_srcdir)/tests/" \
                       $(X_CFLAGS) $(CHECK_CFLAGS) -I$(top_srcdir)/lib
check_PROGRAMS       = tests
noinst_HEADERS       = suites.h
tests_LDADD          = $(top_builddir)/lib/Xm/libXm.la $(X_LIBS) \
                       $(XCURSOR_LIBS) $(CHECK_LIBS)
tests_SOURCES        = runner.c XmDesktopObject.c XmScreen.c XmString.c \
                       Svg.c Cursor.c XmChar.c XmTextF.c TxtPropCv.c    \
                       SharedPtr.c XmRendition.c XmRenderTable.c

if XM_WITH_JPEG
tests_SOURCES += Jpeg.c
tests_LDADD   += $(JPEG_LIBS)
endif

if XM_WITH_PNG
tests_SOURCES += Png.c
tests_LDADD   += $(PNG_LIBS)
endif


